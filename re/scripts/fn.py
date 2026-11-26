import sys,re
src=open('/home/emre/Projeler/Antigravity/throne-m1/re/out/hid_funcs.c').read()
parts=re.split(r'(?m)^// ===== ',src)
for name in sys.argv[1:]:
    for p in parts:
        if p.split(' @ ')[0].endswith(name) or (' '+name) in p.split('\n')[0]:
            print('// =====',p); break
