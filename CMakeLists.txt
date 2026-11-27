cmake_minimum_required(VERSION 3.20)
project(throne-m1 VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Network is required by the cross-platform QLocalServer single-instance guard.
set(THRONE_QT_COMPONENTS Core Gui Widgets Network Test)
if(UNIX AND NOT APPLE)
    list(APPEND THRONE_QT_COMPONENTS DBus)
endif()
find_package(Qt6 REQUIRED COMPONENTS ${THRONE_QT_COMPONENTS})

if(WIN32)
    # Prefer a locally installed hidapi (e.g. vcpkg); otherwise fetch a pinned
    # static build so GitHub Actions and clean machines work without setup.
    find_package(hidapi CONFIG QUIET)
    if(NOT hidapi_FOUND)
        include(FetchContent)
        if(CMAKE_VERSION VERSION_GREATER_EQUAL 4.0)
            # hidapi 0.14.0 still declares cmake_minimum_required(3.1.3).
            set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
        endif()
        set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static libraries" FORCE)
        set(HIDAPI_INSTALL_TARGETS OFF CACHE BOOL "" FORCE)
        set(HIDAPI_WITH_HIDRAW OFF CACHE BOOL "" FORCE)
        set(HIDAPI_WITH_LIBUSB OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(hidapi
            URL https://github.com/libusb/hidapi/archive/refs/tags/hidapi-0.14.0.tar.gz
            URL_HASH SHA256=a5714234abe6e1f53647dd8cba7d69f65f71c558b7896ed218864ffcf405bcbd
        )
        FetchContent_MakeAvailable(hidapi)
    endif()
    set(THRONE_HIDAPI_TARGET hidapi::hidapi)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(HIDAPI REQUIRED IMPORTED_TARGET hidapi-hidraw)
    set(THRONE_HIDAPI_TARGET PkgConfig::HIDAPI)
endif()

add_library(throne_core STATIC
    src/core/Protocol.cpp
    src/core/Protocol.h
    src/core/Device.cpp
    src/core/Device.h
    src/core/ProfileStore.cpp
    src/core/ProfileStore.h
    src/core/SingleInstance.cpp
    src/core/SingleInstance.h
)

target_include_directories(throne_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(throne_core PUBLIC
    Qt6::Core
    Qt6::Network
    ${THRONE_HIDAPI_TARGET}
)

if(UNIX AND NOT APPLE)
    target_link_libraries(throne_core PUBLIC Qt6::DBus)
endif()

add_executable(throne-m1
    src/main.cpp
    src/gui/I18n.h
    src/gui/MainWindow.cpp
    src/gui/MainWindow.h
    src/gui/ButtonsPage.cpp
    src/gui/ButtonsPage.h
    src/gui/DpiPage.cpp
    src/gui/DpiPage.h
    src/gui/PerformancePage.cpp
    src/gui/PerformancePage.h
    src/gui/MacroPage.cpp
    src/gui/MacroPage.h
    src/gui/Dialogs.cpp
    src/gui/Dialogs.h
    src/gui/Theme.cpp
    src/gui/Theme.h
    resources/resources.qrc
)

target_link_libraries(throne-m1 PRIVATE
    throne_core
    Qt6::Widgets
    Qt6::Gui
)

if(WIN32)
    enable_language(RC)
    # app.rc references the icon and manifest by name; expose that directory to
    # the resource compiler so the relative paths resolve in out-of-tree builds.
    target_include_directories(throne-m1 PRIVATE resources/windows)
    target_sources(throne-m1 PRIVATE resources/windows/app.rc)
    set_target_properties(throne-m1 PROPERTIES WIN32_EXECUTABLE TRUE)
    # app.rc already embeds our manifest; prevent the linker from generating a
    # second default one (which would cause CVT1100 duplicate-resource errors).
    if(MSVC)
        target_link_options(throne-m1 PRIVATE /MANIFEST:NO)
    endif()
    target_link_libraries(throne-m1 PRIVATE dwmapi)
    # A GUI-subsystem executable needs the Qt entry point (WinMain -> main).
    # The target name differs between Qt versions.
    if(TARGET Qt6::EntryPointPrivate)
        target_link_libraries(throne-m1 PRIVATE Qt6::EntryPointPrivate)
    elseif(TARGET Qt6::EntryPoint)
        target_link_libraries(throne-m1 PRIVATE Qt6::EntryPoint)
    endif()
endif()

install(TARGETS throne-m1 RUNTIME DESTINATION bin)

if(UNIX AND NOT APPLE)
    install(FILES packaging/throne-m1.desktop DESTINATION share/applications)
    install(FILES resources/throne-m1.png DESTINATION share/icons/hicolor/256x256/apps)
    install(FILES packaging/70-throne-m1.rules DESTINATION lib/udev/rules.d)
endif()

enable_testing()
add_executable(test_protocol tests/test_protocol.cpp)
target_link_libraries(test_protocol PRIVATE throne_core Qt6::Test)
target_compile_definitions(test_protocol PRIVATE THRONE_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME ProtocolAndConfigTests COMMAND test_protocol)

add_executable(test_theme
    tests/test_theme.cpp
    src/gui/Theme.cpp
    src/gui/Theme.h
)
target_include_directories(test_theme PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(test_theme PRIVATE Qt6::Gui Qt6::Test)
add_test(NAME ThemeResolutionTests COMMAND test_theme)
