// ===== D0 FUN_00438cd0 @ 00438cd0

void __thiscall FUN_00438cd0(int param_1,int param_2)

{
  int *piVar1;
  bool bVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar10;
  undefined4 *puVar5;
  long lVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  byte bVar11;
  char cVar12;
  char cVar13;
  uint uVar14;
  char *pcVar15;
  uint uVar16;
  undefined *puVar17;
  byte *pbVar18;
  int iVar19;
  undefined1 *_Dst;
  undefined4 *puVar20;
  int local_ac;
  uint local_a0;
  uint local_94;
  uint local_90;
  uint local_8c;
  uint local_88;
  uint local_84;
  undefined2 local_7e;
  undefined1 local_7c [100];
  byte local_18 [12];
  undefined1 *local_c;
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_18 + 0x14);
  local_8c = 0;
  puVar5 = (undefined4 *)FUN_0043ee30(DAT_009c181c + -0x10);
  lVar6 = _wcstol((wchar_t *)(puVar5 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar5 + 3;
  iVar8 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar8 + -1 < 1) {
    (**(code **)(*(int *)*puVar5 + 4))(puVar5);
  }
  local_94 = 0;
  local_88 = 0;
  do {
    if (local_94 < 9) {
      puVar17 = &DAT_009c1930 + lVar6 * 0x3ec + local_88;
    }
    else {
      puVar17 = (undefined *)0x0;
    }
    if (puVar17[8] == -0x70) {
      _memset((void *)(param_1 + 0xd76e0),0,0x400);
      *(undefined1 *)(param_1 + 0xd76e0) = 9;
      *(char *)(param_1 + 0xd76e1) = -0x70;
      bVar3 = puVar17[9];
      *(byte *)(param_1 + 0xd76e2) = bVar3 & 0xf;
      iVar8 = *(int *)(puVar17 + 0x10);
      *(undefined1 *)(param_1 + 0xd76e3) = *(undefined1 *)(iVar8 + 0x3fa);
      uVar14 = *(uint *)(iVar8 + 8);
      local_18[8] = 1;
      local_18[9] = 2;
      local_18[10] = 4;
      local_18[0xb] = 8;
      local_c = (undefined1 *)0x80402010;
      if (uVar14 != 0) {
        pbVar18 = (byte *)(param_1 + 0xd76e4);
        uVar16 = 0;
        do {
          FUN_00443850(&local_84,uVar16);
          if ((char)local_84 != '\x03') {
            uVar10 = (undefined1)(local_84 >> 8);
            local_7e = CONCAT11(uVar10,(&DAT_00624f20)[local_84 & 0xff]);
            if (uVar16 + 1 < uVar14) {
              FUN_00443850(&local_90,uVar16 + 1);
              uVar10 = local_7e._1_1_;
              if ((char)local_90 != '\x03') goto LAB_00438e6a;
              uVar14 = ((local_90 >> 8 & 0xff) * 0x100 + (local_90 >> 0x10 & 0xff)) * 0x100 +
                       (local_90 >> 0x18);
              if (0xfff < uVar14) {
                uVar14 = 0xfff;
              }
            }
            else {
LAB_00438e6a:
              uVar14 = 0;
            }
            uVar7 = CONCAT11((byte)local_7e,uVar10) & 0xffffff80;
            bVar11 = (byte)(uVar14 >> 8) & 0xf | (byte)uVar7;
            *pbVar18 = bVar11;
            bVar4 = (byte)(uVar7 >> 8);
            if (bVar4 < 0x91) {
              bVar11 = bVar11 | 0x30;
LAB_00438ed1:
              bVar4 = (byte)(uVar7 >> 8);
              *pbVar18 = bVar11;
            }
            else {
              if (bVar4 < 0xe8) {
                bVar11 = bVar11 | 0x20;
                uVar7 = (uint)local_18[(bVar4 & 7) + 8] << 8;
                goto LAB_00438ed1;
              }
              if ((byte)(bVar4 + 0x10) < 5) {
                bVar11 = bVar11 | 0x10;
                uVar7 = (uint)local_18[(bVar4 & 7) + 8] << 8;
                goto LAB_00438ed1;
              }
              if (bVar4 == 0xf5) {
                bVar11 = bVar11 | 0x40;
LAB_00438ece:
                uVar7 = (local_84 >> 0x18) << 8;
                goto LAB_00438ed1;
              }
              if (bVar4 == 0xf6) {
                bVar11 = bVar11 | 0x50;
                goto LAB_00438ece;
              }
              if (bVar4 == 0xf7) {
                bVar11 = bVar11 | 0x60;
                goto LAB_00438ece;
              }
            }
            pbVar18[1] = (byte)uVar14;
            pbVar18[2] = bVar4;
            pbVar18 = pbVar18 + 3;
          }
          uVar16 = uVar16 + 1;
          uVar14 = *(uint *)(iVar8 + 8);
        } while (uVar16 < uVar14);
      }
      bVar2 = false;
      iVar19 = 0x80;
      iVar8 = (uint)(bVar3 & 0xf) * 0x400 + param_1;
      pcVar9 = (char *)(iVar8 + 0xdc6e1);
      pcVar15 = (char *)(param_1 + 0xd76e1);
      do {
        if (pcVar15[-1] != pcVar9[-1]) {
          bVar2 = true;
        }
        if (*pcVar15 != *pcVar9) {
          bVar2 = true;
        }
        if (pcVar15[1] != pcVar9[1]) {
          bVar2 = true;
        }
        if (pcVar15[2] != pcVar9[2]) {
          bVar2 = true;
        }
        iVar19 = iVar19 + -1;
        pcVar9 = pcVar9 + 4;
        pcVar15 = pcVar15 + 4;
      } while (iVar19 != 0);
      iVar19 = 0;
      do {
        *(undefined1 *)(iVar8 + 0xdc6e0 + iVar19) = *(undefined1 *)(param_1 + 0xd76e0 + iVar19);
        iVar19 = iVar19 + 1;
      } while (iVar19 < 0x200);
      if ((param_2 != 0) && (bVar2)) {
        local_8c = 1;
      }
    }
    local_94 = local_94 + 1;
    local_88 = local_88 + 0x14;
  } while ((int)local_88 < 0xb4);
  if (local_8c != 0) {
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    _Dst = (undefined1 *)(param_1 + 0xd76e0);
    local_c = _Dst;
    do {
      _memset(_Dst,0,0x400);
      *(char *)(param_1 + 0xd76e2) = *(char *)(param_1 + 0xe1784);
      cVar12 = '\0';
      *(char *)(param_1 + 0xd76e1) = '\x11';
      *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
      cVar13 = '\0';
      *_Dst = 6;
      *(undefined2 *)(param_1 + 0xd76e3) = 1;
      iVar19 = 0x10;
      *(undefined1 *)(param_1 + 0xd76e5) = 0xff;
      iVar8 = DAT_00665958;
      pcVar9 = (char *)(param_1 + 0xd76e1);
      do {
        cVar12 = cVar12 + pcVar9[-1];
        cVar13 = cVar13 + *pcVar9;
        iVar19 = iVar19 + -1;
        pcVar9 = pcVar9 + 2;
      } while (iVar19 != 0);
      *(char *)(param_1 + 0xd76e4) = cVar12 + cVar13;
      if (((iVar8 != 0) || (iVar8 = *(int *)(param_1 + 0x23c), iVar8 != 0)) ||
         (iVar8 = *(int *)(param_1 + 0x240), iVar8 != 0)) {
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        HidD_SetFeature(iVar8,_Dst,0x20);
      }
      Sleep(0x3c);
      _memset(_Dst,0,0x400);
      iVar8 = DAT_00665958;
      *_Dst = 6;
      if (((iVar8 != 0) || (iVar8 = *(int *)(param_1 + 0x23c), iVar8 != 0)) ||
         (iVar8 = *(int *)(param_1 + 0x240), iVar8 != 0)) {
        HidD_GetFeature(iVar8,_Dst,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') break;
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
    Sleep(10);
    iVar8 = 0x14;
    puVar5 = (undefined4 *)(param_1 + 0xdc6e0);
    do {
      puVar20 = puVar5;
      for (iVar19 = 0x80; iVar19 != 0; iVar19 = iVar19 + -1) {
        *puVar20 = 0;
        puVar20 = puVar20 + 1;
      }
      iVar8 = iVar8 + -1;
      puVar5 = puVar5 + 0x100;
    } while (iVar8 != 0);
    local_84 = 0;
    local_ac = 0;
    do {
      if (local_84 < 9) {
        puVar17 = &DAT_009c1930 + lVar6 * 0x3ec + local_ac;
      }
      else {
        puVar17 = (undefined *)0x0;
      }
      if (puVar17[8] == -0x70) {
        local_90 = 0;
        _memset(_Dst,0,0x400);
        *_Dst = 9;
        *(undefined1 *)(param_1 + 0xd76e1) = 0x90;
        bVar3 = puVar17[9] & 0xf;
        local_18[0] = 1;
        local_18[1] = 2;
        local_18[2] = 4;
        local_18[3] = 8;
        *(byte *)(param_1 + 0xd76e2) = bVar3;
        local_88 = *(uint *)(puVar17 + 0x10);
        *(undefined1 *)(param_1 + 0xd76e3) = *(undefined1 *)(local_88 + 0x3fa);
        uVar14 = *(uint *)(local_88 + 8);
        local_18[4] = 0x10;
        local_18[5] = 0x20;
        local_18[6] = 0x40;
        local_18[7] = 0x80;
        if (uVar14 != 0) {
          uVar16 = 0;
          pbVar18 = (byte *)(param_1 + 0xd76e4);
          do {
            FUN_00443850(&local_8c,uVar16);
            if ((char)local_8c != '\x03') {
              local_7e = CONCAT11((&DAT_00624f20)[local_8c & 0xff],(char)(local_8c >> 8));
              if ((uVar16 + 1 < uVar14) &&
                 (FUN_00443850(&local_94,uVar16 + 1), (char)local_94 == '\x03')) {
                uVar14 = ((local_94 >> 8 & 0xff) * 0x100 + (local_94 >> 0x10 & 0xff)) * 0x100 +
                         (local_94 >> 0x18);
                if (0xfff < uVar14) {
                  uVar14 = 0xfff;
                }
              }
              else {
                uVar14 = 0;
              }
              uVar7 = local_7e & 0xffffff80;
              bVar11 = (byte)(uVar14 >> 8) & 0xf | (byte)uVar7;
              *pbVar18 = bVar11;
              bVar4 = (byte)(uVar7 >> 8);
              if (bVar4 < 0x91) {
                bVar11 = bVar11 | 0x30;
LAB_004392b8:
                bVar4 = (byte)(uVar7 >> 8);
                *pbVar18 = bVar11;
              }
              else {
                if (bVar4 < 0xe8) {
                  bVar11 = bVar11 | 0x20;
                  uVar7 = (uint)local_18[bVar4 & 7] << 8;
                  goto LAB_004392b8;
                }
                if ((byte)(bVar4 + 0x10) < 5) {
                  bVar11 = bVar11 | 0x10;
                  uVar7 = (uint)local_18[bVar4 & 7] << 8;
                  goto LAB_004392b8;
                }
                if (bVar4 == 0xf5) {
                  bVar11 = bVar11 | 0x40;
LAB_004392b2:
                  uVar7 = (local_8c >> 0x18) << 8;
                  goto LAB_004392b8;
                }
                if (bVar4 == 0xf6) {
                  bVar11 = bVar11 | 0x50;
                  goto LAB_004392b2;
                }
                if (bVar4 == 0xf7) {
                  bVar11 = bVar11 | 0x60;
                  goto LAB_004392b2;
                }
              }
              pbVar18[1] = (byte)uVar14;
              pbVar18[2] = bVar4;
              pbVar18 = pbVar18 + 3;
            }
            uVar16 = uVar16 + 1;
            uVar14 = *(uint *)(local_88 + 8);
          } while (uVar16 < uVar14);
        }
        iVar19 = 0x80;
        iVar8 = (uint)bVar3 * 0x400 + param_1;
        pcVar9 = (char *)(param_1 + 0xd76e1);
        pcVar15 = (char *)(iVar8 + 0xdc6e1);
        do {
          if (pcVar9[-1] != pcVar15[-1]) {
            local_90 = 1;
          }
          if (*pcVar9 != *pcVar15) {
            local_90 = 1;
          }
          if (pcVar9[1] != pcVar15[1]) {
            local_90 = 1;
          }
          if (pcVar9[2] != pcVar15[2]) {
            local_90 = 1;
          }
          iVar19 = iVar19 + -1;
          pcVar9 = pcVar9 + 4;
          pcVar15 = pcVar15 + 4;
        } while (iVar19 != 0);
        iVar19 = 0;
        do {
          *(undefined1 *)(iVar8 + 0xdc6e0 + iVar19) = local_c[iVar19];
          iVar19 = iVar19 + 1;
        } while (iVar19 < 0x200);
        _Dst = local_c;
        if ((param_2 != 0) && (local_90 != 0)) {
          local_a0 = (uint)*(byte *)(param_1 + 0xd76e3) * 3;
          local_88 = local_a0 / 0x19;
          bVar4 = (byte)local_88;
          if (local_a0 != local_88 * 0x19) {
            bVar4 = bVar4 + 1;
          }
          local_7e = local_7e & 0xff;
          if (bVar4 == 0) {
            bVar4 = 1;
          }
          if (bVar4 != 0) {
            local_88 = iVar8 + 0xdc6e4;
            local_7e = (ushort)(bVar4 & 0xf);
            do {
              uVar14 = local_88;
              _memset(_Dst,0,0x400);
              cVar12 = *(char *)(param_1 + 0xe1784);
              *(char *)(param_1 + 0xd76e2) = cVar12;
              *_Dst = 6;
              *(char *)(param_1 + 0xe1784) = cVar12 + '\x01';
              *(byte *)(param_1 + 0xd76e3) = local_7e._1_1_ << 4 | (byte)local_7e;
              *(undefined1 *)(param_1 + 0xd76e1) = 0x10;
              *(undefined1 *)(param_1 + 0xd76e4) = 0;
              if ((int)local_a0 < 0x1a) {
                *(char *)(param_1 + 0xd76e5) = (char)local_a0 + '\x01';
              }
              else {
                local_a0 = local_a0 - 0x19;
                *(undefined1 *)(param_1 + 0xd76e5) = 0x1a;
              }
              iVar8 = 0;
              *(byte *)(param_1 + 0xd76e6) = bVar3;
              do {
                *(undefined1 *)(param_1 + 0xd76e7 + iVar8) = *(undefined1 *)(iVar8 + uVar14);
                iVar8 = iVar8 + 1;
              } while (iVar8 < 0x19);
              *(undefined1 *)(param_1 + 0xd76e4) = 0;
              cVar12 = '\0';
              iVar8 = 0x10;
              cVar13 = '\0';
              pcVar9 = (char *)(param_1 + 0xd76e1);
              do {
                cVar12 = cVar12 + pcVar9[-1];
                cVar13 = cVar13 + *pcVar9;
                iVar8 = iVar8 + -1;
                pcVar9 = pcVar9 + 2;
              } while (iVar8 != 0);
              *(char *)(param_1 + 0xd76e4) = cVar12 + cVar13;
              FUN_005b8690(local_7c,_Dst,0x20);
              *(undefined4 *)(param_1 + 0xe1704) = 0;
              do {
                iVar8 = DAT_00665958;
                if (((DAT_00665958 != 0) || (iVar8 = *(int *)(param_1 + 0x23c), iVar8 != 0)) ||
                   (iVar8 = *(int *)(param_1 + 0x240), iVar8 != 0)) {
                  *(undefined4 *)(param_1 + 0xe1774) = 1;
                  HidD_SetFeature(iVar8,_Dst,0x20);
                }
                Sleep(0x78);
                _memset(_Dst,0,0x400);
                iVar8 = DAT_00665958;
                *_Dst = 6;
                if (((iVar8 != 0) || (iVar8 = *(int *)(param_1 + 0x23c), iVar8 != 0)) ||
                   (iVar8 = *(int *)(param_1 + 0x240), iVar8 != 0)) {
                  HidD_GetFeature(iVar8,_Dst,0x20);
                }
                if (*(char *)(param_1 + 0xd76e1) != '\0') break;
                FUN_005b8690(_Dst,local_7c,0x20);
                *(char *)(param_1 + 0xd76e2) = *(char *)(param_1 + 0xe1784);
                cVar13 = '\0';
                *(undefined1 *)(param_1 + 0xd76e4) = 0;
                *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
                cVar12 = '\0';
                iVar8 = 0x10;
                pcVar9 = (char *)(param_1 + 0xd76e1);
                do {
                  cVar13 = cVar13 + pcVar9[-1];
                  cVar12 = cVar12 + *pcVar9;
                  iVar8 = iVar8 + -1;
                  pcVar9 = pcVar9 + 2;
                } while (iVar8 != 0);
                *(char *)(param_1 + 0xd76e4) = cVar12 + cVar13;
                Sleep(0x3c);
                *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
                _Dst = (undefined1 *)(param_1 + 0xd76e0);
              } while (*(int *)(param_1 + 0xe1704) < 4);
              bVar11 = local_7e._1_1_ + 1;
              local_88 = local_88 + 0x19;
              local_7e = CONCAT11(bVar11,(byte)local_7e);
            } while (bVar11 < bVar4);
          }
        }
      }
      local_84 = local_84 + 1;
      local_ac = local_ac + 0x14;
    } while (local_ac < 0xb4);
  }
  __security_check_cookie(local_8 ^ (uint)(local_18 + 0x14));
  return;
}


// ===== D0 FUN_0043ca30 @ 0043ca30

void __fastcall FUN_0043ca30(int param_1)

{
  undefined1 *_Dst;
  char *pcVar1;
  char cVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  
  *(undefined4 *)(param_1 + 0xe1704) = 0;
  _Dst = (undefined1 *)(param_1 + 0xd76e0);
  do {
    pcVar1 = (char *)(param_1 + 0xd76e1);
    if (DAT_00665958 == 0) {
      if (*(int *)(param_1 + 0x23c) == 0) {
        if (*(int *)(param_1 + 0x240) != 0) {
          _memset(_Dst,0,0x400);
          *pcVar1 = '\x0f';
          *_Dst = 6;
          cVar3 = '\0';
          *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
          *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
          iVar5 = 0x10;
          *(undefined2 *)(param_1 + 0xd76e3) = 1;
          cVar2 = '\0';
          *(undefined1 *)(param_1 + 0xd76e5) = 0xff;
          do {
            cVar3 = cVar3 + pcVar1[-1];
            cVar2 = cVar2 + *pcVar1;
            iVar5 = iVar5 + -1;
            pcVar1 = pcVar1 + 2;
          } while (iVar5 != 0);
          *(char *)(param_1 + 0xd76e4) = cVar2 + cVar3;
          iVar5 = *(int *)(param_1 + 0x240);
          goto LAB_0043cb9c;
        }
      }
      else {
        _memset(_Dst,0,0x400);
        *pcVar1 = '\x0f';
        *_Dst = 6;
        cVar3 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        iVar5 = 0x10;
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        cVar2 = '\0';
        *(undefined1 *)(param_1 + 0xd76e5) = 0xff;
        do {
          cVar3 = cVar3 + pcVar1[-1];
          cVar2 = cVar2 + *pcVar1;
          iVar5 = iVar5 + -1;
          pcVar1 = pcVar1 + 2;
        } while (iVar5 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar2 + cVar3;
        iVar5 = *(int *)(param_1 + 0x23c);
LAB_0043cb9c:
        if (iVar5 != 0) goto LAB_0043cba4;
      }
    }
    else {
      _memset(_Dst,0,0x400);
      *pcVar1 = '\x0f';
      *_Dst = 6;
      cVar3 = '\0';
      *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
      *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
      iVar4 = 0x10;
      *(undefined2 *)(param_1 + 0xd76e3) = 1;
      cVar2 = '\0';
      *(undefined1 *)(param_1 + 0xd76e5) = 0xff;
      iVar5 = DAT_00665958;
      do {
        cVar3 = cVar3 + pcVar1[-1];
        cVar2 = cVar2 + *pcVar1;
        iVar4 = iVar4 + -1;
        pcVar1 = pcVar1 + 2;
      } while (iVar4 != 0);
      *(char *)(param_1 + 0xd76e4) = cVar2 + cVar3;
LAB_0043cba4:
      HidD_SetFeature(iVar5,_Dst,0x20);
    }
    Sleep(0x3c);
    _memset(_Dst,0,0x400);
    iVar5 = DAT_00665958;
    *_Dst = 6;
    if (((iVar5 != 0) || (iVar5 = *(int *)(param_1 + 0x23c), iVar5 != 0)) ||
       (iVar5 = *(int *)(param_1 + 0x240), iVar5 != 0)) {
      HidD_GetFeature(iVar5,_Dst,0x20);
    }
    if (*(char *)(param_1 + 0xd76e1) != '\0') {
      return;
    }
    Sleep(0x3c);
    *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    if (3 < *(int *)(param_1 + 0xe1704)) {
      return;
    }
  } while( true );
}


// ===== D0 FUN_0043a100 @ 0043a100

undefined4 __fastcall FUN_0043a100(int param_1)

{
  int *piVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  bool bVar5;
  undefined1 *puVar6;
  undefined4 *puVar7;
  long lVar8;
  undefined1 *puVar9;
  char *pcVar10;
  char cVar11;
  int iVar12;
  char cVar13;
  int iVar14;
  
  bVar5 = false;
  if (((DAT_00665958 != 0) || (*(int *)(param_1 + 0x240) != 0)) || (*(int *)(param_1 + 0x23c) != 0))
  {
    iVar14 = 0;
    do {
      iVar12 = 0xb;
      puVar6 = (undefined1 *)(param_1 + 0xdc6e0 + iVar14);
      do {
        *puVar6 = 0;
        puVar6 = puVar6 + 0x400;
        iVar12 = iVar12 + -1;
      } while (iVar12 != 0);
      iVar14 = iVar14 + 1;
    } while (iVar14 < 0x400);
    puVar6 = (undefined1 *)(param_1 + 0xd76e0);
    _memset(puVar6,0xff,0x400);
    *puVar6 = 0xc;
    *(undefined1 *)(param_1 + 0xd76e1) = 0x71;
    puVar7 = (undefined4 *)FUN_0043ee30(DAT_009c181c + -0x10);
    lVar8 = _wcstol((wchar_t *)(puVar7 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar7 + 3;
    iVar14 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar14 + -1 < 1) {
      (**(code **)(*(int *)*puVar7 + 4))(puVar7);
    }
    iVar14 = lVar8 * 0x3ec;
    *(undefined *)(param_1 + 0xd76e2) = (&DAT_009c1938)[iVar14];
    *(undefined *)(param_1 + 0xd76e3) = (&DAT_009c1939)[iVar14];
    *(undefined *)(param_1 + 0xd76e4) = (&DAT_009c193a)[iVar14];
    *(undefined *)(param_1 + 0xd76e5) = (&DAT_009c194c)[iVar14];
    *(undefined *)(param_1 + 0xd76e6) = (&DAT_009c194d)[iVar14];
    *(undefined *)(param_1 + 0xd76e7) = (&DAT_009c194e)[iVar14];
    *(undefined *)(param_1 + 0xd76e8) = (&DAT_009c1960)[iVar14];
    *(undefined *)(param_1 + 0xd76e9) = (&DAT_009c1961)[iVar14];
    *(undefined *)(param_1 + 0xd76ea) = (&DAT_009c1962)[iVar14];
    *(undefined *)(param_1 + 0xd76eb) = (&DAT_009c1974)[iVar14];
    *(undefined *)(param_1 + 0xd76ec) = (&DAT_009c1975)[iVar14];
    *(undefined *)(param_1 + 0xd76ed) = (&DAT_009c1976)[iVar14];
    *(undefined *)(param_1 + 0xd76ee) = (&DAT_009c1988)[iVar14];
    *(undefined *)(param_1 + 0xd76ef) = (&DAT_009c1989)[iVar14];
    *(undefined *)(param_1 + 0xd76f0) = (&DAT_009c198a)[iVar14];
    *(undefined *)(param_1 + 0xd76f1) = (&DAT_009c199c)[iVar14];
    *(undefined *)(param_1 + 0xd76f2) = (&DAT_009c199d)[iVar14];
    *(undefined *)(param_1 + 0xd76f3) = (&DAT_009c199e)[iVar14];
    *(undefined *)(param_1 + 0xd76f4) = (&DAT_009c19b0)[iVar14];
    *(undefined *)(param_1 + 0xd76f5) = (&DAT_009c19b1)[iVar14];
    uVar2 = *(undefined1 *)(param_1 + 0xd76ef);
    *(undefined *)(param_1 + 0xd76f6) = (&DAT_009c19b2)[iVar14];
    uVar3 = *(undefined1 *)(param_1 + 0xd76f0);
    *(undefined *)(param_1 + 0xd76f7) = (&DAT_009c19c4)[iVar14];
    *(undefined *)(param_1 + 0xd76f8) = (&DAT_009c19c5)[iVar14];
    *(undefined *)(param_1 + 0xd76f9) = (&DAT_009c19c6)[iVar14];
    *(undefined *)(param_1 + 0xd76fa) = (&DAT_009c19d8)[iVar14];
    *(undefined *)(param_1 + 0xd76fb) = (&DAT_009c19d9)[iVar14];
    uVar4 = *(undefined1 *)(param_1 + 0xd76ee);
    *(undefined *)(param_1 + 0xd76fc) = (&DAT_009c19da)[iVar14];
    *(undefined1 *)(param_1 + 0xd76ee) = *(undefined1 *)(param_1 + 0xd76eb);
    *(undefined1 *)(param_1 + 0xd76eb) = uVar4;
    iVar14 = 0;
    *(undefined1 *)(param_1 + 0xd76ef) = *(undefined1 *)(param_1 + 0xd76ec);
    *(undefined1 *)(param_1 + 0xd76ec) = uVar2;
    *(undefined1 *)(param_1 + 0xd76f0) = *(undefined1 *)(param_1 + 0xd76ed);
    *(undefined1 *)(param_1 + 0xd76ed) = uVar3;
    do {
      if ((puVar6[iVar14] != *(char *)(param_1 + 0xd7ae0 + iVar14)) && (1 < iVar14)) {
        bVar5 = true;
      }
      iVar14 = iVar14 + 1;
    } while (iVar14 < 0x1d);
    puVar9 = (undefined1 *)(param_1 + 0xd7ae0);
    for (iVar14 = 0x1d; iVar14 != 0; iVar14 = iVar14 + -1) {
      *puVar9 = *puVar6;
      puVar6 = puVar6 + 1;
      puVar9 = puVar9 + 1;
    }
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    puVar6 = (undefined1 *)(param_1 + 0xd76e0);
    do {
      if (bVar5) {
        _memset(puVar6,0,0x400);
        *puVar6 = 6;
        *(char *)(param_1 + 0xd76e1) = '\x01';
        iVar14 = 0x1d;
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        puVar9 = (undefined1 *)(param_1 + 0xd76e5);
        do {
          *puVar9 = puVar9[0x3fd];
          puVar9[1] = puVar9[0x3fe];
          puVar9[2] = puVar9[0x3ff];
          iVar14 = iVar14 + -1;
          puVar9 = puVar9 + 3;
        } while (iVar14 != 0);
        *(undefined1 *)(param_1 + 0xd76e4) = 0;
        iVar14 = DAT_00665958;
        cVar13 = '\0';
        iVar12 = 0x10;
        cVar11 = '\0';
        pcVar10 = (char *)(param_1 + 0xd76e1);
        do {
          cVar13 = cVar13 + pcVar10[-1];
          cVar11 = cVar11 + *pcVar10;
          iVar12 = iVar12 + -1;
          pcVar10 = pcVar10 + 2;
        } while (iVar12 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar11 + cVar13;
        if (((iVar14 != 0) || (iVar14 = *(int *)(param_1 + 0x23c), iVar14 != 0)) ||
           (iVar14 = *(int *)(param_1 + 0x240), iVar14 != 0)) {
          HidD_SetFeature(iVar14,puVar6,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
      }
      Sleep(0x3c);
      if (!bVar5) {
        return 0;
      }
      _memset(puVar6,0,0x400);
      iVar14 = DAT_00665958;
      *puVar6 = 6;
      if (((iVar14 != 0) || (iVar14 = *(int *)(param_1 + 0x23c), iVar14 != 0)) ||
         (iVar14 = *(int *)(param_1 + 0x240), iVar14 != 0)) {
        HidD_GetFeature(iVar14,puVar6,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') {
        return 0;
      }
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
  }
  return 0;
}


// ===== D0 FUN_0043a500 @ 0043a500

/* WARNING: Removing unreachable block (ram,0x0043a767) */
/* WARNING: Removing unreachable block (ram,0x0043a7b7) */

undefined4 __fastcall FUN_0043a500(int param_1)

{
  int *piVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined4 uVar5;
  bool bVar6;
  bool bVar7;
  undefined4 *puVar8;
  long lVar9;
  char *pcVar10;
  char cVar11;
  int iVar12;
  int iVar13;
  char cVar14;
  undefined1 *puVar15;
  int iVar16;
  undefined1 *puVar17;
  code *pcVar18;
  bool bVar19;
  bool bVar20;
  bool bVar21;
  bool bVar22;
  bool bVar23;
  bool bVar24;
  bool bVar25;
  int local_1c;
  int local_18;
  int local_14;
  
  if (((DAT_00665958 != 0) || (*(int *)(param_1 + 0x240) != 0)) || (*(int *)(param_1 + 0x23c) != 0))
  {
    puVar17 = (undefined1 *)(param_1 + 0xd76e0);
    _memset(puVar17,0,0x400);
    *puVar17 = 9;
    *(undefined2 *)(param_1 + 0xd76e1) = 0x5581;
    puVar8 = (undefined4 *)FUN_0043ee30(DAT_009c181c + -0x10);
    lVar9 = _wcstol((wchar_t *)(puVar8 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar8 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar8 + 4))(puVar8);
    }
    iVar12 = lVar9 * 0x3ec;
    cVar11 = (&DAT_009c19e8)[iVar12];
    if (cVar11 == '\0') {
      *(undefined1 *)(param_1 + 0xd96e0) = 8;
    }
    else if (cVar11 == '\x01') {
      *(undefined1 *)(param_1 + 0xd96e0) = 4;
    }
    else if (cVar11 == '\x02') {
      *(undefined1 *)(param_1 + 0xd96e0) = 2;
    }
    else if (cVar11 == '\x03') {
      *(undefined1 *)(param_1 + 0xd96e0) = 1;
    }
    else if (cVar11 == '\x04') {
      *(undefined1 *)(param_1 + 0xd96e0) = 0x11;
    }
    else if (cVar11 == '\x05') {
      *(undefined1 *)(param_1 + 0xd96e0) = 0x12;
    }
    else {
      *(undefined1 *)(param_1 + 0xd96e0) = 0x14;
    }
    bVar19 = *(char *)(param_1 + 0xd96e0) != *(char *)(param_1 + 0xd9ae0);
    if (bVar19) {
      *(char *)(param_1 + 0xd9ae0) = *(char *)(param_1 + 0xd96e0);
    }
    puVar8 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c1904 + iVar12) + -0x10);
    lVar9 = _wcstol((wchar_t *)(puVar8 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar8 + 3;
    iVar13 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar13 + -1 < 1) {
      (**(code **)(*(int *)*puVar8 + 4))(puVar8);
    }
    if (lVar9 == 1) {
      *(undefined1 *)(param_1 + 0xd9ee0) = 1;
    }
    else if (lVar9 == 2) {
      *(undefined1 *)(param_1 + 0xd9ee0) = 2;
    }
    else {
      *(undefined1 *)(param_1 + 0xd9ee0) = 7;
    }
    bVar20 = *(char *)(param_1 + 0xd9ee0) != *(char *)(param_1 + 0xda2e0);
    if (bVar20) {
      *(char *)(param_1 + 0xda2e0) = *(char *)(param_1 + 0xd9ee0);
    }
    puVar8 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c190c + iVar12) + -0x10);
    lVar9 = _wcstol((wchar_t *)(puVar8 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar8 + 3;
    iVar13 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar13 + -1 < 1) {
      (**(code **)(*(int *)*puVar8 + 4))(puVar8);
    }
    cVar11 = (char)lVar9;
    *(char *)(param_1 + 0xda6e0) = cVar11;
    bVar21 = cVar11 != *(char *)(param_1 + 0xdaae0);
    if (bVar21) {
      *(char *)(param_1 + 0xdaae0) = cVar11;
    }
    uVar2 = (&DAT_009c1c1c)[iVar12];
    uVar3 = (&DAT_009c1c3e)[iVar12];
    _memset((void *)(param_1 + 0xd86e0),0,0x400);
    puVar15 = (undefined1 *)(param_1 + 0xd86e3);
    *(undefined1 *)(param_1 + 0xd86e0) = uVar3;
    iVar13 = 0;
    *(undefined1 *)(param_1 + 0xd86e1) = uVar2;
    do {
      iVar16 = iVar13;
      if (7 < iVar13) {
        iVar16 = 0;
      }
      puVar15[-1] = (char)(&DAT_006659e0)[*(ushort *)(&DAT_009c1c1e + iVar16 * 2 + iVar12)];
      iVar16 = iVar13;
      if (7 < iVar13) {
        iVar16 = 0;
      }
      *puVar15 = *(undefined1 *)
                  ((int)&DAT_006659e0 +
                  (uint)*(ushort *)(&DAT_009c1c1e + iVar16 * 2 + iVar12) * 2 + 1);
      iVar16 = iVar13;
      if (7 < iVar13) {
        iVar16 = 0;
      }
      puVar15[0xf] = (char)(&DAT_006659e0)[*(ushort *)(&DAT_009c1c2e + iVar16 * 2 + iVar12)];
      iVar16 = iVar13;
      if (7 < iVar13) {
        iVar16 = 0;
      }
      iVar13 = iVar13 + 1;
      puVar15[0x10] =
           *(undefined1 *)
            ((int)&DAT_006659e0 + (uint)*(ushort *)(&DAT_009c1c2e + iVar16 * 2 + iVar12) * 2 + 1);
      puVar15 = puVar15 + 2;
    } while (iVar13 < 7);
    bVar6 = false;
    pcVar10 = (char *)(param_1 + 0xd8ae0);
    iVar13 = 0x11;
    do {
      iVar16 = iVar13;
      cVar11 = *pcVar10;
      *pcVar10 = pcVar10[-0x400];
      if (pcVar10[-0x400] != cVar11) {
        bVar6 = true;
      }
      cVar11 = pcVar10[1];
      pcVar10[1] = pcVar10[-0x3ff];
      if (pcVar10[-0x3ff] != cVar11) {
        bVar6 = true;
      }
      iVar13 = iVar16 + -1;
      pcVar10 = pcVar10 + 2;
    } while (iVar13 != 0);
    uVar5 = *(undefined4 *)(&DAT_009c1c40 + iVar12);
    *(char *)(param_1 + 0xd8ee0) = (char)uVar5;
    *(char *)(param_1 + 0xd8ee1) = (char)((uint)uVar5 >> 8);
    *(char *)(param_1 + 0xd8ee2) = (char)((uint)uVar5 >> 0x10);
    uVar5 = *(undefined4 *)(&DAT_009c1c44 + iVar12);
    *(char *)(param_1 + 0xd8ee3) = (char)uVar5;
    *(char *)(param_1 + 0xd8ee4) = (char)((uint)uVar5 >> 8);
    *(char *)(param_1 + 0xd8ee5) = (char)((uint)uVar5 >> 0x10);
    uVar5 = *(undefined4 *)(&DAT_009c1c48 + iVar12);
    *(char *)(param_1 + 0xd8ee6) = (char)uVar5;
    *(char *)(param_1 + 0xd8ee7) = (char)((uint)uVar5 >> 8);
    *(char *)(param_1 + 0xd8ee8) = (char)((uint)uVar5 >> 0x10);
    uVar5 = *(undefined4 *)(&DAT_009c1c4c + iVar12);
    *(char *)(param_1 + 0xd8ee9) = (char)uVar5;
    *(char *)(param_1 + 0xd8eea) = (char)((uint)uVar5 >> 8);
    *(char *)(param_1 + 0xd8eeb) = (char)((uint)uVar5 >> 0x10);
    uVar5 = *(undefined4 *)(&DAT_009c1c50 + iVar12);
    *(char *)(param_1 + 0xd8eec) = (char)uVar5;
    *(char *)(param_1 + 0xd8eed) = (char)((uint)uVar5 >> 8);
    *(char *)(param_1 + 0xd8eee) = (char)((uint)uVar5 >> 0x10);
    uVar5 = *(undefined4 *)(&DAT_009c1c54 + iVar12);
    *(char *)(param_1 + 0xd8eef) = (char)uVar5;
    *(char *)(param_1 + 0xd8ef0) = (char)((uint)uVar5 >> 8);
    *(char *)(param_1 + 0xd8ef1) = (char)((uint)uVar5 >> 0x10);
    uVar5 = *(undefined4 *)(&DAT_009c1c58 + iVar12);
    *(char *)(param_1 + 0xd8ef2) = (char)uVar5;
    *(char *)(param_1 + 0xd8ef3) = (char)((uint)uVar5 >> 8);
    *(char *)(param_1 + 0xd8ef4) = (char)((uint)uVar5 >> 0x10);
    uVar5 = *(undefined4 *)(&DAT_009c1c5c + iVar12);
    *(char *)(param_1 + 0xd8ef5) = (char)uVar5;
    iVar16 = iVar16 + 3;
    *(char *)(param_1 + 0xd8ef7) = (char)((uint)uVar5 >> 0x10);
    *(char *)(param_1 + 0xd8ef6) = (char)((uint)uVar5 >> 8);
    bVar7 = false;
    pcVar10 = (char *)(param_1 + 0xd92e0);
    do {
      cVar11 = *pcVar10;
      *pcVar10 = pcVar10[-0x400];
      if (pcVar10[-0x400] != cVar11) {
        bVar7 = true;
      }
      cVar11 = pcVar10[1];
      pcVar10[1] = pcVar10[-0x3ff];
      if (pcVar10[-0x3ff] != cVar11) {
        bVar7 = true;
      }
      cVar11 = pcVar10[2];
      pcVar10[2] = pcVar10[-0x3fe];
      if (pcVar10[-0x3fe] != cVar11) {
        bVar7 = true;
      }
      cVar11 = pcVar10[3];
      pcVar10[3] = pcVar10[-0x3fd];
      if (pcVar10[-0x3fd] != cVar11) {
        bVar7 = true;
      }
      cVar11 = pcVar10[4];
      pcVar10[4] = pcVar10[-0x3fc];
      if (pcVar10[-0x3fc] != cVar11) {
        bVar7 = true;
      }
      cVar11 = pcVar10[5];
      pcVar10[5] = pcVar10[-0x3fb];
      if (pcVar10[-0x3fb] != cVar11) {
        bVar7 = true;
      }
      iVar16 = iVar16 + -1;
      pcVar10 = pcVar10 + 6;
    } while (iVar16 != 0);
    _memset((char *)(param_1 + 0xd7ee0),0,0x400);
    bVar4 = (&DAT_009c19f4)[iVar12];
    *(byte *)(param_1 + 0xd7ee1) = bVar4;
    *(byte *)(param_1 + 0xd7ee2) =
         ((&DAT_009c19ec)[bVar4 + 0x15 + iVar12] + '\x01') * '\x10' |
         (&DAT_009c19ec)[bVar4 + 0xb + iVar12] + 1 & 0xf;
    *(undefined *)(param_1 + 0xd7ee3) = (&DAT_009c1c01)[iVar12];
    cVar11 = *(char *)(param_1 + 0xd7ee0);
    bVar22 = cVar11 != *(char *)(param_1 + 0xd82e0);
    *(char *)(param_1 + 0xd82e0) = cVar11;
    cVar11 = *(char *)(param_1 + 0xd7ee1);
    bVar23 = cVar11 != *(char *)(param_1 + 0xd82e1);
    *(char *)(param_1 + 0xd82e1) = cVar11;
    cVar11 = *(char *)(param_1 + 0xd7ee2);
    bVar24 = cVar11 != *(char *)(param_1 + 0xd82e2);
    *(char *)(param_1 + 0xd82e2) = cVar11;
    cVar11 = *(char *)(param_1 + 0xd7ee3);
    bVar25 = cVar11 != *(char *)(param_1 + 0xd82e3);
    *(char *)(param_1 + 0xd82e3) = cVar11;
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar6) {
        _memset(puVar17,0,0x400);
        *puVar17 = 6;
        *(undefined1 *)(param_1 + 0xd76e1) = 2;
        cVar11 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        cVar14 = '\0';
        *(undefined1 *)(param_1 + 0xd76e5) = *(undefined1 *)(param_1 + 0xd86e0);
        *(undefined2 *)(param_1 + 0xd76e3) = 2;
        *(undefined1 *)(param_1 + 0xd76e6) = *(undefined1 *)(param_1 + 0xd86e1);
        *(undefined1 *)(param_1 + 0xd76e7) = *(undefined1 *)(param_1 + 0xd86e2);
        *(undefined1 *)(param_1 + 0xd76e8) = *(undefined1 *)(param_1 + 0xd86e3);
        *(undefined1 *)(param_1 + 0xd76e9) = *(undefined1 *)(param_1 + 0xd86e4);
        *(undefined1 *)(param_1 + 0xd76ea) = *(undefined1 *)(param_1 + 0xd86e5);
        *(undefined1 *)(param_1 + 0xd76eb) = *(undefined1 *)(param_1 + 0xd86e6);
        *(undefined1 *)(param_1 + 0xd76ec) = *(undefined1 *)(param_1 + 0xd86e7);
        *(undefined1 *)(param_1 + 0xd76ed) = *(undefined1 *)(param_1 + 0xd86e8);
        *(undefined1 *)(param_1 + 0xd76ee) = *(undefined1 *)(param_1 + 0xd86e9);
        *(undefined1 *)(param_1 + 0xd76ef) = *(undefined1 *)(param_1 + 0xd86ea);
        *(undefined1 *)(param_1 + 0xd76f0) = *(undefined1 *)(param_1 + 0xd86eb);
        *(undefined1 *)(param_1 + 0xd76f1) = *(undefined1 *)(param_1 + 0xd86ec);
        *(undefined1 *)(param_1 + 0xd76f2) = *(undefined1 *)(param_1 + 0xd86ed);
        *(undefined1 *)(param_1 + 0xd76f3) = *(undefined1 *)(param_1 + 0xd86ee);
        *(undefined1 *)(param_1 + 0xd76f4) = *(undefined1 *)(param_1 + 0xd86ef);
        *(undefined1 *)(param_1 + 0xd76f5) = *(undefined1 *)(param_1 + 0xd86f0);
        *(undefined1 *)(param_1 + 0xd76f6) = *(undefined1 *)(param_1 + 0xd86f1);
        *(undefined1 *)(param_1 + 0xd76e4) = 0;
        iVar12 = DAT_00665958;
        local_14 = 0x10;
        pcVar10 = (char *)(param_1 + 0xd76e1);
        do {
          cVar11 = cVar11 + pcVar10[-1];
          cVar14 = cVar14 + *pcVar10;
          local_14 = local_14 + -1;
          pcVar10 = pcVar10 + 2;
        } while (local_14 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar11 + cVar14;
        if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,puVar17,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
      }
      if (!bVar6) break;
      _memset(puVar17,0,0x400);
      iVar12 = DAT_00665958;
      *puVar17 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        HidD_GetFeature(iVar12,puVar17,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') break;
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar6) {
        _memset(puVar17,0,0x400);
        *puVar17 = 6;
        *(undefined1 *)(param_1 + 0xd76e1) = 2;
        cVar11 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        cVar14 = '\0';
        *(undefined1 *)(param_1 + 0xd76e5) = *(undefined1 *)(param_1 + 0xd86e0);
        *(undefined2 *)(param_1 + 0xd76e3) = 0x12;
        *(undefined1 *)(param_1 + 0xd76e6) = *(undefined1 *)(param_1 + 0xd86e1);
        *(undefined1 *)(param_1 + 0xd76e7) = *(undefined1 *)(param_1 + 0xd86f2);
        *(undefined1 *)(param_1 + 0xd76e8) = *(undefined1 *)(param_1 + 0xd86f3);
        *(undefined1 *)(param_1 + 0xd76e9) = *(undefined1 *)(param_1 + 0xd86f4);
        *(undefined1 *)(param_1 + 0xd76ea) = *(undefined1 *)(param_1 + 0xd86f5);
        *(undefined1 *)(param_1 + 0xd76eb) = *(undefined1 *)(param_1 + 0xd86f6);
        *(undefined1 *)(param_1 + 0xd76ec) = *(undefined1 *)(param_1 + 0xd86f7);
        *(undefined1 *)(param_1 + 0xd76ed) = *(undefined1 *)(param_1 + 0xd86f8);
        *(undefined1 *)(param_1 + 0xd76ee) = *(undefined1 *)(param_1 + 0xd86f9);
        *(undefined1 *)(param_1 + 0xd76ef) = *(undefined1 *)(param_1 + 0xd86fa);
        *(undefined1 *)(param_1 + 0xd76f0) = *(undefined1 *)(param_1 + 0xd86fb);
        *(undefined1 *)(param_1 + 0xd76f1) = *(undefined1 *)(param_1 + 0xd86fc);
        *(undefined1 *)(param_1 + 0xd76f2) = *(undefined1 *)(param_1 + 0xd86fd);
        *(undefined1 *)(param_1 + 0xd76f3) = *(undefined1 *)(param_1 + 0xd86fe);
        *(undefined1 *)(param_1 + 0xd76f4) = *(undefined1 *)(param_1 + 0xd86ff);
        *(undefined1 *)(param_1 + 0xd76f5) = *(undefined1 *)(param_1 + 0xd8700);
        *(undefined1 *)(param_1 + 0xd76f6) = *(undefined1 *)(param_1 + 0xd8701);
        *(undefined1 *)(param_1 + 0xd76e4) = 0;
        iVar12 = DAT_00665958;
        local_14 = 0x10;
        pcVar10 = (char *)(param_1 + 0xd76e1);
        do {
          cVar11 = cVar11 + pcVar10[-1];
          cVar14 = cVar14 + *pcVar10;
          local_14 = local_14 + -1;
          pcVar10 = pcVar10 + 2;
        } while (local_14 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar11 + cVar14;
        if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,puVar17,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
      }
      if (!bVar6) break;
      _memset(puVar17,0,0x400);
      iVar12 = DAT_00665958;
      *puVar17 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        HidD_GetFeature(iVar12,puVar17,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') break;
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar7) {
        _memset(puVar17,0,0x400);
        *puVar17 = 6;
        *(undefined1 *)(param_1 + 0xd76e1) = 3;
        cVar11 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        cVar14 = '\0';
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        *(undefined1 *)(param_1 + 0xd76e5) = *(undefined1 *)(param_1 + 0xd8ee0);
        *(undefined1 *)(param_1 + 0xd76e6) = *(undefined1 *)(param_1 + 0xd8ee1);
        *(undefined1 *)(param_1 + 0xd76e7) = *(undefined1 *)(param_1 + 0xd8ee2);
        *(undefined1 *)(param_1 + 0xd76e8) = *(undefined1 *)(param_1 + 0xd8ee3);
        *(undefined1 *)(param_1 + 0xd76e9) = *(undefined1 *)(param_1 + 0xd8ee4);
        *(undefined1 *)(param_1 + 0xd76ea) = *(undefined1 *)(param_1 + 0xd8ee5);
        *(undefined1 *)(param_1 + 0xd76eb) = *(undefined1 *)(param_1 + 0xd8ee6);
        *(undefined1 *)(param_1 + 0xd76ec) = *(undefined1 *)(param_1 + 0xd8ee7);
        *(undefined1 *)(param_1 + 0xd76ed) = *(undefined1 *)(param_1 + 0xd8ee8);
        *(undefined1 *)(param_1 + 0xd76ee) = *(undefined1 *)(param_1 + 0xd8ee9);
        *(undefined1 *)(param_1 + 0xd76ef) = *(undefined1 *)(param_1 + 0xd8eea);
        *(undefined1 *)(param_1 + 0xd76f0) = *(undefined1 *)(param_1 + 0xd8eeb);
        *(undefined1 *)(param_1 + 0xd76f1) = *(undefined1 *)(param_1 + 0xd8eec);
        *(undefined1 *)(param_1 + 0xd76f2) = *(undefined1 *)(param_1 + 0xd8eed);
        *(undefined1 *)(param_1 + 0xd76f3) = *(undefined1 *)(param_1 + 0xd8eee);
        *(undefined1 *)(param_1 + 0xd76f4) = *(undefined1 *)(param_1 + 0xd8eef);
        *(undefined1 *)(param_1 + 0xd76f5) = *(undefined1 *)(param_1 + 0xd8ef0);
        *(undefined1 *)(param_1 + 0xd76f6) = *(undefined1 *)(param_1 + 0xd8ef1);
        *(undefined1 *)(param_1 + 0xd76f7) = *(undefined1 *)(param_1 + 0xd8ef2);
        *(undefined1 *)(param_1 + 0xd76f8) = *(undefined1 *)(param_1 + 0xd8ef3);
        *(undefined1 *)(param_1 + 0xd76f9) = *(undefined1 *)(param_1 + 0xd8ef4);
        *(undefined1 *)(param_1 + 0xd76fa) = *(undefined1 *)(param_1 + 0xd8ef5);
        *(undefined1 *)(param_1 + 0xd76fb) = *(undefined1 *)(param_1 + 0xd8ef6);
        *(undefined1 *)(param_1 + 0xd76fc) = *(undefined1 *)(param_1 + 0xd8ef7);
        *(undefined1 *)(param_1 + 0xd76e4) = 0;
        iVar12 = DAT_00665958;
        local_14 = 0x10;
        pcVar10 = (char *)(param_1 + 0xd76e1);
        do {
          cVar11 = cVar11 + pcVar10[-1];
          cVar14 = cVar14 + *pcVar10;
          local_14 = local_14 + -1;
          pcVar10 = pcVar10 + 2;
        } while (local_14 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar11 + cVar14;
        if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,puVar17,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
      }
      if (!bVar7) break;
      _memset(puVar17,0,0x400);
      iVar12 = DAT_00665958;
      *puVar17 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        HidD_GetFeature(iVar12,puVar17,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') break;
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar19) {
        _memset(puVar17,0,0x400);
        *puVar17 = 6;
        *(undefined1 *)(param_1 + 0xd76e1) = 4;
        cVar11 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        cVar14 = '\0';
        *(undefined1 *)(param_1 + 0xd76e5) = *(undefined1 *)(param_1 + 0xd96e0);
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        iVar12 = DAT_00665958;
        local_14 = 0x10;
        pcVar10 = (char *)(param_1 + 0xd76e1);
        do {
          cVar11 = cVar11 + pcVar10[-1];
          cVar14 = cVar14 + *pcVar10;
          local_14 = local_14 + -1;
          pcVar10 = pcVar10 + 2;
        } while (local_14 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar11 + cVar14;
        if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,puVar17,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
      }
      if (!bVar19) break;
      _memset(puVar17,0,0x400);
      iVar12 = DAT_00665958;
      *puVar17 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        HidD_GetFeature(iVar12,puVar17,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') break;
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar20) {
        _memset(puVar17,0,0x400);
        *puVar17 = 6;
        *(undefined1 *)(param_1 + 0xd76e1) = 5;
        cVar11 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        cVar14 = '\0';
        *(undefined1 *)(param_1 + 0xd76e5) = *(undefined1 *)(param_1 + 0xd9ee0);
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        iVar12 = DAT_00665958;
        local_18 = 0x10;
        pcVar10 = (char *)(param_1 + 0xd76e1);
        do {
          cVar11 = cVar11 + pcVar10[-1];
          cVar14 = cVar14 + *pcVar10;
          local_18 = local_18 + -1;
          pcVar10 = pcVar10 + 2;
        } while (local_18 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar11 + cVar14;
        if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,puVar17,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
      }
      if (!bVar20) break;
      _memset(puVar17,0,0x400);
      iVar12 = DAT_00665958;
      *puVar17 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        HidD_GetFeature(iVar12,puVar17,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') break;
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar21) {
        _memset(puVar17,0,0x400);
        *puVar17 = 6;
        *(undefined1 *)(param_1 + 0xd76e1) = 9;
        cVar11 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        cVar14 = '\0';
        *(undefined1 *)(param_1 + 0xd76e5) = *(undefined1 *)(param_1 + 0xda6e0);
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        iVar12 = DAT_00665958;
        local_1c = 0x10;
        pcVar10 = (char *)(param_1 + 0xd76e1);
        do {
          cVar11 = cVar11 + pcVar10[-1];
          cVar14 = cVar14 + *pcVar10;
          local_1c = local_1c + -1;
          pcVar10 = pcVar10 + 2;
        } while (local_1c != 0);
        *(char *)(param_1 + 0xd76e4) = cVar11 + cVar14;
        if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,puVar17,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
      }
      if (!bVar21) break;
      _memset(puVar17,0,0x400);
      iVar12 = DAT_00665958;
      *puVar17 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        HidD_GetFeature(iVar12,puVar17,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') break;
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
    pcVar18 = Sleep_exref;
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar25 || (bVar24 || (bVar23 || bVar22))) {
        _memset((undefined1 *)(param_1 + 0xd76e0),0,0x400);
        *(undefined1 *)(param_1 + 0xd76e0) = 6;
        *(undefined1 *)(param_1 + 0xd76e1) = 6;
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        puVar17 = (undefined1 *)(param_1 + 0xd7ee0);
        puVar15 = (undefined1 *)(param_1 + 0xd76e5);
        for (iVar12 = 0x19; iVar12 != 0; iVar12 = iVar12 + -1) {
          *puVar15 = *puVar17;
          puVar17 = puVar17 + 1;
          puVar15 = puVar15 + 1;
        }
        cVar11 = '\0';
        *(undefined1 *)(param_1 + 0xd76e4) = 0;
        iVar12 = DAT_00665958;
        cVar14 = '\0';
        iVar13 = 0x10;
        pcVar10 = (char *)(param_1 + 0xd76e1);
        do {
          cVar11 = cVar11 + pcVar10[-1];
          cVar14 = cVar14 + *pcVar10;
          iVar13 = iVar13 + -1;
          pcVar10 = pcVar10 + 2;
        } while (iVar13 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar11 + cVar14;
        if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,param_1 + 0xd76e0,0x21);
        }
        pcVar18 = Sleep_exref;
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
      }
      puVar17 = (undefined1 *)(param_1 + 0xd76e0);
      if (!bVar25 && (!bVar24 && (!bVar23 && !bVar22))) {
        return 0;
      }
      _memset(puVar17,0,0x400);
      iVar12 = DAT_00665958;
      *puVar17 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        HidD_GetFeature(iVar12,puVar17,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') {
        return 0;
      }
      (*pcVar18)(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
  }
  return 0;
}


// ===== D0 FUN_0043b560 @ 0043b560

undefined4 __fastcall FUN_0043b560(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 *puVar4;
  long lVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  char *pcVar9;
  char cVar10;
  code *pcVar11;
  int iVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  
  if (((DAT_00665958 != 0) || (*(int *)(param_1 + 0x240) != 0)) || (*(int *)(param_1 + 0x23c) != 0))
  {
    puVar4 = (undefined4 *)FUN_0043ee30(DAT_009c181c + -0x10);
    lVar5 = _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar4 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))(puVar4);
    }
    iVar6 = lVar5 * 0x3ec;
    puVar4 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c18fc + iVar6) + -0x10);
    lVar5 = _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar4 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))(puVar4);
    }
    puVar4 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c18f4 + iVar6) + -0x10);
    lVar7 = _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar4 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))(puVar4);
    }
    puVar4 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c1914 + iVar6) + -0x10);
    lVar8 = _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar4 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))(puVar4);
    }
    pcVar11 = HidD_GetFeature_exref;
    *(char *)(param_1 + 0xdaee1) = (char)lVar8;
    *(char *)(param_1 + 0xdaee2) = (char)lVar7;
    cVar3 = (char)lVar5;
    *(char *)(param_1 + 0xdaee0) = cVar3;
    bVar13 = cVar3 != *(char *)(param_1 + 0xdb2e0);
    *(char *)(param_1 + 0xdb2e0) = cVar3;
    cVar3 = *(char *)(param_1 + 0xdaee1);
    bVar14 = cVar3 != *(char *)(param_1 + 0xdb2e1);
    *(char *)(param_1 + 0xdb2e1) = cVar3;
    cVar3 = *(char *)(param_1 + 0xdaee2);
    bVar15 = cVar3 != *(char *)(param_1 + 0xdb2e2);
    *(char *)(param_1 + 0xdb2e2) = cVar3;
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar15 || (bVar14 || bVar13)) {
        puVar2 = (undefined1 *)(param_1 + 0xd76e0);
        _memset(puVar2,0,0x400);
        *puVar2 = 6;
        *(char *)(param_1 + 0xd76e1) = '\a';
        cVar10 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        iVar12 = 0x10;
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        *(undefined1 *)(param_1 + 0xd76e5) = *(undefined1 *)(param_1 + 0xdb2e0);
        *(undefined1 *)(param_1 + 0xd76e6) = *(undefined1 *)(param_1 + 0xdb2e1);
        *(undefined1 *)(param_1 + 0xd76e7) = *(undefined1 *)(param_1 + 0xdb2e2);
        cVar3 = '\0';
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        pcVar9 = (char *)(param_1 + 0xd76e1);
        do {
          cVar10 = cVar10 + pcVar9[-1];
          cVar3 = cVar3 + *pcVar9;
          iVar12 = iVar12 + -1;
          pcVar9 = pcVar9 + 2;
        } while (iVar12 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar3 + cVar10;
        iVar12 = DAT_00665958;
        if (((DAT_00665958 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,puVar2,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
        pcVar11 = HidD_GetFeature_exref;
      }
      if (!bVar15 && (!bVar14 && !bVar13)) {
        return 0;
      }
      puVar2 = (undefined1 *)(param_1 + 0xd76e0);
      _memset(puVar2,0,0x400);
      iVar12 = DAT_00665958;
      *puVar2 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        (*pcVar11)(iVar12,puVar2,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') {
        return 0;
      }
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
  }
  return 0;
}


// ===== D0 FUN_0043b830 @ 0043b830

undefined4 __fastcall FUN_0043b830(int param_1)

{
  int *piVar1;
  undefined1 *puVar2;
  char cVar3;
  undefined4 *puVar4;
  long lVar5;
  int iVar6;
  long lVar7;
  long lVar8;
  char *pcVar9;
  char cVar10;
  code *pcVar11;
  int iVar12;
  bool bVar13;
  bool bVar14;
  bool bVar15;
  
  if (((DAT_00665958 != 0) || (*(int *)(param_1 + 0x240) != 0)) || (*(int *)(param_1 + 0x23c) != 0))
  {
    puVar4 = (undefined4 *)FUN_0043ee30(DAT_009c181c + -0x10);
    lVar5 = _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar4 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))(puVar4);
    }
    iVar6 = lVar5 * 0x3ec;
    puVar4 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c191c + iVar6) + -0x10);
    lVar5 = _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar4 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))(puVar4);
    }
    puVar4 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c1924 + iVar6) + -0x10);
    lVar7 = _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar4 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))(puVar4);
    }
    puVar4 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c192c + iVar6) + -0x10);
    lVar8 = _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar4 + 3;
    iVar12 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar12 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))(puVar4);
    }
    pcVar11 = HidD_GetFeature_exref;
    *(char *)(param_1 + 0xdbee1) = (char)lVar7;
    *(char *)(param_1 + 0xdbee2) = (char)lVar8;
    cVar3 = (char)lVar5;
    *(char *)(param_1 + 0xdbee0) = cVar3;
    bVar13 = cVar3 != *(char *)(param_1 + 0xdc2e0);
    *(char *)(param_1 + 0xdc2e0) = cVar3;
    cVar3 = *(char *)(param_1 + 0xdbee1);
    bVar14 = cVar3 != *(char *)(param_1 + 0xdc2e1);
    *(char *)(param_1 + 0xdc2e1) = cVar3;
    cVar3 = *(char *)(param_1 + 0xdbee2);
    bVar15 = cVar3 != *(char *)(param_1 + 0xdc2e2);
    *(char *)(param_1 + 0xdc2e2) = cVar3;
    *(undefined4 *)(param_1 + 0xe1704) = 0;
    do {
      if (bVar15 || (bVar14 || bVar13)) {
        puVar2 = (undefined1 *)(param_1 + 0xd76e0);
        _memset(puVar2,0,0x400);
        *puVar2 = 6;
        *(char *)(param_1 + 0xd76e1) = '\b';
        cVar10 = '\0';
        *(undefined1 *)(param_1 + 0xd76e2) = *(undefined1 *)(param_1 + 0xe1784);
        iVar12 = 0x10;
        *(char *)(param_1 + 0xe1784) = *(char *)(param_1 + 0xe1784) + '\x01';
        *(undefined1 *)(param_1 + 0xd76e5) = *(undefined1 *)(param_1 + 0xdbee0);
        *(undefined1 *)(param_1 + 0xd76e6) = *(undefined1 *)(param_1 + 0xdbee1);
        *(undefined1 *)(param_1 + 0xd76e7) = *(undefined1 *)(param_1 + 0xdbee2);
        cVar3 = '\0';
        *(undefined2 *)(param_1 + 0xd76e3) = 1;
        pcVar9 = (char *)(param_1 + 0xd76e1);
        do {
          cVar10 = cVar10 + pcVar9[-1];
          cVar3 = cVar3 + *pcVar9;
          iVar12 = iVar12 + -1;
          pcVar9 = pcVar9 + 2;
        } while (iVar12 != 0);
        *(char *)(param_1 + 0xd76e4) = cVar3 + cVar10;
        iVar12 = DAT_00665958;
        if (((DAT_00665958 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
           (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
          HidD_SetFeature(iVar12,puVar2,0x20);
        }
        *(undefined4 *)(param_1 + 0xe1774) = 1;
        Sleep(0x3c);
        pcVar11 = HidD_GetFeature_exref;
      }
      if (!bVar15 && (!bVar14 && !bVar13)) {
        return 0;
      }
      puVar2 = (undefined1 *)(param_1 + 0xd76e0);
      _memset(puVar2,0,0x400);
      iVar12 = DAT_00665958;
      *puVar2 = 6;
      if (((iVar12 != 0) || (iVar12 = *(int *)(param_1 + 0x23c), iVar12 != 0)) ||
         (iVar12 = *(int *)(param_1 + 0x240), iVar12 != 0)) {
        (*pcVar11)(iVar12,puVar2,0x20);
      }
      if (*(char *)(param_1 + 0xd76e1) != '\0') {
        return 0;
      }
      Sleep(0x3c);
      *(int *)(param_1 + 0xe1704) = *(int *)(param_1 + 0xe1704) + 1;
    } while (*(int *)(param_1 + 0xe1704) < 4);
  }
  return 0;
}


// ===== D0 FUN_00427820 @ 00427820

undefined4 __fastcall FUN_00427820(int param_1)

{
  undefined1 *_Dst;
  
  if (*(int *)(param_1 + 0x240) == 0) {
    return 0;
  }
  _Dst = (undefined1 *)(param_1 + 0xd76e0);
  _memset(_Dst,0,0x400);
  *_Dst = 0xbc;
  *(undefined1 *)(param_1 + 0xd76e1) = 3;
  if (*(int *)(param_1 + 0x240) != 0) {
    HidD_SetFeature(*(int *)(param_1 + 0x240),_Dst,8);
  }
  return 0;
}


// ===== D0 FUN_00459510 @ 00459510

void __thiscall FUN_00459510(int param_1,int param_2)

{
  int *piVar1;
  undefined1 *_Dst;
  int iVar2;
  undefined4 *puVar3;
  RECT *pRVar4;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  undefined4 *local_48 [9];
  int local_24 [4];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005de1a8;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_24 + 8);
  ExceptionList = &local_10;
  if (param_2 == 1) {
    KillTimer(*(HWND *)(param_1 + 0x20),1);
    if (*(int *)(param_1 + 0x640) == 0) {
      _Dst = (undefined1 *)(param_1 + 0x200);
      _memset(_Dst,0,0x400);
      iVar2 = DAT_00665958;
      *_Dst = 0xbf;
      *(undefined2 *)(param_1 + 0x201) = 0x1000;
      *(undefined1 *)(param_1 + 0x203) = 0;
      *(undefined2 *)(param_1 + 0x205) = 0xb002;
      *(undefined1 *)(param_1 + 0x207) = 0x70;
      if (iVar2 != 0) {
        HidD_SetFeature(iVar2,_Dst);
      }
      FUN_00489870();
      if (DAT_00665958 != 0) {
        HidD_GetFeature(DAT_00665958,_Dst);
      }
      FUN_00489870();
      FUN_00459850(param_1 + 0x208);
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this,(char *)(param_1 + 0x648),L"Device CS:%.8x");
      puVar3 = (undefined4 *)FUN_0043ee30();
      local_48[0] = puVar3 + 4;
      local_8 = 2;
      FUN_0043ed70();
      local_8 = 0xffffffff;
      LOCK();
      piVar1 = puVar3 + 3;
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 + -1 < 1) {
        (**(code **)(*(int *)*puVar3 + 4))();
      }
      pRVar4 = (RECT *)(**(code **)(**(int **)(param_1 + 500) + 0x14))();
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar4,1);
      if ((local_24[0] == *(int *)(param_1 + 0x628)) || (DAT_00665960._2_1_ != '\0')) {
        FUN_0043ed70();
        local_48[0] = local_48 + -5;
        FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        FUN_004087d0();
        pRVar4 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))();
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar4,1);
      }
      else if (DAT_00665960._3_1_ == '\0') {
        FUN_0045a5b0();
      }
      else {
        FUN_0043ed70();
        FUN_0043eea0(param_1 + 0x64c);
        FUN_004087d0();
        pRVar4 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))();
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar4,1);
      }
    }
    else {
      FUN_0043ecc0(&DAT_006253a0);
      puVar3 = (undefined4 *)FUN_0043ee30();
      local_48[0] = puVar3 + 4;
      local_8 = 0;
      FUN_0043ed70();
      local_8 = 0xffffffff;
      LOCK();
      piVar1 = puVar3 + 3;
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 + -1 < 1) {
        (**(code **)(*(int *)*puVar3 + 4))();
      }
      pRVar4 = (RECT *)(**(code **)(**(int **)(param_1 + 500) + 0x14))();
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar4,1);
      FUN_0043ed70(&DAT_009c30a8);
      puVar3 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
      local_48[0] = puVar3 + 4;
      local_8 = 1;
      FUN_0043ed70(local_48);
      local_8 = 0xffffffff;
      LOCK();
      piVar1 = puVar3 + 3;
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 + -1 < 1) {
        (**(code **)(*(int *)*puVar3 + 4))(puVar3);
      }
      pRVar4 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar4,1);
    }
  }
  FUN_0048ca84();
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_24 + 8));
  return;
}


// ===== D0 FUN_0045a5b0 @ 0045a5b0

void __fastcall FUN_0045a5b0(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  undefined4 *puVar4;
  uint uVar5;
  undefined4 *puVar6;
  RECT *pRVar7;
  int iVar8;
  HWND hWnd;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_00;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_01;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_02;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_03;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_04;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_05;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_06;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_07;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_08;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_09;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_10;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_00;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_11;
  undefined1 *puVar9;
  uint uVar10;
  int iVar11;
  float fVar12;
  double dVar13;
  uint local_68;
  uint local_64;
  undefined4 *local_60;
  undefined4 *local_5c;
  undefined4 *local_58;
  undefined1 local_54 [16];
  undefined1 local_44 [16];
  int local_34 [2];
  double local_2c;
  undefined1 local_24 [16];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005de310;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_24 + 0x20);
  ExceptionList = &local_10;
  piVar3 = (int *)FUN_004965dc(local_14);
  if (piVar3 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00(0x80004005);
  }
  puVar4 = (undefined4 *)(**(code **)(*piVar3 + 0xc))();
  local_8 = 0;
  *(undefined4 *)(param_1 + 0x63c) = 0;
  (**(code **)(**(int **)(param_1 + 0x1fc) + 0x24))(1);
  uVar5 = *(uint *)(param_1 + 0x624) >> 7;
  *(undefined4 *)(param_1 + 0x1e8) = 0;
  ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
            (this,(char *)(param_1 + 0x650),&DAT_0062ab34);
  puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x650) + -0x10);
  local_60 = puVar6 + 4;
  local_8._0_1_ = 1;
  FUN_0043ed70(&local_60);
  local_8 = (uint)local_8._1_3_ << 8;
  LOCK();
  piVar3 = puVar6 + 3;
  iVar8 = *piVar3;
  *piVar3 = *piVar3 + -1;
  UNLOCK();
  if (iVar8 + -1 < 1) {
    (**(code **)(*(int *)*puVar6 + 4))(puVar6);
  }
  pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1fc) + 0x14))(local_34);
  InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
  iVar8 = FUN_00459d00();
  if (iVar8 != 0) {
    puVar9 = (undefined1 *)(param_1 + 0x200);
    *(undefined4 *)(param_1 + 0x638) = 0x52000;
    _memset(puVar9,0,0x400);
    *puVar9 = 0xbf;
    *(undefined2 *)(param_1 + 0x201) = 0x8000;
    *(undefined1 *)(param_1 + 0x203) = 0;
    *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
    *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
    *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
    if (DAT_00665958 != 0) {
      HidD_SetFeature(DAT_00665958,puVar9,0x88);
    }
    FUN_00489870();
    if (DAT_00665958 != 0) {
      HidD_GetFeature(DAT_00665958,puVar9,0x88);
    }
    FUN_00459850(param_1 + 0x208,local_34);
    if (local_34[0] != -1) {
      FUN_0043ed70(&DAT_009c30c4);
      puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
      local_60 = puVar6 + 4;
      local_8._0_1_ = 2;
      FUN_0043ed70(&local_60);
      local_8 = (uint)local_8._1_3_ << 8;
      LOCK();
      piVar3 = puVar6 + 3;
      iVar8 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar8 + -1 < 1) {
        (**(code **)(*(int *)*puVar6 + 4))(puVar6);
      }
      pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_34);
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
      puVar9 = (undefined1 *)(param_1 + 0x200);
      _memset(puVar9,0,0x400);
      iVar8 = DAT_00665958;
      *puVar9 = 0xbf;
      *(undefined2 *)(param_1 + 0x201) = 0;
      *(undefined1 *)(param_1 + 0x203) = 1;
      if (iVar8 != 0) {
        HidD_SetFeature(iVar8,puVar9,0x88);
      }
      FUN_00489870();
    }
    FUN_0043ed70(&DAT_009c30c8);
    puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
    local_60 = puVar6 + 4;
    local_8._0_1_ = 3;
    FUN_0043ed70(&local_60);
    local_8 = (uint)local_8._1_3_ << 8;
    LOCK();
    piVar3 = puVar6 + 3;
    iVar8 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar8 + -1 < 1) {
      (**(code **)(*(int *)*puVar6 + 4))(puVar6);
    }
    pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_44);
    InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
    local_2c = DAT_0062fe60;
    *(undefined4 *)(param_1 + 0x638) = 0x52000;
    local_68 = 0;
    if (uVar5 != 0) {
      local_58 = (undefined4 *)0x0;
      do {
        puVar6 = local_58;
        _memset((void *)(param_1 + 0x200),0,0x400);
        *(undefined2 *)(param_1 + 0x201) = 0x80;
        *(undefined1 *)(param_1 + 0x200) = 0xbf;
        *(undefined1 *)(param_1 + 0x203) = 0;
        iVar8 = 1;
        *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
        iVar11 = 0x20;
        *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
        *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
        do {
          iVar8 = iVar8 + 4;
          *(undefined1 *)(param_1 + 0x203 + iVar8) =
               *(undefined1 *)((int)puVar6 + iVar8 + *(int *)(param_1 + 0x61c) + -5);
          *(undefined1 *)(param_1 + 0x204 + iVar8) =
               *(undefined1 *)((int)puVar6 + iVar8 + *(int *)(param_1 + 0x61c) + -4);
          *(undefined1 *)(param_1 + 0x205 + iVar8) =
               *(undefined1 *)((int)puVar6 + iVar8 + *(int *)(param_1 + 0x61c) + -3);
          *(undefined1 *)(param_1 + 0x206 + iVar8) =
               *(undefined1 *)((int)puVar6 + iVar8 + *(int *)(param_1 + 0x61c) + -2);
          iVar11 = iVar11 + -1;
        } while (iVar11 != 0);
        uVar10 = 0;
        while ((DAT_00665958 == 0 ||
               (cVar2 = HidD_SetFeature(DAT_00665958,param_1 + 0x200,0x88), cVar2 == '\0'))) {
          FUN_00489870();
          uVar10 = uVar10 + 1;
          if (3 < uVar10) goto LAB_0045ac18;
        }
        if (3 < uVar10) {
LAB_0045ac18:
          FUN_0043ed70(&DAT_009c30cc);
          puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
          local_58 = puVar6 + 4;
          local_8._0_1_ = 4;
          FUN_0043ed70(&local_58);
          local_8 = (uint)local_8._1_3_ << 8;
          LOCK();
          piVar3 = puVar6 + 3;
          iVar8 = *piVar3;
          *piVar3 = *piVar3 + -1;
          UNLOCK();
          if (iVar8 + -1 < 1) {
            (**(code **)(*(int *)*puVar6 + 4))(puVar6);
          }
          pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
          InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
          goto LAB_0045b95d;
        }
        *(int *)(param_1 + 0x1e8) = *(int *)(param_1 + 0x1e8) + 4;
        *(int *)(param_1 + 0x638) = *(int *)(param_1 + 0x638) + 0x80;
        *(undefined4 *)(*(int *)(param_1 + 0x1f0) + 0x5c) = *(undefined4 *)(param_1 + 0x1e8);
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f0) + 0x14))(local_54);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        dVar13 = (double)(float)(((double)*(int *)(param_1 + 0x1e8) * local_2c) /
                                (double)*(int *)(param_1 + 0x1ec));
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_00,(char *)(param_1 + 0x650),L"%.1f%%",SUB84(dVar13,0),
                   (int)((ulonglong)dVar13 >> 0x20));
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x650) + -0x10);
        local_60 = puVar6 + 4;
        local_8._0_1_ = 5;
        FUN_0043ed70(&local_60);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1fc) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        FUN_00489870();
        local_68 = local_68 + 1;
        local_58 = local_58 + 0x20;
      } while (local_68 < uVar5);
    }
    if ((*(byte *)(param_1 + 0x624) & 0x7f) == 0) {
LAB_0045ad7b:
      FUN_0043ed70(&DAT_009c30d4);
      puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
      local_58 = puVar6 + 4;
      local_8._0_1_ = 8;
      FUN_0043ed70(&local_58);
      local_8 = (uint)local_8._1_3_ << 8;
      LOCK();
      piVar3 = puVar6 + 3;
      iVar8 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar8 + -1 < 1) {
        (**(code **)(*(int *)*puVar6 + 4))(puVar6);
      }
      pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
      local_5c = (undefined4 *)(*(uint *)(param_1 + 0x624) >> 7);
      *(undefined4 *)(param_1 + 0x638) = 0x52000;
      if (local_5c != (undefined4 *)0x0) {
        local_68 = 0;
        local_60 = local_5c;
        do {
          puVar9 = (undefined1 *)(param_1 + 0x200);
          _memset(puVar9,0,0x400);
          *puVar9 = 0xbf;
          *(undefined2 *)(param_1 + 0x201) = 0x8000;
          *(undefined1 *)(param_1 + 0x203) = 0;
          *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
          *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
          *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
          if (DAT_00665958 != 0) {
            HidD_SetFeature(DAT_00665958,puVar9,0x88);
          }
          FUN_00489870();
          if (DAT_00665958 != 0) {
            HidD_GetFeature(DAT_00665958,puVar9,0x88);
          }
          puVar9 = (undefined1 *)(param_1 + 0x209);
          do {
            puVar1 = puVar9 + 4;
            puVar1[*(int *)(param_1 + 0x620) + local_68 + (-0x209 - param_1) + -4] = puVar9[-1];
            puVar1[((*(int *)(param_1 + 0x620) + local_68) - param_1) + -0x20c] = *puVar9;
            puVar1[((*(int *)(param_1 + 0x620) + local_68) - param_1) + -0x20b] = puVar9[1];
            puVar1[((*(int *)(param_1 + 0x620) + local_68) - param_1) + -0x20a] = puVar9[2];
            puVar9 = puVar1;
          } while (puVar1 + (-0x209 - param_1) < (undefined1 *)0x80);
          *(int *)(param_1 + 0x1e8) = *(int *)(param_1 + 0x1e8) + 1;
          *(int *)(param_1 + 0x638) = *(int *)(param_1 + 0x638) + 0x80;
          *(undefined4 *)(*(int *)(param_1 + 0x1f0) + 0x5c) = *(undefined4 *)(param_1 + 0x1e8);
          pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f0) + 0x14))(local_54);
          InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
          fVar12 = (float)(((double)*(int *)(param_1 + 0x1e8) * local_2c) /
                          (double)*(int *)(param_1 + 0x1ec));
          if (DAT_0062ff60 < fVar12) {
            fVar12 = DAT_0062ff60;
          }
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_02,(char *)(param_1 + 0x650),L"%.1f%%",SUB84((double)fVar12,0),
                     (int)((ulonglong)(double)fVar12 >> 0x20));
          puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x650) + -0x10);
          local_58 = puVar6 + 4;
          local_8._0_1_ = 9;
          FUN_0043ed70(&local_58);
          local_8 = (uint)local_8._1_3_ << 8;
          LOCK();
          piVar3 = puVar6 + 3;
          iVar8 = *piVar3;
          *piVar3 = *piVar3 + -1;
          UNLOCK();
          if (iVar8 + -1 < 1) {
            (**(code **)(*(int *)*puVar6 + 4))(puVar6);
          }
          pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1fc) + 0x14))(local_44);
          InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
          FUN_00489870();
          local_68 = local_68 + 0x80;
          local_60 = (undefined4 *)((int)local_60 - 1);
        } while (local_60 != (undefined4 *)0x0);
        local_60 = (undefined4 *)0x0;
      }
      if ((*(byte *)(param_1 + 0x624) & 0x7f) != 0) {
        puVar9 = (undefined1 *)(param_1 + 0x200);
        _memset(puVar9,0,0x400);
        *puVar9 = 0xbf;
        *(undefined1 *)(param_1 + 0x201) = 0;
        *(undefined1 *)(param_1 + 0x203) = 0;
        *(byte *)(param_1 + 0x202) = *(byte *)(param_1 + 0x624) & 0x7f;
        *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
        *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
        *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
        if (DAT_00665958 != 0) {
          HidD_SetFeature(DAT_00665958,puVar9,0x88);
        }
        FUN_00489870();
        if (DAT_00665958 != 0) {
          HidD_GetFeature(DAT_00665958,puVar9,0x88);
        }
        uVar5 = 0;
        if ((*(uint *)(param_1 + 0x624) & 0x7f) != 0) {
          do {
            *(undefined1 *)(*(int *)(param_1 + 0x620) + (int)local_5c * 0x80 + uVar5) =
                 *(undefined1 *)(uVar5 + 0x208 + param_1);
            uVar5 = uVar5 + 1;
          } while (uVar5 < (*(uint *)(param_1 + 0x624) & 0x7f));
        }
        iVar8 = *(int *)(param_1 + 0x1e8) + 1;
        *(int *)(param_1 + 0x1e8) = iVar8;
        *(int *)(*(int *)(param_1 + 0x1f0) + 0x5c) = iVar8;
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f0) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        fVar12 = (float)(((double)*(int *)(param_1 + 0x1e8) * local_2c) /
                        (double)*(int *)(param_1 + 0x1ec));
        if (DAT_0062ff60 < fVar12) {
          fVar12 = DAT_0062ff60;
        }
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_03,(char *)(param_1 + 0x650),L"%.1f%%",SUB84((double)fVar12,0),
                   (int)((ulonglong)(double)fVar12 >> 0x20));
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x650) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 10;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1fc) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        FUN_00489870();
      }
      iVar8 = FUN_00459bf0(*(undefined4 *)(param_1 + 0x620),*(undefined4 *)(param_1 + 0x624));
      if (iVar8 == *(int *)(param_1 + 0x628)) {
        puVar9 = (undefined1 *)(param_1 + 0x200);
        *(undefined4 *)(param_1 + 0x63c) = 1;
        _memset(puVar9,0xff,0x400);
        iVar8 = DAT_00665958;
        *puVar9 = 0xbf;
        *(undefined4 *)(param_1 + 0x201) = 0x24040000;
        *(undefined2 *)(param_1 + 0x205) = 0xe007;
        *(undefined1 *)(param_1 + 0x207) = 8;
        if (iVar8 != 0) {
          HidD_SetFeature(iVar8,puVar9,0x88);
        }
        FUN_00489870();
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_04,(char *)(param_1 + 0x64c),L"%s  ....3",DAT_009c30d8);
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 0xb;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        puVar9 = (undefined1 *)(param_1 + 0x200);
        _memset(puVar9,0,0x400);
        iVar8 = DAT_00665958;
        *puVar9 = 0xbf;
        *(undefined2 *)(param_1 + 0x201) = 0;
        *(undefined1 *)(param_1 + 0x203) = 2;
        if (iVar8 != 0) {
          HidD_SetFeature(iVar8,puVar9,0x88);
        }
        DAT_0066595c = 1;
        FUN_00489870();
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_05,(char *)(param_1 + 0x64c),L"%s  ....2",DAT_009c30d8);
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 0xc;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        FUN_00489870();
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_06,(char *)(param_1 + 0x64c),L"%s  ....1",DAT_009c30d8);
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 0xd;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        FUN_00489870();
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_07,(char *)(param_1 + 0x64c),L"%s  ....3",DAT_009c30dc);
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 0xe;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        FUN_00489870();
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_08,(char *)(param_1 + 0x64c),L"%s  ....2",DAT_009c30dc);
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 0xf;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        FUN_00489870();
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_09,(char *)(param_1 + 0x64c),L"%s  ....1",DAT_009c30dc);
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 0x10;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        FUN_00489870();
        iVar8 = 0x14;
        this_10 = extraout_ECX;
        do {
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_10,(char *)(param_1 + 0x64c),L"%s  ....%d",DAT_009c30e0,iVar8);
          puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
          local_58 = puVar6 + 4;
          local_8._0_1_ = 0x11;
          FUN_0043ed70(&local_58);
          local_8 = (uint)local_8._1_3_ << 8;
          LOCK();
          piVar3 = puVar6 + 3;
          iVar11 = *piVar3;
          *piVar3 = *piVar3 + -1;
          UNLOCK();
          if (iVar11 + -1 < 1) {
            (**(code **)(*(int *)*puVar6 + 4))(puVar6);
          }
          pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
          InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
          FUN_00489870();
          iVar8 = iVar8 + -1;
          this_10 = extraout_ECX_00;
        } while (5 < iVar8);
        puVar9 = (undefined1 *)(param_1 + 0x200);
        _memset(puVar9,0,0x400);
        iVar8 = DAT_00665958;
        *puVar9 = 0xbf;
        *(undefined2 *)(param_1 + 0x201) = 0x1000;
        *(undefined1 *)(param_1 + 0x203) = 0;
        *(undefined2 *)(param_1 + 0x205) = 0xb002;
        *(undefined1 *)(param_1 + 0x207) = 0x70;
        if (iVar8 != 0) {
          HidD_SetFeature(iVar8,puVar9,0x88);
        }
        FUN_00489870();
        if (DAT_00665958 != 0) {
          HidD_GetFeature(DAT_00665958,puVar9,0x88);
        }
        FUN_00489870();
        FUN_00459850(param_1 + 0x208,local_34);
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_11,(char *)(param_1 + 0x648),L"Device CS:%.8x",local_34[0]);
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x648) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 0x12;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 500) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        if (local_34[0] == *(int *)(param_1 + 0x628)) {
          FUN_0043ed70(&DAT_009c30ac);
          puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
          local_58 = puVar6 + 4;
          local_8._0_1_ = 0x13;
          FUN_0043ed70(&local_58);
          local_8 = (uint)local_8._1_3_ << 8;
          LOCK();
          piVar3 = puVar6 + 3;
          iVar8 = *piVar3;
          *piVar3 = *piVar3 + -1;
          UNLOCK();
          if (iVar8 + -1 < 1) {
            (**(code **)(*(int *)*puVar6 + 4))(puVar6);
          }
          pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
          InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
          hWnd = GetParent(*(HWND *)(param_1 + 0x20));
          if (hWnd != (HWND)0x0) {
            SendMessageW(hWnd,0x497,0,0);
          }
        }
        else {
          FUN_0043ed70(&DAT_009c30e8);
          puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
          local_58 = puVar6 + 4;
          local_8._0_1_ = 0x14;
          FUN_0043ed70(&local_58);
          local_8 = (uint)local_8._1_3_ << 8;
          LOCK();
          piVar3 = puVar6 + 3;
          iVar8 = *piVar3;
          *piVar3 = *piVar3 + -1;
          UNLOCK();
          if (iVar8 + -1 < 1) {
            (**(code **)(*(int *)*puVar6 + 4))(puVar6);
          }
          pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
          InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        }
      }
      else {
        FUN_0043ed70(&DAT_009c30e4);
        puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        local_58 = puVar6 + 4;
        local_8._0_1_ = 0x15;
        FUN_0043ed70(&local_58);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar3 = puVar6 + 3;
        iVar8 = *piVar3;
        *piVar3 = *piVar3 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))(puVar6);
        }
        pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
        puVar9 = (undefined1 *)(param_1 + 0x200);
        _memset(puVar9,0,0x400);
        iVar8 = DAT_00665958;
        *puVar9 = 0xbf;
        *(undefined2 *)(param_1 + 0x201) = 0;
        *(undefined1 *)(param_1 + 0x203) = 1;
        if (iVar8 != 0) {
          HidD_SetFeature(iVar8,puVar9,0x88);
        }
        FUN_00489870();
      }
    }
    else {
      puVar9 = (undefined1 *)(param_1 + 0x200);
      _memset(puVar9,0,0x400);
      *puVar9 = 0xbf;
      uVar10 = 0;
      *(undefined2 *)(param_1 + 0x202) = 0;
      *(byte *)(param_1 + 0x201) = *(byte *)(param_1 + 0x624) & 0x7f;
      *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
      *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
      *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
      if ((*(uint *)(param_1 + 0x624) & 0x7f) != 0) {
        do {
          *(undefined1 *)(param_1 + 0x208 + uVar10) =
               *(undefined1 *)(*(int *)(param_1 + 0x61c) + uVar5 * 0x80 + uVar10);
          uVar10 = uVar10 + 1;
        } while (uVar10 < (*(uint *)(param_1 + 0x624) & 0x7f));
      }
      local_64 = 0;
      do {
        if ((DAT_00665958 != 0) &&
           (cVar2 = HidD_SetFeature(DAT_00665958,puVar9,0x88), cVar2 != '\0')) {
          if (local_64 < 4) {
            iVar8 = *(int *)(param_1 + 0x1e8) + 4;
            *(int *)(param_1 + 0x1e8) = iVar8;
            *(int *)(*(int *)(param_1 + 0x1f0) + 0x5c) = iVar8;
            pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f0) + 0x14))(local_24);
            InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
            dVar13 = (double)(float)(((double)*(int *)(param_1 + 0x1e8) * local_2c) /
                                    (double)*(int *)(param_1 + 0x1ec));
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_01,(char *)(param_1 + 0x650),L"%.1f%%",SUB84(dVar13,0),
                       (int)((ulonglong)dVar13 >> 0x20));
            puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x650) + -0x10);
            local_58 = puVar6 + 4;
            local_8._0_1_ = 7;
            FUN_0043ed70(&local_58);
            local_8 = (uint)local_8._1_3_ << 8;
            LOCK();
            piVar3 = puVar6 + 3;
            iVar8 = *piVar3;
            *piVar3 = *piVar3 + -1;
            UNLOCK();
            if (iVar8 + -1 < 1) {
              (**(code **)(*(int *)*puVar6 + 4))(puVar6);
            }
            pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1fc) + 0x14))(local_24);
            InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
            FUN_00489870();
            goto LAB_0045ad7b;
          }
          break;
        }
        FUN_00489870();
        local_64 = local_64 + 1;
      } while (local_64 < 4);
      FUN_0043ed70(&DAT_009c30d0);
      puVar6 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
      local_58 = puVar6 + 4;
      local_8._0_1_ = 6;
      FUN_0043ed70(&local_58);
      local_8 = (uint)local_8._1_3_ << 8;
      LOCK();
      piVar3 = puVar6 + 3;
      iVar8 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar8 + -1 < 1) {
        (**(code **)(*(int *)*puVar6 + 4))(puVar6);
      }
      pRVar7 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
    }
  }
LAB_0045b95d:
  local_8 = 0xffffffff;
  LOCK();
  piVar3 = puVar4 + 3;
  iVar8 = *piVar3;
  *piVar3 = *piVar3 + -1;
  UNLOCK();
  if (iVar8 + -1 < 1) {
    (**(code **)(*(int *)*puVar4 + 4))(puVar4);
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_24 + 0x20));
  return;
}


// ===== D0 FUN_00459d00 @ 00459d00

void __fastcall FUN_00459d00(int param_1)

{
  char cVar1;
  int *piVar2;
  undefined4 *puVar3;
  uint uVar4;
  undefined4 *puVar5;
  RECT *pRVar6;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_00;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_01;
  int iVar7;
  int iVar8;
  code *pcVar9;
  undefined1 *puVar10;
  undefined4 *local_40;
  undefined4 *local_3c;
  undefined4 *local_38;
  undefined1 local_34 [16];
  undefined1 local_24 [16];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005de230;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_24 + 0x20);
  ExceptionList = &local_10;
  local_38 = (undefined4 *)0x0;
  piVar2 = (int *)FUN_004965dc(local_14);
  if (piVar2 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00(0x80004005);
  }
  puVar3 = (undefined4 *)(**(code **)(*piVar2 + 0xc))();
  local_8 = 0;
  iVar7 = 0;
  do {
    iVar8 = DAT_00665958;
    *(undefined4 *)(param_1 + 0x638) = 0x10000;
    local_40 = (undefined4 *)0x10000;
    do {
      _memset((void *)(param_1 + 0x200),0,0x400);
      *(undefined2 *)(param_1 + 0x201) = 0x8000;
      *(undefined1 *)(param_1 + 0x200) = 0xbf;
      *(undefined1 *)(param_1 + 0x203) = 0;
      *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
      *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
      *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
      if (iVar8 != 0) {
        HidD_SetFeature(iVar8,(undefined1 *)(param_1 + 0x200),0x88);
      }
      FUN_00489870();
      if (DAT_00665958 != 0) {
        HidD_GetFeature(DAT_00665958,param_1 + 0x200,0x88);
      }
      uVar4 = 0;
      do {
        if (*(char *)((int)local_40 + uVar4 + *(int *)(param_1 + 0x600)) !=
            *(char *)(param_1 + 0x208 + uVar4)) {
          if (uVar4 < 0x80) {
            iVar7 = iVar7 + 1;
            goto LAB_00459e6b;
          }
          break;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < 0x80);
      *(int *)(param_1 + 0x638) = *(int *)(param_1 + 0x638) + 0x80;
      FUN_00489870();
      local_40 = local_40 + 0x20;
      iVar8 = DAT_00665958;
    } while (local_40 < (undefined4 *)0x11000);
LAB_00459e6b:
    iVar8 = DAT_00665958;
  } while ((iVar7 != 0) && (local_38 = (undefined4 *)((int)local_38 + 1), (int)local_38 < 3));
  if (iVar7 == 3) {
    local_40 = (undefined4 *)0x1;
    _memset((void *)(param_1 + 0x200),0,0x400);
    *(undefined1 *)(param_1 + 0x200) = 0xbf;
    *(undefined4 *)(param_1 + 0x201) = 0x12050000;
    *(undefined2 *)(param_1 + 0x205) = 0x5634;
    *(undefined1 *)(param_1 + 0x207) = 0x78;
    pcVar9 = HidD_SetFeature_exref;
    if (iVar8 != 0) {
      HidD_SetFeature(iVar8,param_1 + 0x200,0x88);
    }
    FUN_00489870();
    *(undefined4 *)(param_1 + 0x638) = 0;
    puVar10 = (undefined1 *)(param_1 + 0x200);
    local_3c = (undefined4 *)0x2b;
    do {
      _memset(puVar10,0,0x400);
      *puVar10 = 0xbf;
      *(undefined2 *)(param_1 + 0x201) = 0;
      *(undefined1 *)(param_1 + 0x203) = 3;
      *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
      *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
      *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
      if (DAT_00665958 != 0) {
        (*pcVar9)(DAT_00665958,puVar10,0x88);
      }
      FUN_00489870();
      puVar5 = local_40;
      *(int *)(param_1 + 0x638) = *(int *)(param_1 + 0x638) + 0x1000;
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this,(char *)(param_1 + 0x64c),L"%s(%d/%d)",DAT_009c30b4,local_40,0x58b);
      local_40 = (undefined4 *)((int)puVar5 + 1);
      puVar5 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
      local_38 = puVar5 + 4;
      local_8._0_1_ = 1;
      FUN_0043ed70(&local_38);
      local_8 = (uint)local_8._1_3_ << 8;
      LOCK();
      piVar2 = puVar5 + 3;
      iVar7 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar7 + -1 < 1) {
        (**(code **)(*(int *)*puVar5 + 4))(puVar5);
      }
      pRVar6 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_34);
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar6,1);
      local_3c = (undefined4 *)((int)local_3c + -1);
      pcVar9 = HidD_SetFeature_exref;
    } while (local_3c != (undefined4 *)0x0);
    *(undefined4 *)(param_1 + 0x638) = 0x10000;
    puVar10 = (undefined1 *)(param_1 + 0x200);
    local_3c = (undefined4 *)0x10000;
    do {
      _memset(puVar10,0,0x400);
      *puVar10 = 0xbf;
      *(undefined2 *)(param_1 + 0x201) = 0x8000;
      *(undefined1 *)(param_1 + 0x203) = 0;
      *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
      *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
      *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
      if (DAT_00665958 != 0) {
        HidD_SetFeature(DAT_00665958,puVar10,0x88);
      }
      FUN_00489870();
      if (DAT_00665958 != 0) {
        HidD_GetFeature(DAT_00665958,puVar10,0x88);
      }
      uVar4 = 0;
      do {
        if (*(char *)((int)local_3c + uVar4 + *(int *)(param_1 + 0x600)) !=
            *(char *)(param_1 + 0x208 + uVar4)) {
          if (uVar4 < 0x80) goto LAB_0045a104;
          break;
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < 0x80);
      *(int *)(param_1 + 0x638) = *(int *)(param_1 + 0x638) + 0x80;
      FUN_00489870();
      local_3c = local_3c + 0x20;
    } while (local_3c < (undefined4 *)0x11000);
LAB_0045a104:
    *(undefined4 *)(param_1 + 0x638) = 0;
    local_38 = (undefined4 *)0x0;
    do {
      _memset((undefined1 *)(param_1 + 0x200),0,0x400);
      *(undefined1 *)(param_1 + 0x200) = 0xbf;
      *(undefined2 *)(param_1 + 0x201) = 0x80;
      *(undefined1 *)(param_1 + 0x203) = 0;
      *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
      iVar8 = 0x20;
      *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
      *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
      iVar7 = 1;
      do {
        *(undefined1 *)(iVar7 + 0x207 + param_1) =
             *(undefined1 *)((int)local_38 + *(int *)(param_1 + 0x600) + iVar7 + -1);
        *(undefined1 *)(iVar7 + 0x208 + param_1) =
             *(undefined1 *)((int)local_38 + *(int *)(param_1 + 0x600) + iVar7);
        *(undefined1 *)(param_1 + 0x209 + iVar7) =
             *(undefined1 *)((int)local_38 + *(int *)(param_1 + 0x600) + iVar7 + 1);
        *(undefined1 *)(param_1 + 0x206 + iVar7 + 4) =
             *(undefined1 *)((int)local_38 + *(int *)(param_1 + 0x600) + iVar7 + 2);
        iVar8 = iVar8 + -1;
        iVar7 = iVar7 + 4;
      } while (iVar8 != 0);
      local_3c = (undefined4 *)0x0;
      while ((DAT_00665958 == 0 ||
             (cVar1 = HidD_SetFeature(DAT_00665958,param_1 + 0x200,0x88), puVar5 = local_40,
             cVar1 == '\0'))) {
        FUN_00489870();
        local_3c = (undefined4 *)((int)local_3c + 1);
        if ((undefined4 *)0x3 < local_3c) goto LAB_0045a20e;
      }
      if ((undefined4 *)0x3 < local_3c) {
LAB_0045a20e:
        FUN_0043ed70(&DAT_009c30b8);
        puVar5 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
        local_8._0_1_ = 2;
LAB_0045a240:
        local_38 = puVar5 + 4;
        FUN_0043ed70(&local_38);
        local_8 = (uint)local_8._1_3_ << 8;
        LOCK();
        piVar2 = puVar5 + 3;
        iVar7 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar7 + -1 < 1) {
          (**(code **)(*(int *)*puVar5 + 4))(puVar5);
        }
        pRVar6 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar6,1);
        goto LAB_0045a51f;
      }
      *(int *)(param_1 + 0x638) = *(int *)(param_1 + 0x638) + 0x80;
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this_00,(char *)(param_1 + 0x64c),L"%s(%d/%d)",DAT_009c30b4,local_40,0x58b);
      local_40 = (undefined4 *)((int)puVar5 + 1);
      puVar5 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
      local_3c = puVar5 + 4;
      local_8._0_1_ = 3;
      FUN_0043ed70(&local_3c);
      local_8 = (uint)local_8._1_3_ << 8;
      LOCK();
      piVar2 = puVar5 + 3;
      iVar7 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar7 + -1 < 1) {
        (**(code **)(*(int *)*puVar5 + 4))(puVar5);
      }
      pRVar6 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar6,1);
      FUN_00489870();
      puVar10 = (undefined1 *)(param_1 + 0x200);
      local_38 = local_38 + 0x20;
    } while (local_38 < (undefined4 *)0x2b000);
    _memset(puVar10,0,0x400);
    iVar7 = DAT_00665958;
    *puVar10 = 0xbf;
    *(undefined4 *)(param_1 + 0x201) = 0x50000;
    *(undefined2 *)(param_1 + 0x205) = 0;
    *(undefined1 *)(param_1 + 0x207) = 0;
    if (iVar7 != 0) {
      HidD_SetFeature(iVar7,puVar10,0x88);
    }
    FUN_00489870();
    local_3c = (undefined4 *)0x1;
    *(undefined4 *)(param_1 + 0x638) = 0;
    local_38 = (undefined4 *)0x0;
    do {
      puVar10 = (undefined1 *)(param_1 + 0x200);
      _memset(puVar10,0,0x400);
      *puVar10 = 0xbf;
      *(undefined2 *)(param_1 + 0x201) = 0x8000;
      *(undefined1 *)(param_1 + 0x203) = 0;
      *(undefined1 *)(param_1 + 0x205) = *(undefined1 *)(param_1 + 0x63a);
      *(char *)(param_1 + 0x206) = (char)((uint)*(undefined4 *)(param_1 + 0x638) >> 8);
      *(undefined1 *)(param_1 + 0x207) = *(undefined1 *)(param_1 + 0x638);
      if (DAT_00665958 != 0) {
        HidD_SetFeature(DAT_00665958,puVar10,0x88);
      }
      FUN_00489870();
      if (DAT_00665958 != 0) {
        HidD_GetFeature(DAT_00665958,puVar10,0x88);
      }
      puVar5 = local_3c;
      this_01 = (CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)0x0;
      do {
        if (this_01[(int)local_38 + *(int *)(param_1 + 0x600)] != this_01[param_1 + 0x208]) {
          if (this_01 < (CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)0x80) {
            FUN_0043ed70(&DAT_009c30c0);
            puVar5 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
            local_8._0_1_ = 5;
            goto LAB_0045a240;
          }
          break;
        }
        this_01 = this_01 + 1;
      } while (this_01 < (CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)0x80);
      *(int *)(param_1 + 0x638) = *(int *)(param_1 + 0x638) + 0x80;
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this_01,(char *)(param_1 + 0x64c),L"%s(%d/%d)",DAT_009c30bc,local_3c,0x560);
      local_3c = (undefined4 *)((int)puVar5 + 1);
      puVar5 = (undefined4 *)FUN_0043ee30(*(int *)(param_1 + 0x64c) + -0x10);
      local_40 = puVar5 + 4;
      local_8._0_1_ = 4;
      FUN_0043ed70(&local_40);
      local_8 = (uint)local_8._1_3_ << 8;
      LOCK();
      piVar2 = puVar5 + 3;
      iVar7 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar7 + -1 < 1) {
        (**(code **)(*(int *)*puVar5 + 4))(puVar5);
      }
      pRVar6 = (RECT *)(**(code **)(**(int **)(param_1 + 0x1f8) + 0x14))(local_24);
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar6,1);
      FUN_00489870();
      local_38 = local_38 + 0x20;
    } while (local_38 < (undefined4 *)0x2b000);
  }
LAB_0045a51f:
  local_8 = 0xffffffff;
  LOCK();
  piVar2 = puVar3 + 3;
  iVar7 = *piVar2;
  *piVar2 = *piVar2 + -1;
  UNLOCK();
  if (iVar7 + -1 < 1) {
    (**(code **)(*(int *)*puVar3 + 4))(puVar3);
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_24 + 0x20));
  return;
}


// ===== D0 FUN_0043cc20 @ 0043cc20

void __fastcall FUN_0043cc20(int param_1)

{
  undefined1 *puVar1;
  char cVar2;
  
  if (DAT_00665958 == 0) {
    if (*(int *)(param_1 + 0x23c) == 0) {
      if (*(int *)(param_1 + 0x240) != 0) {
        puVar1 = (undefined1 *)(param_1 + 0xd76e0);
        _memset(puVar1,0xff,0x400);
        *puVar1 = 5;
        cVar2 = HidD_GetFeature(*(undefined4 *)(param_1 + 0x240),puVar1,0x20);
        if (cVar2 != '\0') {
          FUN_0043cd00(puVar1,2);
        }
      }
    }
    else {
      puVar1 = (undefined1 *)(param_1 + 0xd76e0);
      _memset(puVar1,0xff,0x400);
      *puVar1 = 5;
      cVar2 = HidD_GetFeature(*(undefined4 *)(param_1 + 0x23c),puVar1,0x20);
      if (cVar2 != '\0') {
        FUN_0043cd00(puVar1,1);
        return;
      }
    }
  }
  else {
    puVar1 = (undefined1 *)(param_1 + 0xd76e0);
    _memset(puVar1,0xff,0x400);
    *puVar1 = 5;
    cVar2 = HidD_GetFeature(DAT_00665958,puVar1,0x20);
    if (cVar2 != '\0') {
      FUN_0043cd00(puVar1,0);
      return;
    }
  }
  return;
}


// ===== D0 __write_nolock @ 005cd9b2

/* Library Function - Single Match
    __write_nolock
   
   Library: Visual Studio 2015 Release */

int __cdecl __write_nolock(int _FileHandle,void *_Buf,uint _MaxCharCount)

{
  DWORD DVar1;
  char cVar2;
  bool bVar3;
  ulong *puVar4;
  int *piVar5;
  DWORD *pDVar6;
  BOOL BVar7;
  int iVar8;
  int unaff_EBX;
  int iVar9;
  DWORD local_18 [3];
  uint local_c;
  DWORD local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_18 + 5);
  local_c = _MaxCharCount;
  if (_MaxCharCount == 0) goto LAB_005cdbae;
  if (_Buf == (void *)0x0) {
    puVar4 = ___doserrno();
    *puVar4 = 0;
    piVar5 = __errno();
    *piVar5 = 0x16;
    FUN_005bb872();
    goto LAB_005cdbae;
  }
  iVar9 = _FileHandle >> 6;
  iVar8 = (_FileHandle & 0x3fU) * 0x30;
  cVar2 = *(char *)((&DAT_00665408)[iVar9] + 0x29 + iVar8);
  if (((cVar2 == '\x02') || (cVar2 == '\x01')) && ((~_MaxCharCount & 1) == 0)) {
    puVar4 = ___doserrno();
    *puVar4 = 0;
    piVar5 = __errno();
    *piVar5 = 0x16;
    FUN_005bb872();
    goto LAB_005cdbae;
  }
  if ((*(byte *)((&DAT_00665408)[iVar9] + 0x28 + iVar8) & 0x20) != 0) {
    __lseeki64_nolock(_FileHandle,0x200000000,unaff_EBX);
  }
  bVar3 = write_requires_double_translation_nolock(_FileHandle);
  if (bVar3) {
    if (cVar2 == '\0') {
      pDVar6 = (DWORD *)write_double_translated_ansi_nolock
                                  ((int)local_18,(char *)_FileHandle,(uint)_Buf);
      goto LAB_005cdb3a;
    }
    if ((byte)(cVar2 - 1U) < 2) {
      pDVar6 = (DWORD *)write_double_translated_unicode_nolock((char *)local_18,(uint)_Buf);
      goto LAB_005cdb3a;
    }
  }
  else {
    if ((*(byte *)((&DAT_00665408)[iVar9] + 0x28 + iVar8) & 0x80) == 0) {
      local_18[0] = 0;
      local_18[1] = 0;
      local_18[2] = 0;
      BVar7 = WriteFile(*(HANDLE *)((&DAT_00665408)[iVar9] + 0x18 + iVar8),_Buf,local_c,local_18 + 1
                        ,(LPOVERLAPPED)0x0);
      if (BVar7 == 0) {
        local_18[0] = GetLastError();
      }
      pDVar6 = local_18;
    }
    else if (cVar2 == '\0') {
      pDVar6 = (DWORD *)write_text_ansi_nolock((int)local_18,(char *)_FileHandle,(uint)_Buf);
    }
    else if (cVar2 == '\x01') {
      pDVar6 = (DWORD *)write_text_utf8_nolock((int)local_18,(char *)_FileHandle,(uint)_Buf);
    }
    else {
      if (cVar2 != '\x02') goto LAB_005cdb75;
      pDVar6 = (DWORD *)write_text_utf16le_nolock((int)local_18,(char *)_FileHandle,(uint)_Buf);
    }
LAB_005cdb3a:
    DVar1 = *pDVar6;
    if (pDVar6[1] != 0) goto LAB_005cdbae;
    if (DVar1 != 0) {
      if (DVar1 == 5) {
        piVar5 = __errno();
        *piVar5 = 9;
        puVar4 = ___doserrno();
        *puVar4 = 5;
      }
      else {
        ___acrt_errno_map_os_error(DVar1);
      }
      goto LAB_005cdbae;
    }
  }
LAB_005cdb75:
  if (((*(byte *)((&DAT_00665408)[iVar9] + 0x28 + iVar8) & 0x40) == 0) || (*(char *)_Buf != '\x1a'))
  {
    piVar5 = __errno();
    *piVar5 = 0x1c;
    puVar4 = ___doserrno();
    *puVar4 = 0;
  }
LAB_005cdbae:
  iVar8 = __security_check_cookie(local_8 ^ (uint)(local_18 + 5));
  return iVar8;
}


// ===== D0 write_double_translated_ansi_nolock @ 005cd337

/* Library Function - Single Match
    struct `anonymous namespace'::write_result __cdecl write_double_translated_ansi_nolock(int,char
   const * const,unsigned int)
   
   Library: Visual Studio 2015 Release */

void __cdecl write_double_translated_ansi_nolock(int param_1,char *param_2,uint param_3)

{
  byte bVar1;
  HANDLE hFile;
  UINT CodePage;
  ushort *puVar2;
  int iVar3;
  DWORD DVar4;
  BOOL BVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  byte *pbVar9;
  int in_stack_00000010;
  byte *_SrcCh;
  size_t _SrcSizeInBytes;
  uint local_24;
  undefined2 local_20;
  wchar_t local_1c [2];
  CHAR local_18 [8];
  byte local_10;
  undefined1 local_f;
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_18 + 0x14);
  iVar6 = (int)param_2 >> 6;
  iVar8 = ((uint)param_2 & 0x3f) * 0x30;
  hFile = *(HANDLE *)((&DAT_00665408)[iVar6] + 0x18 + iVar8);
  CodePage = GetConsoleCP();
  *(undefined4 *)param_1 = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  pbVar9 = (byte *)param_3;
joined_r0x005cd394:
  if ((byte *)(in_stack_00000010 + param_3) <= pbVar9) {
LAB_005cd4d7:
    __security_check_cookie(local_8 ^ (uint)(local_18 + 0x14));
    return;
  }
  local_1c[0] = L'\0';
  local_20 = CONCAT11(*pbVar9,(undefined1)local_20);
  iVar3 = (&DAT_00665408)[iVar6];
  bVar1 = *(byte *)(iVar3 + 0x2d + iVar8);
  if ((bVar1 & 4) == 0) {
    puVar2 = ___pctype_func();
    if ((puVar2[*pbVar9] & 0x8000) == 0) {
      _SrcSizeInBytes = 1;
      _SrcCh = pbVar9;
      goto LAB_005cd40b;
    }
    if ((byte *)(in_stack_00000010 + param_3) <= pbVar9) {
      *(byte *)((&DAT_00665408)[iVar6] + 0x2e + iVar8) = *pbVar9;
      pbVar9 = (byte *)((&DAT_00665408)[iVar6] + 0x2d + iVar8);
      *pbVar9 = *pbVar9 | 4;
      *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
      goto LAB_005cd4d7;
    }
    iVar3 = _mbtowc(local_1c,(char *)pbVar9,2);
    if (iVar3 == -1) goto LAB_005cd4d7;
    pbVar9 = pbVar9 + 1;
  }
  else {
    local_10 = *(byte *)(iVar3 + 0x2e + iVar8);
    uVar7 = CONCAT11(*pbVar9,bVar1) & 0xfffffffb;
    _SrcSizeInBytes = 2;
    local_f = (undefined1)(uVar7 >> 8);
    *(char *)(iVar3 + 0x2d + iVar8) = (char)uVar7;
    _SrcCh = &local_10;
LAB_005cd40b:
    iVar3 = _mbtowc(local_1c,(char *)_SrcCh,_SrcSizeInBytes);
    if (iVar3 == -1) goto LAB_005cd4d7;
  }
  pbVar9 = pbVar9 + 1;
  DVar4 = WideCharToMultiByte(CodePage,0,local_1c,1,local_18,5,(LPCSTR)0x0,(LPBOOL)0x0);
  if (DVar4 != 0) {
    BVar5 = WriteFile(hFile,local_18,DVar4,&local_24,(LPOVERLAPPED)0x0);
    if (BVar5 == 0) goto LAB_005cd4cf;
    *(byte **)(param_1 + 4) = pbVar9 + (*(int *)(param_1 + 8) - param_3);
    if (DVar4 <= local_24) goto code_r0x005cd471;
  }
  goto LAB_005cd4d7;
code_r0x005cd471:
  if (local_20._1_1_ == '\n') {
    local_20 = 0xd;
    BVar5 = WriteFile(hFile,&local_20,1,&local_24,(LPOVERLAPPED)0x0);
    if (BVar5 == 0) {
LAB_005cd4cf:
      DVar4 = GetLastError();
      *(DWORD *)param_1 = DVar4;
      goto LAB_005cd4d7;
    }
    if (local_24 == 0) goto LAB_005cd4d7;
    *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + 1;
  }
  goto joined_r0x005cd394;
}


// ===== D0 write_text_ansi_nolock @ 005cd5cd

/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */
/* Library Function - Single Match
    struct `anonymous namespace'::write_result __cdecl write_text_ansi_nolock(int,char const *
   const,unsigned int)
   
   Library: Visual Studio 2015 Release */

void __cdecl write_text_ansi_nolock(int param_1,char *param_2,uint param_3)

{
  char cVar1;
  HANDLE hFile;
  BOOL BVar2;
  DWORD DVar3;
  char *pcVar4;
  int in_stack_00000010;
  uint local_1410;
  char *local_140c;
  char local_1408 [5120];
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_1408 + 0x1404);
  hFile = *(HANDLE *)((&DAT_00665408)[(int)param_2 >> 6] + 0x18 + ((uint)param_2 & 0x3f) * 0x30);
  *(undefined4 *)param_1 = 0;
  local_140c = (char *)(in_stack_00000010 + param_3);
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  do {
    if (local_140c <= param_3) break;
    pcVar4 = local_1408;
    do {
      if (local_140c <= param_3) break;
      cVar1 = *(char *)param_3;
      param_3 = param_3 + 1;
      if (cVar1 == '\n') {
        *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
        *pcVar4 = '\r';
        pcVar4 = pcVar4 + 1;
      }
      *pcVar4 = cVar1;
      pcVar4 = pcVar4 + 1;
    } while (pcVar4 < local_1408 + 0x13ff);
    BVar2 = WriteFile(hFile,local_1408,(int)pcVar4 - (int)local_1408,&local_1410,(LPOVERLAPPED)0x0);
    if (BVar2 == 0) {
      DVar3 = GetLastError();
      *(DWORD *)param_1 = DVar3;
      break;
    }
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + local_1410;
  } while ((uint)((int)pcVar4 - (int)local_1408) <= local_1410);
  __security_check_cookie(local_8 ^ (uint)(local_1408 + 0x1404));
  return;
}


// ===== D0 write_text_utf16le_nolock @ 005cd6ac

/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */
/* Library Function - Single Match
    struct `anonymous namespace'::write_result __cdecl write_text_utf16le_nolock(int,char const *
   const,unsigned int)
   
   Library: Visual Studio 2015 Release */

void __cdecl write_text_utf16le_nolock(int param_1,char *param_2,uint param_3)

{
  short sVar1;
  HANDLE hFile;
  BOOL BVar2;
  DWORD DVar3;
  short *psVar4;
  int in_stack_00000010;
  uint local_1410;
  short *local_140c;
  short local_1408 [2560];
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_1408 + 0xa02);
  hFile = *(HANDLE *)((&DAT_00665408)[(int)param_2 >> 6] + 0x18 + ((uint)param_2 & 0x3f) * 0x30);
  local_140c = (short *)(in_stack_00000010 + param_3);
  *(undefined4 *)param_1 = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  do {
    if (local_140c <= param_3) break;
    psVar4 = local_1408;
    do {
      if (local_140c <= param_3) break;
      sVar1 = *(short *)param_3;
      param_3 = param_3 + 2;
      if (sVar1 == 10) {
        *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 2;
        *psVar4 = 0xd;
        psVar4 = psVar4 + 1;
      }
      *psVar4 = sVar1;
      psVar4 = psVar4 + 1;
    } while (psVar4 < local_1408 + 0x9ff);
    BVar2 = WriteFile(hFile,local_1408,(int)psVar4 - (int)local_1408,&local_1410,(LPOVERLAPPED)0x0);
    if (BVar2 == 0) {
      DVar3 = GetLastError();
      *(DWORD *)param_1 = DVar3;
      break;
    }
    *(int *)(param_1 + 4) = *(int *)(param_1 + 4) + local_1410;
  } while ((uint)((int)psVar4 - (int)local_1408) <= local_1410);
  __security_check_cookie(local_8 ^ (uint)(local_1408 + 0xa02));
  return;
}


// ===== D0 write_text_utf8_nolock @ 005cd79a

/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */
/* Library Function - Single Match
    struct `anonymous namespace'::write_result __cdecl write_text_utf8_nolock(int,char const *
   const,unsigned int)
   
   Library: Visual Studio 2015 Release */

void __cdecl write_text_utf8_nolock(int param_1,char *param_2,uint param_3)

{
  WCHAR WVar1;
  HANDLE hFile;
  WCHAR *pWVar2;
  uint uVar3;
  BOOL BVar4;
  DWORD DVar5;
  uint uVar6;
  WCHAR *pWVar7;
  int in_stack_00000010;
  DWORD local_1414;
  WCHAR *local_1410;
  CHAR local_140c [3416];
  WCHAR local_6b4 [854];
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_6b4 + 0x358);
  hFile = *(HANDLE *)((&DAT_00665408)[(int)param_2 >> 6] + 0x18 + ((uint)param_2 & 0x3f) * 0x30);
  local_1410 = (WCHAR *)(in_stack_00000010 + param_3);
  *(undefined4 *)param_1 = 0;
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  pWVar7 = (WCHAR *)param_3;
  if (param_3 < local_1410) {
    do {
      uVar6 = 0;
      pWVar2 = local_6b4;
      do {
        if (local_1410 <= pWVar7) break;
        WVar1 = *pWVar7;
        pWVar7 = pWVar7 + 1;
        if (WVar1 == L'\n') {
          *pWVar2 = L'\r';
          pWVar2 = pWVar2 + 1;
        }
        *pWVar2 = WVar1;
        pWVar2 = pWVar2 + 1;
      } while (pWVar2 < local_6b4 + 0x354);
      uVar3 = WideCharToMultiByte(0xfde9,0,local_6b4,(int)pWVar2 - (int)local_6b4 >> 1,local_140c,
                                  0xd55,(LPCSTR)0x0,(LPBOOL)0x0);
      if (uVar3 == 0) {
LAB_005cd8ac:
        DVar5 = GetLastError();
        *(DWORD *)param_1 = DVar5;
        break;
      }
      do {
        BVar4 = WriteFile(hFile,local_140c + uVar6,uVar3 - uVar6,&local_1414,(LPOVERLAPPED)0x0);
        if (BVar4 == 0) goto LAB_005cd8ac;
        uVar6 = uVar6 + local_1414;
      } while (uVar6 < uVar3);
      *(uint *)(param_1 + 4) = (int)pWVar7 - param_3;
    } while (pWVar7 < local_1410);
  }
  __security_check_cookie(local_8 ^ (uint)(local_6b4 + 0x358));
  return;
}


// ===== D0 FUN_0049a723 @ 0049a723

void __thiscall FUN_0049a723(int param_1,LPCVOID param_2,DWORD param_3)

{
  DWORD DVar1;
  BOOL BVar2;
  DWORD DVar3;
  undefined4 uVar4;
  
  DVar1 = param_3;
  if (param_3 != 0) {
    BVar2 = WriteFile(*(HANDLE *)(param_1 + 4),param_2,param_3,&param_3,(LPOVERLAPPED)0x0);
    if (BVar2 == 0) {
      uVar4 = *(undefined4 *)(param_1 + 0xc);
      DVar3 = GetLastError();
      FUN_0049dea6(DVar3,uVar4);
    }
    if (param_3 != DVar1) {
                    /* WARNING: Subroutine does not return */
      FUN_0049daba(0xd,0xffffffff,*(undefined4 *)(param_1 + 0xc));
    }
  }
  return;
}


// ===== D0 Read @ 0049a5a7

/* Library Function - Single Match
    public: virtual unsigned int __thiscall CFile::Read(void *,unsigned int)
   
   Library: Visual Studio 2015 Release */

uint __thiscall CFile::Read(CFile *this,void *param_1,uint param_2)

{
  BOOL BVar1;
  DWORD DVar2;
  undefined4 uVar3;
  CFile *local_8;
  
  if (param_2 == 0) {
    local_8 = (CFile *)0x0;
  }
  else {
    local_8 = this;
    BVar1 = ReadFile(*(HANDLE *)(this + 4),param_1,param_2,(LPDWORD)&local_8,(LPOVERLAPPED)0x0);
    if (BVar1 == 0) {
      uVar3 = *(undefined4 *)(this + 0xc);
      DVar2 = GetLastError();
      FUN_0049dea6(DVar2,uVar3);
    }
  }
  return (uint)local_8;
}


// ===== D0 __read_nolock @ 005ce1b9

/* Library Function - Single Match
    __read_nolock
   
   Library: Visual Studio 2015 Release */

int __cdecl __read_nolock(int _FileHandle,void *_DstBuf,uint _MaxCharCount)

{
  ulong *puVar1;
  int *piVar2;
  wchar_t *pwVar3;
  int iVar4;
  BOOL BVar5;
  DWORD DVar6;
  uint uVar7;
  int unaff_ESI;
  wchar_t *_Memory;
  int iVar8;
  uint uVar9;
  longlong lVar10;
  DWORD local_2c;
  wchar_t *local_28;
  uint local_24;
  HANDLE local_20;
  int local_1c;
  uint local_18;
  int local_14;
  uint local_10;
  wchar_t *local_c;
  char local_6;
  byte local_5;
  
  if (_FileHandle == -2) {
    puVar1 = ___doserrno();
    *puVar1 = 0;
    piVar2 = __errno();
    *piVar2 = 9;
    return -1;
  }
  if ((-1 < _FileHandle) && ((uint)_FileHandle < DAT_00665608)) {
    local_18 = 1;
    iVar8 = _FileHandle >> 6;
    local_1c = (_FileHandle & 0x3fU) * 0x30;
    iVar4 = (&DAT_00665408)[iVar8];
    local_5 = *(byte *)(local_1c + 0x28 + iVar4);
    local_14 = iVar8;
    if ((local_5 & 1) != 0) {
      if (_MaxCharCount < 0x80000000) {
        if ((_MaxCharCount == 0) || ((local_5 & 2) != 0)) {
          return 0;
        }
        if (_DstBuf != (void *)0x0) {
          local_20 = *(HANDLE *)(local_1c + 0x18 + iVar4);
          local_5 = *(char *)(local_1c + 0x29 + iVar4);
          if (local_5 == '\x01') {
            if ((~(byte)_MaxCharCount & 1) == 0) goto LAB_005ce2a2;
            local_10 = 4;
            if (3 < _MaxCharCount >> 1) {
              local_10 = _MaxCharCount >> 1;
            }
            pwVar3 = (wchar_t *)__malloc_base(local_10);
            FID_conflict__free((void *)0x0);
            FID_conflict__free((void *)0x0);
            local_c = pwVar3;
            if (pwVar3 != (wchar_t *)0x0) {
              lVar10 = __lseeki64_nolock(_FileHandle,(ulonglong)local_18 << 0x20,unaff_ESI);
              iVar4 = (&DAT_00665408)[iVar8];
              *(int *)(local_1c + 0x20 + iVar4) = (int)lVar10;
              *(int *)(local_1c + 0x24 + iVar4) = (int)((ulonglong)lVar10 >> 0x20);
              _Memory = pwVar3;
              goto LAB_005ce333;
            }
            piVar2 = __errno();
            *piVar2 = 0xc;
            puVar1 = ___doserrno();
            *puVar1 = 8;
          }
          else if ((local_5 == '\x02') && ((~_MaxCharCount & 1) == 0)) {
LAB_005ce2a2:
            puVar1 = ___doserrno();
            *puVar1 = 0;
            piVar2 = __errno();
            *piVar2 = 0x16;
            FUN_005bb872();
            pwVar3 = (wchar_t *)0x0;
          }
          else {
            local_10 = _MaxCharCount;
            local_c = _DstBuf;
            pwVar3 = _DstBuf;
            _Memory = (wchar_t *)0x0;
LAB_005ce333:
            uVar9 = 0;
            local_24 = (&DAT_00665408)[local_14];
            uVar7 = local_10;
            if ((*(byte *)(local_1c + 0x28 + local_24) & 0x48) != 0) {
              local_6 = *(char *)(local_1c + 0x2a + local_24);
              if ((local_6 != '\n') && (local_10 != 0)) {
                *(char *)pwVar3 = local_6;
                local_c = (wchar_t *)((int)pwVar3 + 1);
                uVar7 = local_10 - 1;
                *(undefined1 *)(local_1c + 0x2a + (&DAT_00665408)[local_14]) = 10;
                uVar9 = local_18;
                if (local_5 != '\0') {
                  local_6 = *(char *)(local_1c + 0x2b + (&DAT_00665408)[local_14]);
                  if ((local_6 != '\n') && (uVar7 != 0)) {
                    uVar9 = 2;
                    *(char *)local_c = local_6;
                    local_c = pwVar3 + 1;
                    uVar7 = local_10 - 2;
                    *(undefined1 *)(local_1c + 0x2b + (&DAT_00665408)[local_14]) = 10;
                    if (local_5 == (char)local_18) {
                      local_6 = *(char *)(local_1c + 0x2c + (&DAT_00665408)[local_14]);
                      if ((local_6 != '\n') && (uVar7 != 0)) {
                        uVar9 = 3;
                        *(char *)local_c = local_6;
                        local_c = (wchar_t *)((int)pwVar3 + 3);
                        *(undefined1 *)(local_1c + 0x2c + (&DAT_00665408)[local_14]) = 10;
                        uVar7 = local_10 - 3;
                      }
                    }
                  }
                }
              }
            }
            local_10 = uVar7;
            local_28 = pwVar3;
            iVar4 = __isatty(_FileHandle);
            pwVar3 = _Memory;
            if (((iVar4 == 0) ||
                ((*(byte *)(local_1c + 0x28 + (&DAT_00665408)[local_14]) & 0x80) == 0)) ||
               (BVar5 = GetConsoleMode(local_20,&local_2c), BVar5 == 0)) {
              local_18 = local_18 & 0xffffff00;
LAB_005ce4a1:
              BVar5 = ReadFile(local_20,local_c,local_10,&local_24,(LPOVERLAPPED)0x0);
              if ((BVar5 != 0) && (local_24 <= _MaxCharCount)) {
                uVar7 = local_24;
LAB_005ce4c6:
                uVar9 = uVar9 + uVar7;
                if ((*(byte *)(local_1c + 0x28 + (&DAT_00665408)[local_14]) & 0x80) != 0) {
                  if (local_5 == '\x02') {
                    if ((char)local_18 == '\0') {
                      uVar9 = translate_text_mode_nolock<wchar_t>(_FileHandle,local_28,uVar9 >> 1);
                    }
                    else {
                      uVar9 = translate_utf16_from_console_nolock(_FileHandle,local_28,uVar9 >> 1);
                    }
                  }
                  else {
                    uVar9 = translate_ansi_or_utf8_nolock
                                      (_FileHandle,(char *)local_c,uVar9,_DstBuf,_MaxCharCount >> 1)
                    ;
                  }
                }
                goto LAB_005ce483;
              }
              DVar6 = GetLastError();
              if (DVar6 != 5) {
                if (DVar6 == 0x6d) {
                  uVar9 = 0;
                  goto LAB_005ce483;
                }
                goto LAB_005ce479;
              }
              piVar2 = __errno();
              *piVar2 = 9;
              puVar1 = ___doserrno();
              *puVar1 = 5;
            }
            else {
              if (local_5 != '\x02') goto LAB_005ce4a1;
              BVar5 = ReadConsoleW(local_20,local_c,local_10 >> 1,&local_24,
                                   (PCONSOLE_READCONSOLE_CONTROL)0x0);
              if (BVar5 != 0) {
                uVar7 = local_24 * 2;
                goto LAB_005ce4c6;
              }
              DVar6 = GetLastError();
LAB_005ce479:
              ___acrt_errno_map_os_error(DVar6);
            }
          }
          uVar9 = 0xffffffff;
          _Memory = pwVar3;
LAB_005ce483:
          FID_conflict__free(_Memory);
          return uVar9;
        }
      }
      puVar1 = ___doserrno();
      *puVar1 = 0;
      piVar2 = __errno();
      *piVar2 = 0x16;
      goto LAB_005ce560;
    }
  }
  puVar1 = ___doserrno();
  *puVar1 = 0;
  piVar2 = __errno();
  *piVar2 = 9;
LAB_005ce560:
  FUN_005bb872();
  return -1;
}


// ===== D0 translate_text_mode_nolock<wchar_t> @ 005cdd15

/* Library Function - Single Match
    int __cdecl translate_text_mode_nolock<wchar_t>(int,wchar_t * const,unsigned int)
   
   Library: Visual Studio 2015 Release */

int __cdecl translate_text_mode_nolock<wchar_t>(int param_1,wchar_t *param_2,uint param_3)

{
  byte *pbVar1;
  byte bVar2;
  wchar_t wVar3;
  int iVar4;
  BOOL BVar5;
  wchar_t *pwVar6;
  wchar_t *pwVar7;
  wchar_t *pwVar8;
  int unaff_EDI;
  int iVar9;
  DWORD local_1c;
  HANDLE local_18;
  wchar_t *local_14;
  wchar_t *local_10;
  int local_c;
  short local_8 [2];
  
  local_c = param_1 >> 6;
  iVar9 = (param_1 & 0x3fU) * 0x30;
  iVar4 = (&DAT_00665408)[local_c];
  local_18 = *(HANDLE *)(iVar4 + 0x18 + iVar9);
  if ((param_3 == 0) || (*param_2 != L'\n')) {
    pbVar1 = (byte *)(iVar4 + 0x28 + iVar9);
    *pbVar1 = *pbVar1 & 0xfb;
  }
  else {
    pbVar1 = (byte *)(iVar4 + 0x28 + iVar9);
    *pbVar1 = *pbVar1 | 4;
  }
  local_14 = param_2 + param_3;
  pwVar8 = param_2;
  if (param_2 < local_14) {
    local_10 = param_2 + 1;
    pwVar6 = param_2;
    do {
      wVar3 = *pwVar6;
      if (wVar3 == L'\x1a') {
        bVar2 = *(byte *)((&DAT_00665408)[local_c] + 0x28 + iVar9);
        if ((bVar2 & 0x40) == 0) {
          *(byte *)((&DAT_00665408)[local_c] + 0x28 + iVar9) = bVar2 | 2;
        }
        else {
          *pwVar8 = *pwVar6;
          pwVar8 = pwVar8 + 1;
        }
        break;
      }
      if (wVar3 == L'\r') {
        if (local_10 < local_14) {
          if (*local_10 == L'\n') {
            pwVar7 = pwVar6 + 2;
            *pwVar8 = L'\n';
            local_10 = local_10 + 2;
            pwVar8 = pwVar8 + 1;
            goto LAB_005cde9c;
          }
          *pwVar8 = L'\r';
          pwVar8 = pwVar8 + 1;
          local_10 = local_10 + 1;
        }
        else {
          local_10 = local_10 + 1;
          pwVar7 = pwVar6 + 1;
          BVar5 = ReadFile(local_18,local_8,2,&local_1c,(LPOVERLAPPED)0x0);
          if ((BVar5 == 0) || (local_1c == 0)) {
LAB_005cde8d:
            *pwVar8 = L'\r';
            pwVar8 = pwVar8 + 1;
          }
          else if ((*(byte *)((&DAT_00665408)[local_c] + 0x28 + iVar9) & 0x48) == 0) {
            if ((local_8[0] == 10) && (pwVar8 == param_2)) {
              *pwVar8 = L'\n';
              pwVar8 = pwVar8 + 1;
              goto LAB_005cde9c;
            }
            __lseeki64_nolock(param_1,0x1ffffffff,unaff_EDI);
            if (local_8[0] != 10) goto LAB_005cde8d;
          }
          else if (local_8[0] == 10) {
            *pwVar8 = L'\n';
          }
          else {
            *pwVar8 = L'\r';
            *(char *)((&DAT_00665408)[local_c] + 0x2a + iVar9) = (char)local_8[0];
            *(char *)((&DAT_00665408)[local_c] + 0x2b + iVar9) = (char)((ushort)local_8[0] >> 8);
            *(undefined1 *)((&DAT_00665408)[local_c] + 0x2c + iVar9) = 10;
          }
        }
        pwVar7 = pwVar6 + 1;
      }
      else {
        pwVar7 = pwVar6 + 1;
        *pwVar8 = wVar3;
        pwVar8 = pwVar8 + 1;
        local_10 = local_10 + 1;
      }
LAB_005cde9c:
      pwVar6 = pwVar7;
    } while (pwVar7 < local_14);
  }
  return (int)pwVar8 - (int)param_2 & 0xfffffffe;
}


// ===== D0 translate_text_mode_nolock<char> @ 005cdbbe

/* Library Function - Single Match
    int __cdecl translate_text_mode_nolock<char>(int,char * const,unsigned int)
   
   Library: Visual Studio 2015 Release */

int __cdecl translate_text_mode_nolock<char>(int param_1,char *param_2,uint param_3)

{
  byte *pbVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  BOOL BVar5;
  char *pcVar6;
  char *pcVar7;
  int unaff_EDI;
  int iVar8;
  DWORD local_1c;
  HANDLE local_18;
  int local_14;
  char *local_10;
  char *local_c;
  char local_5;
  
  local_14 = param_1 >> 6;
  iVar8 = (param_1 & 0x3fU) * 0x30;
  iVar4 = (&DAT_00665408)[local_14];
  local_18 = *(HANDLE *)(iVar4 + 0x18 + iVar8);
  if ((param_3 == 0) || (*param_2 != '\n')) {
    pbVar1 = (byte *)(iVar4 + 0x28 + iVar8);
    *pbVar1 = *pbVar1 & 0xfb;
  }
  else {
    pbVar1 = (byte *)(iVar4 + 0x28 + iVar8);
    *pbVar1 = *pbVar1 | 4;
  }
  local_c = param_2 + param_3;
  pcVar7 = param_2;
  if (param_2 < local_c) {
    local_10 = param_2 + 1;
    pcVar6 = param_2;
    do {
      cVar2 = *pcVar6;
      if (cVar2 == '\x1a') {
        bVar3 = *(byte *)((&DAT_00665408)[local_14] + 0x28 + iVar8);
        if ((bVar3 & 0x40) == 0) {
          *(byte *)((&DAT_00665408)[local_14] + 0x28 + iVar8) = bVar3 | 2;
        }
        else {
          *pcVar7 = *pcVar6;
          pcVar7 = pcVar7 + 1;
        }
        break;
      }
      if (cVar2 == '\r') {
        if (local_c <= local_10) {
          local_10 = local_10 + 1;
          BVar5 = ReadFile(local_18,&local_5,1,&local_1c,(LPOVERLAPPED)0x0);
          if ((BVar5 == 0) || (local_1c == 0)) {
LAB_005cdcd4:
            *pcVar7 = '\r';
            pcVar7 = pcVar7 + 1;
          }
          else if ((*(byte *)((&DAT_00665408)[local_14] + 0x28 + iVar8) & 0x48) == 0) {
            if ((local_5 == '\n') && (pcVar7 == param_2)) {
              *pcVar7 = '\n';
              pcVar7 = pcVar7 + 1;
            }
            else {
              __lseeki64_nolock(param_1,0x1ffffffff,unaff_EDI);
              if (local_5 != '\n') goto LAB_005cdcd4;
            }
          }
          else if (local_5 == '\n') {
            *pcVar7 = '\n';
          }
          else {
            *pcVar7 = '\r';
            *(char *)((&DAT_00665408)[local_14] + 0x2a + iVar8) = local_5;
          }
          goto LAB_005cdcde;
        }
        if (*local_10 == '\n') {
          pcVar6 = pcVar6 + 2;
          *pcVar7 = '\n';
          local_10 = local_10 + 2;
          pcVar7 = pcVar7 + 1;
        }
        else {
          *pcVar7 = '\r';
          pcVar7 = pcVar7 + 1;
          pcVar6 = pcVar6 + 1;
          local_10 = local_10 + 1;
        }
      }
      else {
        *pcVar7 = cVar2;
        pcVar7 = pcVar7 + 1;
        local_10 = local_10 + 1;
LAB_005cdcde:
        pcVar6 = pcVar6 + 1;
      }
    } while (pcVar6 < local_c);
  }
  return (int)pcVar7 - (int)param_2;
}


// ===== D0 FUN_004368d0 @ 004368d0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_004368d0(int param_1)

{
  char cVar1;
  byte bVar2;
  HDEVINFO DeviceInfoSet;
  BOOL BVar3;
  PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData;
  HANDLE hFile;
  char *_Dst;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint extraout_ECX;
  undefined4 extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  int extraout_ECX_05;
  undefined4 *puVar8;
  undefined4 uVar9;
  DWORD local_b4;
  int local_b0;
  LPCWSTR local_ac;
  int local_a8;
  undefined4 local_a4;
  HANDLE local_a0;
  DWORD local_9c;
  HDEVINFO local_98;
  int local_94;
  undefined1 local_90 [4];
  undefined1 local_8c [4];
  ushort local_88;
  _SP_DEVICE_INTERFACE_DATA local_4c;
  GUID local_30;
  undefined1 local_20 [4];
  short local_1c;
  short local_1a;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d9d8b;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_20 + 0x1c);
  ExceptionList = &local_10;
  HidD_GetHidGuid(&local_30,local_14);
  DeviceInfoSet = SetupDiGetClassDevsW(&local_30,(PCWSTR)0x0,(HWND)0x0,0x12);
  local_4c.cbSize = 0x1c;
  local_98 = DeviceInfoSet;
  BVar3 = SetupDiEnumDeviceInterfaces
                    (DeviceInfoSet,(PSP_DEVINFO_DATA)0x0,&local_30,*(DWORD *)(param_1 + 0x230),
                     &local_4c);
  if (BVar3 == 0) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
  }
  else {
    SetupDiGetDeviceInterfaceDetailW
              (DeviceInfoSet,&local_4c,(PSP_DEVICE_INTERFACE_DETAIL_DATA_W)0x0,0,&local_9c,
               (PSP_DEVINFO_DATA)0x0);
    DeviceInterfaceDetailData = (PSP_DEVICE_INTERFACE_DETAIL_DATA_W)FUN_005be5f2(local_9c);
    DeviceInterfaceDetailData->cbSize = 6;
    BVar3 = SetupDiGetDeviceInterfaceDetailW
                      (local_98,&local_4c,DeviceInterfaceDetailData,local_9c,&local_9c,
                       (PSP_DEVINFO_DATA)0x0);
    if ((BVar3 == 0) ||
       (hFile = CreateFileW(DeviceInterfaceDetailData->DevicePath,0xc0000000,3,
                            (LPSECURITY_ATTRIBUTES)0x0,3,0,(HANDLE)0x0), local_a0 = hFile,
       hFile == (HANDLE)0xffffffff)) {
      SetupDiDestroyDeviceInfoList(local_98);
      FID_conflict__free(DeviceInterfaceDetailData);
    }
    else {
      HidD_GetAttributes(hFile,local_20);
      HidD_GetPreparsedData(hFile,&local_a4);
      HidP_GetCaps(local_a4,local_8c);
      if ((local_1c == 0x4f3) && (local_1a == 0x26e)) {
        local_b4 = 0;
        _Dst = (char *)FUN_00489947(local_88);
        _memset(_Dst,0xff,(uint)local_88);
        *_Dst = '\x04';
        *(undefined4 *)(param_1 + 0x254) = 1;
        iVar6 = 1;
        do {
          if (iVar6 == 0) break;
          local_b0 = ReadFile(hFile,_Dst,(uint)local_88,&local_b4,(LPOVERLAPPED)0x0);
          if (local_b0 != 0) {
            if (*(int *)(param_1 + 0xe17b8) == 0) {
              if ((*_Dst == '\x04') && (*(int *)(param_1 + 0xe16e4) == 0)) {
                local_94 = 0;
                local_a8 = FUN_00446c00();
                bVar2 = _Dst[2];
                uVar7 = (uint)bVar2;
                if (*(uint *)(param_1 + 0xd6ed0) != uVar7) {
                  *(uint *)(param_1 + 0xd6ed0) = uVar7;
                  uVar7 = local_a8 * 0x3ec;
                  local_94 = 1;
                  (&DAT_009c1c3e)[uVar7] = bVar2;
                }
                *(char *)(param_1 + 0xe178c) = _Dst[4];
                if (_Dst[5] == '\x01') {
                  *(undefined4 *)(param_1 + 0xe1788) = 1;
                }
                else if (_Dst[5] == '\x02') {
                  *(undefined4 *)(param_1 + 0xe1788) = 2;
                  *(undefined1 *)(param_1 + 0xe178c) = 100;
                }
                else {
                  *(undefined4 *)(param_1 + 0xe1788) = 0;
                }
                iVar6 = *(int *)(param_1 + 0xe17a8);
                cVar1 = _Dst[8];
                if (cVar1 == '\b') {
                  *(undefined4 *)(param_1 + 0xe17a8) = 8;
                }
                else if (cVar1 == '\x04') {
                  *(undefined4 *)(param_1 + 0xe17a8) = 4;
                }
                else if (cVar1 == '\x02') {
                  *(undefined4 *)(param_1 + 0xe17a8) = 2;
                }
                else if (cVar1 == '\x01') {
                  *(undefined4 *)(param_1 + 0xe17a8) = 1;
                }
                iVar5 = *(int *)(param_1 + 0xe17a8);
                local_a8 = local_a8 * 0x3ec;
                if (iVar5 == 8) {
                  cVar1 = _Dst[3];
                  if (cVar1 == '\b') {
                    bVar2 = 0;
                  }
                  else if (cVar1 == '\x04') {
                    bVar2 = 1;
                  }
                  else if (cVar1 == '\x02') {
                    bVar2 = 2;
                  }
                  else if (cVar1 == '\x01') {
                    bVar2 = 3;
                  }
                  else if (cVar1 == '\x11') {
                    bVar2 = 4;
                  }
                  else {
                    bVar2 = (cVar1 != '\x12') + 5;
                  }
                }
                else if (iVar5 == 4) {
                  cVar1 = _Dst[3];
                  if (cVar1 == '\b') {
                    bVar2 = 0;
                  }
                  else if (cVar1 == '\x04') {
                    bVar2 = 1;
                  }
                  else if (cVar1 == '\x02') {
                    bVar2 = 2;
                  }
                  else if (cVar1 == '\x01') {
                    bVar2 = 3;
                  }
                  else {
                    bVar2 = (cVar1 != '\x11') + 4;
                  }
                }
                else {
                  cVar1 = _Dst[3];
                  if (iVar5 == 2) {
                    if (cVar1 == '\b') {
                      bVar2 = 0;
                    }
                    else if (cVar1 == '\x04') {
                      bVar2 = 1;
                    }
                    else if (cVar1 == '\x02') {
                      bVar2 = 2;
                    }
                    else {
                      bVar2 = (cVar1 != '\x01') + 3;
                    }
                  }
                  else if (cVar1 == '\b') {
                    bVar2 = 0;
                  }
                  else if (cVar1 == '\x04') {
                    bVar2 = 1;
                  }
                  else {
                    bVar2 = (cVar1 != '\x02') + 2;
                  }
                }
                if ((&DAT_009c19e8)[local_a8] != bVar2) {
                  (&DAT_009c19e8)[local_a8] = bVar2;
                  *(undefined2 *)(&DAT_009c19e9 + local_a8) = 0;
                  FUN_0043eea0(&DAT_009c43fc + bVar2);
                  FUN_0043daf0(uVar7);
                  local_94 = 1;
                  uVar7 = extraout_ECX;
                }
                iVar5 = local_a8;
                cVar1 = _Dst[6];
                if ((&DAT_009c19f4)[local_a8] != cVar1) {
                  FUN_0043e630();
                  local_8 = 0;
                  if (cVar1 == '\x02') {
                    puVar8 = (undefined4 *)&DAT_009c2dac;
                  }
                  else if (cVar1 == '\x03') {
                    puVar8 = (undefined4 *)&DAT_009c2db0;
                  }
                  else if (cVar1 == '\x04') {
                    puVar8 = (undefined4 *)&DAT_009c2db4;
                  }
                  else {
                    puVar8 = &DAT_009c2dcc;
                  }
                  FUN_0043ed70(puVar8);
                  (&DAT_009c19f4)[iVar5] = cVar1;
                  *(undefined2 *)(&DAT_009c19f5 + iVar5) = 0;
                  uVar9 = extraout_ECX_00;
                  FUN_0043eea0(local_90);
                  FUN_004498b0(uVar9);
                  local_94 = 1;
                  local_8 = 0xffffffff;
                  FUN_00408780();
                  uVar7 = extraout_ECX_01;
                }
                if (_Dst[7] == 0) {
                  *(undefined4 *)(param_1 + 0xe17ac) = 0;
                }
                else {
                  uVar4 = (uint)(byte)_Dst[7];
                  if (uVar4 != *(uint *)(param_1 + 0xe17ac)) {
                    *(uint *)(param_1 + 0xe17ac) = uVar4;
                    iVar5 = FUN_004496c0(uVar4 - 1);
                    uVar7 = extraout_ECX_02;
                    if (iVar5 != 0) {
                      FUN_00449320(&local_ac);
                      ShellExecuteW((HWND)0x0,L"open",local_ac,(LPCWSTR)0x0,(LPCWSTR)0x0,1);
                      FUN_00408780();
                      uVar7 = extraout_ECX_03;
                    }
                  }
                }
                if (iVar6 != *(int *)(param_1 + 0xe17a8)) {
                  FUN_0042fe10();
                  uVar7 = extraout_ECX_04;
                }
                bVar2 = _Dst[9];
                uVar4 = (uint)bVar2;
                *(uint *)(param_1 + 0xd6ed4) = uVar4;
                if (uVar4 == 4) {
                  uVar4 = 0x3104;
                  if (DAT_006659d8 != 0x3104) goto LAB_0043703b;
                }
                else if (uVar4 == 9) {
                  uVar4 = 0x3809;
                  if (DAT_006659d8 != 0x3809) goto LAB_0043703b;
                }
                else if (uVar4 == 0x20) {
                  uVar4 = 0x3220;
                  if (DAT_006659d8 != 0x3220) goto LAB_0043703b;
                }
                else if (uVar4 == 6) {
                  uVar4 = 0x205;
                  if (DAT_006659d8 != 0x205) goto LAB_0043703b;
                }
                else if (uVar4 == 0x11) {
                  uVar4 = 0x3311;
                  if (DAT_006659d8 != 0x3311) goto LAB_0043703b;
                }
                else if (uVar4 == 0x25) {
                  uVar4 = 0x3325;
                  if (DAT_006659d8 != 0x3325) goto LAB_0043703b;
                }
                else if (uVar4 == 0x27) {
                  uVar4 = 0x3327;
                  if (DAT_006659d8 != 0x3327) goto LAB_0043703b;
                }
                else if (uVar4 == 0x12) {
                  uVar4 = 0x3212;
                  if (DAT_006659d8 != 0x3212) goto LAB_0043703b;
                }
                else if (uVar4 == 0x35) {
                  uVar4 = 0x3335;
                  if (DAT_006659d8 != 0x3335) goto LAB_0043703b;
                }
                else if (uVar4 == 0x60) {
                  uVar4 = 0x3360;
                  if (DAT_006659d8 != 0x3360) goto LAB_0043703b;
                }
                else if (uVar4 == 0x89) {
                  uVar4 = 0x3389;
                  if (DAT_006659d8 != 0x3389) goto LAB_0043703b;
                }
                else if (uVar4 == 0x95) {
                  uVar4 = 0x3395;
                  if (DAT_006659d8 != 0x3395) goto LAB_0043703b;
                }
                else if (uVar4 == 0x50) {
                  uVar4 = 0x3950;
                  if (DAT_006659d8 != 0x3950) goto LAB_0043703b;
                }
                else if (uVar4 == 0x70) {
                  if (DAT_006659d8 != bVar2) goto LAB_0043703b;
                }
                else if (uVar4 == 0x99) {
                  uVar4 = 0x3399;
                  if (DAT_006659d8 != 0x3399) goto LAB_0043703b;
                }
                else if (uVar4 != 0) {
                  if (uVar4 == 4) {
                    uVar4 = 0x3104;
LAB_0043703b:
                    _DAT_006659d8 = CONCAT22(DAT_006659d8_2,(short)uVar4);
                  }
                  else {
                    if (uVar4 == 9) {
                      uVar4 = 0x3809;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x20) {
                      uVar4 = 0x3220;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 6) {
                      uVar4 = 0x205;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x11) {
                      uVar4 = 0x3311;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x25) {
                      uVar4 = 0x3325;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x27) {
                      uVar4 = 0x3327;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x12) {
                      uVar4 = 0x3212;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x35) {
                      uVar4 = 0x3335;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x60) {
                      uVar4 = 0x3360;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x89) {
                      uVar4 = 0x3389;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x95) {
                      uVar4 = 0x3395;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x50) {
                      uVar4 = 0x3950;
                      goto LAB_0043703b;
                    }
                    if (uVar4 == 0x70) goto LAB_0043703b;
                    if (uVar4 == 0x99) {
                      uVar4 = 0x3399;
                      goto LAB_0043703b;
                    }
                  }
                  FUN_004469e0(uVar7);
                  uVar7 = ~_DAT_006659d8;
                  *(short *)(param_1 + 0xe177c) = (short)uVar7;
                  FUN_00446aa0(uVar7);
                  FUN_0042fd20();
                  FUN_00446c00();
                  do {
                    FUN_004486c0();
                  } while (extraout_ECX_05 + 0x3ec < 0x9c2c14);
                  FUN_00433340();
                  FUN_004089f0();
                  (**(code **)(*DAT_00665990 + 0x24))(DAT_00665970 != 0);
                  uVar7 = 0;
                  do {
                    iVar6 = FUN_004816f0(uVar7 + 0xce4);
                    if (iVar6 != 0) {
                      FUN_00486530(*(undefined4 *)(param_1 + 0xe1780));
                    }
                    uVar7 = uVar7 + 1;
                  } while (uVar7 < 8);
                  FUN_0042fe10();
                  InvalidateRect(*(HWND *)(param_1 + 0x20),(RECT *)0x0,1);
                }
                if (local_94 != 0) {
                  *(undefined4 *)(param_1 + 0xe1770) = 1;
                  PostMessageW(*(HWND *)(param_1 + 0x20),0x42b,1,0);
                  FUN_0042fe10();
                  FUN_00439600();
                }
                hFile = local_a0;
              }
            }
            else {
              *(int *)(param_1 + 0xe17b8) = *(int *)(param_1 + 0xe17b8) + -1;
              *_Dst = -1;
            }
          }
          iVar6 = local_b0;
        } while (*(int *)(param_1 + 0x254) != 0);
        FID_conflict__free(_Dst);
        if (6 < DeviceInterfaceDetailData->cbSize) goto LAB_0043719a;
        HidD_FreePreparsedData(local_a4);
        SetupDiDestroyDeviceInfoList(local_98);
        FID_conflict__free(DeviceInterfaceDetailData);
        hFile = local_a0;
      }
      else {
        HidD_FreePreparsedData(local_a4);
        SetupDiDestroyDeviceInfoList(local_98);
        FID_conflict__free(DeviceInterfaceDetailData);
      }
      CloseHandle(hFile);
    }
  }
LAB_0043719a:
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_20 + 0x1c));
  return;
}


// ===== D0 FUN_004379f0 @ 004379f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_004379f0(int param_1)

{
  char cVar1;
  byte bVar2;
  HDEVINFO DeviceInfoSet;
  BOOL BVar3;
  PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData;
  HANDLE hFile;
  char *_Dst;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint extraout_ECX;
  undefined4 extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  int extraout_ECX_05;
  undefined4 *puVar8;
  undefined4 uVar9;
  DWORD local_b4;
  LPCWSTR local_b0;
  int local_ac;
  undefined4 local_a8;
  HANDLE local_a4;
  DWORD local_a0;
  HDEVINFO local_9c;
  int local_98;
  undefined1 local_94 [4];
  BOOL local_90;
  undefined1 local_8c [4];
  ushort local_88;
  _SP_DEVICE_INTERFACE_DATA local_4c;
  GUID local_30;
  undefined1 local_20 [4];
  short local_1c;
  short local_1a;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d9dcb;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_20 + 0x1c);
  ExceptionList = &local_10;
  HidD_GetHidGuid(&local_30,local_14);
  DeviceInfoSet = SetupDiGetClassDevsW(&local_30,(PCWSTR)0x0,(HWND)0x0,0x12);
  local_4c.cbSize = 0x1c;
  local_9c = DeviceInfoSet;
  BVar3 = SetupDiEnumDeviceInterfaces
                    (DeviceInfoSet,(PSP_DEVINFO_DATA)0x0,&local_30,*(DWORD *)(param_1 + 0x224),
                     &local_4c);
  if (BVar3 == 0) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
  }
  else {
    SetupDiGetDeviceInterfaceDetailW
              (DeviceInfoSet,&local_4c,(PSP_DEVICE_INTERFACE_DETAIL_DATA_W)0x0,0,&local_a0,
               (PSP_DEVINFO_DATA)0x0);
    DeviceInterfaceDetailData = (PSP_DEVICE_INTERFACE_DETAIL_DATA_W)FUN_005be5f2(local_a0);
    DeviceInterfaceDetailData->cbSize = 6;
    BVar3 = SetupDiGetDeviceInterfaceDetailW
                      (local_9c,&local_4c,DeviceInterfaceDetailData,local_a0,&local_a0,
                       (PSP_DEVINFO_DATA)0x0);
    if (BVar3 != 0) {
      hFile = CreateFileW(DeviceInterfaceDetailData->DevicePath,0xc0000000,3,
                          (LPSECURITY_ATTRIBUTES)0x0,3,0,(HANDLE)0x0);
      local_a4 = hFile;
      if (hFile != (HANDLE)0xffffffff) {
        HidD_GetAttributes(hFile,local_20);
        HidD_GetPreparsedData(hFile,&local_a8);
        HidP_GetCaps(local_a8,local_8c);
        if ((local_1c == 0x4f3) && (local_1a == 0x26f)) {
          local_b4 = 0;
          _Dst = (char *)FUN_00489947(local_88);
          _memset(_Dst,0xff,(uint)local_88);
          *_Dst = '\x04';
          *(undefined4 *)(param_1 + 600) = 1;
          iVar6 = 1;
          do {
            if (iVar6 == 0) break;
            local_90 = ReadFile(hFile,_Dst,(uint)local_88,&local_b4,(LPOVERLAPPED)0x0);
            if (local_90 != 0) {
              if (*(int *)(param_1 + 0xe17b8) == 0) {
                if (*_Dst == '\x04') {
                  if ((*(int *)(param_1 + 0x200) == 0) && (*(int *)(param_1 + 0x1fc) == 0)) {
                    cVar1 = _Dst[1];
                    if (cVar1 == '\0') {
LAB_00437c19:
                      if ((DAT_00665978 != 1) &&
                         (((cVar1 != '\0' || (DAT_00665978 != 0)) || (DAT_00665964 == 2))))
                      goto LAB_00437c3e;
                    }
                    else if (DAT_00665978 != 0) {
                      if (cVar1 != '\0') goto LAB_00437c3e;
                      goto LAB_00437c19;
                    }
                    SetTimer(*(HWND *)(param_1 + 0x20),0x50,100,(TIMERPROC)0x0);
                  }
LAB_00437c3e:
                  if (_Dst[1] == '\0') {
                    DAT_00665978 = 0;
                  }
                  else {
                    DAT_00665978 = 1;
                    if (*(int *)(param_1 + 0xe16e4) == 0) {
                      local_98 = 0;
                      local_ac = FUN_00446c00();
                      bVar2 = _Dst[2];
                      uVar7 = (uint)bVar2;
                      if (*(uint *)(param_1 + 0xd6ed0) != uVar7) {
                        *(uint *)(param_1 + 0xd6ed0) = uVar7;
                        uVar7 = local_ac * 0x3ec;
                        local_98 = 1;
                        (&DAT_009c1c3e)[uVar7] = bVar2;
                      }
                      *(char *)(param_1 + 0xe178c) = _Dst[4];
                      if (_Dst[5] == '\x01') {
                        *(undefined4 *)(param_1 + 0xe1788) = 1;
                      }
                      else if (_Dst[5] == '\x02') {
                        *(undefined4 *)(param_1 + 0xe1788) = 2;
                        *(undefined1 *)(param_1 + 0xe178c) = 100;
                      }
                      else {
                        *(undefined4 *)(param_1 + 0xe1788) = 0;
                      }
                      iVar6 = *(int *)(param_1 + 0xe17a8);
                      cVar1 = _Dst[8];
                      if (cVar1 == '\b') {
                        *(undefined4 *)(param_1 + 0xe17a8) = 8;
                      }
                      else if (cVar1 == '\x04') {
                        *(undefined4 *)(param_1 + 0xe17a8) = 4;
                      }
                      else if (cVar1 == '\x02') {
                        *(undefined4 *)(param_1 + 0xe17a8) = 2;
                      }
                      else if (cVar1 == '\x01') {
                        *(undefined4 *)(param_1 + 0xe17a8) = 1;
                      }
                      cVar1 = _Dst[3];
                      local_ac = local_ac * 0x3ec;
                      if (cVar1 == '\b') {
                        bVar2 = 0;
                      }
                      else if (cVar1 == '\x04') {
                        bVar2 = 1;
                      }
                      else if (cVar1 == '\x02') {
                        bVar2 = 2;
                      }
                      else if (cVar1 == '\x01') {
                        bVar2 = 3;
                      }
                      else if (cVar1 == '\x11') {
                        bVar2 = 4;
                      }
                      else {
                        bVar2 = (cVar1 != '\x12') + 5;
                      }
                      if ((&DAT_009c19e8)[local_ac] != bVar2) {
                        (&DAT_009c19e8)[local_ac] = bVar2;
                        *(undefined2 *)(&DAT_009c19e9 + local_ac) = 0;
                        FUN_0043eea0(&DAT_009c43fc + bVar2);
                        FUN_0043daf0(uVar7);
                        local_98 = 1;
                        uVar7 = extraout_ECX;
                      }
                      iVar5 = local_ac;
                      cVar1 = _Dst[6];
                      if ((&DAT_009c19f4)[local_ac] != cVar1) {
                        FUN_0043e630();
                        local_8 = 0;
                        if (cVar1 == '\x02') {
                          puVar8 = (undefined4 *)&DAT_009c2dac;
                        }
                        else if (cVar1 == '\x03') {
                          puVar8 = (undefined4 *)&DAT_009c2db0;
                        }
                        else if (cVar1 == '\x04') {
                          puVar8 = (undefined4 *)&DAT_009c2db4;
                        }
                        else {
                          puVar8 = &DAT_009c2dcc;
                        }
                        FUN_0043ed70(puVar8);
                        (&DAT_009c19f4)[iVar5] = cVar1;
                        *(undefined2 *)(&DAT_009c19f5 + iVar5) = 0;
                        uVar9 = extraout_ECX_00;
                        FUN_0043eea0(local_94);
                        FUN_004498b0(uVar9);
                        local_98 = 1;
                        local_8 = 0xffffffff;
                        FUN_00408780();
                        uVar7 = extraout_ECX_01;
                      }
                      if (_Dst[7] == 0) {
                        *(undefined4 *)(param_1 + 0xe17b0) = 0;
                      }
                      else {
                        uVar4 = (uint)(byte)_Dst[7];
                        if (uVar4 != *(uint *)(param_1 + 0xe17b0)) {
                          *(uint *)(param_1 + 0xe17b0) = uVar4;
                          iVar5 = FUN_004496c0(uVar4 - 1);
                          uVar7 = extraout_ECX_02;
                          if (iVar5 != 0) {
                            FUN_00449320(&local_b0);
                            ShellExecuteW((HWND)0x0,L"open",local_b0,(LPCWSTR)0x0,(LPCWSTR)0x0,1);
                            FUN_00408780();
                            uVar7 = extraout_ECX_03;
                          }
                        }
                      }
                      if (iVar6 != *(int *)(param_1 + 0xe17a8)) {
                        FUN_0042fe10();
                        uVar7 = extraout_ECX_04;
                      }
                      bVar2 = _Dst[9];
                      uVar4 = (uint)bVar2;
                      *(uint *)(param_1 + 0xd6ed4) = uVar4;
                      if (uVar4 == 4) {
                        uVar4 = 0x3104;
                        if (DAT_006659d8 != 0x3104) goto LAB_00438139;
                      }
                      else if (uVar4 == 9) {
                        uVar4 = 0x3809;
                        if (DAT_006659d8 != 0x3809) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x20) {
                        uVar4 = 0x3220;
                        if (DAT_006659d8 != 0x3220) goto LAB_00438139;
                      }
                      else if (uVar4 == 6) {
                        uVar4 = 0x205;
                        if (DAT_006659d8 != 0x205) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x11) {
                        uVar4 = 0x3311;
                        if (DAT_006659d8 != 0x3311) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x25) {
                        uVar4 = 0x3325;
                        if (DAT_006659d8 != 0x3325) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x27) {
                        uVar4 = 0x3327;
                        if (DAT_006659d8 != 0x3327) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x12) {
                        uVar4 = 0x3212;
                        if (DAT_006659d8 != 0x3212) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x35) {
                        uVar4 = 0x3335;
                        if (DAT_006659d8 != 0x3335) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x60) {
                        uVar4 = 0x3360;
                        if (DAT_006659d8 != 0x3360) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x89) {
                        uVar4 = 0x3389;
                        if (DAT_006659d8 != 0x3389) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x95) {
                        uVar4 = 0x3395;
                        if (DAT_006659d8 != 0x3395) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x50) {
                        uVar4 = 0x3950;
                        if (DAT_006659d8 != 0x3950) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x70) {
                        if (DAT_006659d8 != bVar2) goto LAB_00438139;
                      }
                      else if (uVar4 == 0x99) {
                        uVar4 = 0x3399;
                        if (DAT_006659d8 != 0x3399) goto LAB_00438139;
                      }
                      else if (uVar4 != 0) {
                        if (uVar4 == 4) {
                          uVar4 = 0x3104;
LAB_00438139:
                          _DAT_006659d8 = CONCAT22(DAT_006659d8_2,(short)uVar4);
                        }
                        else {
                          if (uVar4 == 9) {
                            uVar4 = 0x3809;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x20) {
                            uVar4 = 0x3220;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 6) {
                            uVar4 = 0x205;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x11) {
                            uVar4 = 0x3311;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x25) {
                            uVar4 = 0x3325;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x27) {
                            uVar4 = 0x3327;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x12) {
                            uVar4 = 0x3212;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x35) {
                            uVar4 = 0x3335;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x60) {
                            uVar4 = 0x3360;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x89) {
                            uVar4 = 0x3389;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x95) {
                            uVar4 = 0x3395;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x50) {
                            uVar4 = 0x3950;
                            goto LAB_00438139;
                          }
                          if (uVar4 == 0x70) goto LAB_00438139;
                          if (uVar4 == 0x99) {
                            uVar4 = 0x3399;
                            goto LAB_00438139;
                          }
                        }
                        FUN_004469e0(uVar7);
                        uVar7 = ~_DAT_006659d8;
                        *(short *)(param_1 + 0xe177c) = (short)uVar7;
                        FUN_00446aa0(uVar7);
                        FUN_0042fd20();
                        FUN_00446c00();
                        do {
                          FUN_004486c0();
                        } while (extraout_ECX_05 + 0x3ec < 0x9c2c14);
                        FUN_00433340();
                        FUN_004089f0();
                        (**(code **)(*DAT_00665990 + 0x24))(DAT_00665970 != 0);
                        uVar7 = 0;
                        do {
                          iVar6 = FUN_004816f0(uVar7 + 0xce4);
                          if (iVar6 != 0) {
                            FUN_00486530(*(undefined4 *)(param_1 + 0xe1780));
                          }
                          uVar7 = uVar7 + 1;
                        } while (uVar7 < 8);
                        FUN_0042fe10();
                        InvalidateRect(*(HWND *)(param_1 + 0x20),(RECT *)0x0,1);
                      }
                      if (local_98 != 0) {
                        *(undefined4 *)(param_1 + 0xe1770) = 1;
                        PostMessageW(*(HWND *)(param_1 + 0x20),0x42b,1,0);
                        FUN_0042fe10();
                        FUN_00439600();
                      }
                      hFile = local_a4;
                      goto LAB_0043821b;
                    }
                  }
                  if (((*(int *)(param_1 + 0x1fc) == 0) && (*(int *)(param_1 + 0x200) == 0)) &&
                     (*(int *)(param_1 + 0xe16e4) == 0)) {
                    *(undefined1 *)(param_1 + 0xe178c) = 0;
                    *(undefined4 *)(param_1 + 0xe1788) = 0;
                  }
                }
              }
              else {
                *(int *)(param_1 + 0xe17b8) = *(int *)(param_1 + 0xe17b8) + -1;
                *_Dst = -1;
              }
            }
LAB_0043821b:
            iVar6 = local_90;
          } while (*(int *)(param_1 + 600) != 0);
          FID_conflict__free(_Dst);
          if (6 < DeviceInterfaceDetailData->cbSize) goto LAB_004382d2;
          HidD_FreePreparsedData(local_a8);
          SetupDiDestroyDeviceInfoList(local_9c);
          FID_conflict__free(DeviceInterfaceDetailData);
          hFile = local_a4;
        }
        else {
          HidD_FreePreparsedData(local_a8);
          SetupDiDestroyDeviceInfoList(local_9c);
          FID_conflict__free(DeviceInterfaceDetailData);
        }
        CloseHandle(hFile);
        goto LAB_004382d2;
      }
    }
    SetupDiDestroyDeviceInfoList(local_9c);
    FID_conflict__free(DeviceInterfaceDetailData);
  }
LAB_004382d2:
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_20 + 0x1c));
  return;
}


// ===== D0 FUN_004371c0 @ 004371c0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_004371c0(int param_1)

{
  char cVar1;
  byte bVar2;
  HDEVINFO DeviceInfoSet;
  BOOL BVar3;
  PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData;
  HANDLE hFile;
  char *_Dst;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint extraout_ECX;
  undefined4 extraout_ECX_00;
  uint extraout_ECX_01;
  uint extraout_ECX_02;
  uint extraout_ECX_03;
  uint extraout_ECX_04;
  int extraout_ECX_05;
  undefined4 *puVar8;
  undefined4 uVar9;
  DWORD local_b4;
  int local_b0;
  LPCWSTR local_ac;
  int local_a8;
  undefined4 local_a4;
  HANDLE local_a0;
  DWORD local_9c;
  HDEVINFO local_98;
  int local_94;
  undefined1 local_90 [4];
  undefined1 local_8c [4];
  ushort local_88;
  _SP_DEVICE_INTERFACE_DATA local_4c;
  GUID local_30;
  undefined1 local_20 [4];
  short local_1c;
  short local_1a;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d9d8b;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_20 + 0x1c);
  ExceptionList = &local_10;
  HidD_GetHidGuid(&local_30,local_14);
  DeviceInfoSet = SetupDiGetClassDevsW(&local_30,(PCWSTR)0x0,(HWND)0x0,0x12);
  local_4c.cbSize = 0x1c;
  local_98 = DeviceInfoSet;
  BVar3 = SetupDiEnumDeviceInterfaces
                    (DeviceInfoSet,(PSP_DEVINFO_DATA)0x0,&local_30,*(DWORD *)(param_1 + 0x218),
                     &local_4c);
  if (BVar3 == 0) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
  }
  else {
    SetupDiGetDeviceInterfaceDetailW
              (DeviceInfoSet,&local_4c,(PSP_DEVICE_INTERFACE_DETAIL_DATA_W)0x0,0,&local_9c,
               (PSP_DEVINFO_DATA)0x0);
    DeviceInterfaceDetailData = (PSP_DEVICE_INTERFACE_DETAIL_DATA_W)FUN_005be5f2(local_9c);
    DeviceInterfaceDetailData->cbSize = 6;
    BVar3 = SetupDiGetDeviceInterfaceDetailW
                      (local_98,&local_4c,DeviceInterfaceDetailData,local_9c,&local_9c,
                       (PSP_DEVINFO_DATA)0x0);
    if ((BVar3 == 0) ||
       (hFile = CreateFileW(DeviceInterfaceDetailData->DevicePath,0xc0000000,3,
                            (LPSECURITY_ATTRIBUTES)0x0,3,0,(HANDLE)0x0), local_a0 = hFile,
       hFile == (HANDLE)0xffffffff)) {
      SetupDiDestroyDeviceInfoList(local_98);
      FID_conflict__free(DeviceInterfaceDetailData);
    }
    else {
      HidD_GetAttributes(hFile,local_20);
      HidD_GetPreparsedData(hFile,&local_a4);
      HidP_GetCaps(local_a4,local_8c);
      if ((local_1c == 0x4f3) && (local_1a == 0x26d)) {
        local_b4 = 0;
        _Dst = (char *)FUN_00489947(local_88);
        _memset(_Dst,0xff,(uint)local_88);
        *_Dst = '\x04';
        *(undefined4 *)(param_1 + 0x25c) = 1;
        iVar6 = 1;
        do {
          if (iVar6 == 0) break;
          local_b0 = ReadFile(hFile,_Dst,(uint)local_88,&local_b4,(LPOVERLAPPED)0x0);
          if (local_b0 != 0) {
            if (*(int *)(param_1 + 0xe17b8) == 0) {
              if ((*_Dst == '\x04') && (*(int *)(param_1 + 0xe16e4) == 0)) {
                local_94 = 0;
                local_a8 = FUN_00446c00();
                bVar2 = _Dst[2];
                uVar7 = (uint)bVar2;
                if (*(uint *)(param_1 + 0xd6ed0) != uVar7) {
                  *(uint *)(param_1 + 0xd6ed0) = uVar7;
                  uVar7 = local_a8 * 0x3ec;
                  local_94 = 1;
                  (&DAT_009c1c3e)[uVar7] = bVar2;
                }
                *(char *)(param_1 + 0xe178c) = _Dst[4];
                if (_Dst[5] == '\x01') {
                  *(undefined4 *)(param_1 + 0xe1788) = 1;
                }
                else if (_Dst[5] == '\x02') {
                  *(undefined4 *)(param_1 + 0xe1788) = 2;
                  *(undefined1 *)(param_1 + 0xe178c) = 100;
                }
                else {
                  *(undefined4 *)(param_1 + 0xe1788) = 0;
                }
                iVar6 = *(int *)(param_1 + 0xe17a8);
                local_a8 = local_a8 * 0x3ec;
                *(uint *)(param_1 + 0xe17a8) = (_Dst[8] == '1') + 0x30;
                cVar1 = _Dst[3];
                if (cVar1 == '\b') {
                  bVar2 = 0;
                }
                else if (cVar1 == '\x04') {
                  bVar2 = 1;
                }
                else if (cVar1 == '\x02') {
                  bVar2 = 2;
                }
                else if (cVar1 == '\x01') {
                  bVar2 = 3;
                }
                else if (cVar1 == '\x11') {
                  bVar2 = 4;
                }
                else {
                  bVar2 = (cVar1 != '\x12') + 5;
                }
                if ((&DAT_009c19e8)[local_a8] != bVar2) {
                  (&DAT_009c19e8)[local_a8] = bVar2;
                  *(undefined2 *)(&DAT_009c19e9 + local_a8) = 0;
                  FUN_0043eea0(&DAT_009c43fc + bVar2);
                  FUN_0043daf0(uVar7);
                  local_94 = 1;
                  uVar7 = extraout_ECX;
                }
                iVar5 = local_a8;
                cVar1 = _Dst[6];
                if ((&DAT_009c19f4)[local_a8] != cVar1) {
                  FUN_0043e630();
                  local_8 = 0;
                  if (cVar1 == '\x02') {
                    puVar8 = (undefined4 *)&DAT_009c2dac;
                  }
                  else if (cVar1 == '\x03') {
                    puVar8 = (undefined4 *)&DAT_009c2db0;
                  }
                  else if (cVar1 == '\x04') {
                    puVar8 = (undefined4 *)&DAT_009c2db4;
                  }
                  else {
                    puVar8 = &DAT_009c2dcc;
                  }
                  FUN_0043ed70(puVar8);
                  (&DAT_009c19f4)[iVar5] = cVar1;
                  *(undefined2 *)(&DAT_009c19f5 + iVar5) = 0;
                  uVar9 = extraout_ECX_00;
                  FUN_0043eea0(local_90);
                  FUN_004498b0(uVar9);
                  local_94 = 1;
                  local_8 = 0xffffffff;
                  FUN_00408780();
                  uVar7 = extraout_ECX_01;
                }
                if (_Dst[7] == 0) {
                  *(undefined4 *)(param_1 + 0xe17b4) = 0;
                }
                else {
                  uVar4 = (uint)(byte)_Dst[7];
                  if (uVar4 != *(uint *)(param_1 + 0xe17b4)) {
                    *(uint *)(param_1 + 0xe17b4) = uVar4;
                    iVar5 = FUN_004496c0(uVar4 - 1);
                    uVar7 = extraout_ECX_02;
                    if (iVar5 != 0) {
                      FUN_00449320(&local_ac);
                      ShellExecuteW((HWND)0x0,L"open",local_ac,(LPCWSTR)0x0,(LPCWSTR)0x0,1);
                      FUN_00408780();
                      uVar7 = extraout_ECX_03;
                    }
                  }
                }
                if (iVar6 != *(int *)(param_1 + 0xe17a8)) {
                  FUN_0042fe10();
                  uVar7 = extraout_ECX_04;
                }
                bVar2 = _Dst[9];
                uVar4 = (uint)bVar2;
                *(uint *)(param_1 + 0xd6ed4) = uVar4;
                if (uVar4 == 4) {
                  uVar4 = 0x3104;
                  if (DAT_006659d8 != 0x3104) goto LAB_00437879;
                }
                else if (uVar4 == 9) {
                  uVar4 = 0x3809;
                  if (DAT_006659d8 != 0x3809) goto LAB_00437879;
                }
                else if (uVar4 == 0x20) {
                  uVar4 = 0x3220;
                  if (DAT_006659d8 != 0x3220) goto LAB_00437879;
                }
                else if (uVar4 == 6) {
                  uVar4 = 0x205;
                  if (DAT_006659d8 != 0x205) goto LAB_00437879;
                }
                else if (uVar4 == 0x11) {
                  uVar4 = 0x3311;
                  if (DAT_006659d8 != 0x3311) goto LAB_00437879;
                }
                else if (uVar4 == 0x25) {
                  uVar4 = 0x3325;
                  if (DAT_006659d8 != 0x3325) goto LAB_00437879;
                }
                else if (uVar4 == 0x27) {
                  uVar4 = 0x3327;
                  if (DAT_006659d8 != 0x3327) goto LAB_00437879;
                }
                else if (uVar4 == 0x12) {
                  uVar4 = 0x3212;
                  if (DAT_006659d8 != 0x3212) goto LAB_00437879;
                }
                else if (uVar4 == 0x35) {
                  uVar4 = 0x3335;
                  if (DAT_006659d8 != 0x3335) goto LAB_00437879;
                }
                else if (uVar4 == 0x60) {
                  uVar4 = 0x3360;
                  if (DAT_006659d8 != 0x3360) goto LAB_00437879;
                }
                else if (uVar4 == 0x89) {
                  uVar4 = 0x3389;
                  if (DAT_006659d8 != 0x3389) goto LAB_00437879;
                }
                else if (uVar4 == 0x95) {
                  uVar4 = 0x3395;
                  if (DAT_006659d8 != 0x3395) goto LAB_00437879;
                }
                else if (uVar4 == 0x50) {
                  uVar4 = 0x3950;
                  if (DAT_006659d8 != 0x3950) goto LAB_00437879;
                }
                else if (uVar4 == 0x70) {
                  if (DAT_006659d8 != bVar2) goto LAB_00437879;
                }
                else if (uVar4 == 0x99) {
                  uVar4 = 0x3399;
                  if (DAT_006659d8 != 0x3399) goto LAB_00437879;
                }
                else if (uVar4 != 0) {
                  if (uVar4 == 4) {
                    uVar4 = 0x3104;
LAB_00437879:
                    _DAT_006659d8 = CONCAT22(DAT_006659d8_2,(short)uVar4);
                  }
                  else {
                    if (uVar4 == 9) {
                      uVar4 = 0x3809;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x20) {
                      uVar4 = 0x3220;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 6) {
                      uVar4 = 0x205;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x11) {
                      uVar4 = 0x3311;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x25) {
                      uVar4 = 0x3325;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x27) {
                      uVar4 = 0x3327;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x12) {
                      uVar4 = 0x3212;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x35) {
                      uVar4 = 0x3335;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x60) {
                      uVar4 = 0x3360;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x89) {
                      uVar4 = 0x3389;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x95) {
                      uVar4 = 0x3395;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x50) {
                      uVar4 = 0x3950;
                      goto LAB_00437879;
                    }
                    if (uVar4 == 0x70) goto LAB_00437879;
                    if (uVar4 == 0x99) {
                      uVar4 = 0x3399;
                      goto LAB_00437879;
                    }
                  }
                  FUN_004469e0(uVar7);
                  uVar7 = ~_DAT_006659d8;
                  *(short *)(param_1 + 0xe177c) = (short)uVar7;
                  FUN_00446aa0(uVar7);
                  FUN_0042fd20();
                  FUN_00446c00();
                  do {
                    FUN_004486c0();
                  } while (extraout_ECX_05 + 0x3ec < 0x9c2c14);
                  FUN_00433340();
                  FUN_004089f0();
                  (**(code **)(*DAT_00665990 + 0x24))(DAT_00665970 != 0);
                  uVar7 = 0;
                  do {
                    iVar6 = FUN_004816f0(uVar7 + 0xce4);
                    if (iVar6 != 0) {
                      FUN_00486530(*(undefined4 *)(param_1 + 0xe1780));
                    }
                    uVar7 = uVar7 + 1;
                  } while (uVar7 < 8);
                  FUN_0042fe10();
                  InvalidateRect(*(HWND *)(param_1 + 0x20),(RECT *)0x0,1);
                }
                if (local_94 != 0) {
                  *(undefined4 *)(param_1 + 0xe1770) = 1;
                  PostMessageW(*(HWND *)(param_1 + 0x20),0x42b,1,0);
                  FUN_0042fe10();
                  FUN_00439600();
                }
                hFile = local_a0;
              }
            }
            else {
              *(int *)(param_1 + 0xe17b8) = *(int *)(param_1 + 0xe17b8) + -1;
              *_Dst = -1;
            }
          }
          iVar6 = local_b0;
        } while (*(int *)(param_1 + 0x25c) != 0);
        FID_conflict__free(_Dst);
        if (6 < DeviceInterfaceDetailData->cbSize) goto LAB_004379cd;
        HidD_FreePreparsedData(local_a4);
        SetupDiDestroyDeviceInfoList(local_98);
        FID_conflict__free(DeviceInterfaceDetailData);
        hFile = local_a0;
      }
      else {
        HidD_FreePreparsedData(local_a4);
        SetupDiDestroyDeviceInfoList(local_98);
        FID_conflict__free(DeviceInterfaceDetailData);
      }
      CloseHandle(hFile);
    }
  }
LAB_004379cd:
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_20 + 0x1c));
  return;
}


// ===== D0 common_ftell_translated_utf8_nolock @ 005c09c3

/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */
/* Library Function - Single Match
    __int64 __cdecl common_ftell_translated_utf8_nolock(class __crt_stdio_stream,__int64)
   
   Library: Visual Studio 2015 Release */

__int64 __cdecl common_ftell_translated_utf8_nolock(FILE *param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  BOOL BVar3;
  byte *pbVar4;
  int iVar5;
  int iVar6;
  int unaff_EDI;
  int iVar7;
  bool bVar8;
  longlong lVar9;
  longlong lVar10;
  __int64 _Var11;
  uint local_1014;
  uint local_1010;
  undefined4 local_100c;
  byte local_1008 [4096];
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_1008 + 0x1004);
  uVar1 = __fileno(param_1);
  if (param_1->_base != (char *)0x0) {
    iVar2 = (int)param_1->_ptr - param_1->_cnt;
    lVar9 = __alldiv(iVar2,iVar2 >> 0x1f,2,0);
    iVar5 = (int)((ulonglong)lVar9 >> 0x20);
    local_100c = (uint)lVar9;
    iVar7 = (uVar1 & 0x3f) * 0x30;
    lVar10 = __lseeki64(uVar1,(ulonglong)*(uint *)((&DAT_00665408)[(int)uVar1 >> 6] + 0x24 + iVar7),
                        unaff_EDI);
    iVar6 = (int)((ulonglong)lVar10 >> 0x20);
    local_1010 = (uint)lVar10;
    iVar2 = (&DAT_00665408)[(int)uVar1 >> 6];
    if (((local_1010 == *(uint *)(iVar2 + 0x20 + iVar7)) &&
        (iVar6 == *(int *)(iVar2 + 0x24 + iVar7))) &&
       (BVar3 = ReadFile(*(HANDLE *)(iVar2 + 0x18 + iVar7),local_1008,0x1000,&local_1014,
                         (LPOVERLAPPED)0x0), BVar3 != 0)) {
      lVar10 = __lseeki64(uVar1,(ulonglong)param_3,unaff_EDI);
      if ((((int)((ulonglong)lVar10 >> 0x20) != 0 && -1 < lVar10) || (-1 < lVar10)) &&
         ((lVar9 < 0 || ((lVar9 < 0x100000000 && (local_100c <= local_1014)))))) {
        iVar2 = 0;
        pbVar4 = local_1008;
        uVar1 = 0;
        if ((local_100c != 0) || (iVar5 != 0)) {
          do {
            if (local_1008 + local_1014 <= pbVar4) break;
            if (*pbVar4 == 0xd) {
              if (pbVar4 < local_1008 + (local_1014 - 1)) {
                if (pbVar4[1] == 10) {
                  pbVar4 = pbVar4 + 1;
                }
              }
            }
            else {
              pbVar4 = pbVar4 + (char)(&DAT_0065a2e0)[*pbVar4];
            }
            bVar8 = 0xfffffffe < uVar1;
            uVar1 = uVar1 + 1;
            iVar2 = iVar2 + (uint)bVar8;
            pbVar4 = pbVar4 + 1;
          } while ((uVar1 != local_100c) || (iVar2 != iVar5));
        }
        param_3 = ((int)pbVar4 - (int)local_1008 >> 0x1f) + iVar6 +
                  (uint)CARRY4((int)pbVar4 - (int)local_1008,local_1010);
        goto LAB_005c0b4f;
      }
    }
    param_3 = 0xffffffff;
  }
LAB_005c0b4f:
  _Var11 = __security_check_cookie(local_8 ^ (uint)(local_1008 + 0x1004),param_3);
  return _Var11;
}


// ===== D0 FUN_00435fd0 @ 00435fd0

void __thiscall FUN_00435fd0(int param_1,DWORD param_2)

{
  int *piVar1;
  HDEVINFO DeviceInfoSet;
  BOOL BVar2;
  HANDLE hObject;
  int iVar3;
  WCHAR *lpFileName;
  int local_a4;
  undefined4 local_9c;
  DWORD local_98;
  PSP_DEVICE_INTERFACE_DETAIL_DATA_W local_94;
  undefined1 local_90 [2];
  short local_8e;
  short local_8c;
  _SP_DEVICE_INTERFACE_DATA local_50;
  GUID local_34;
  undefined1 local_24 [4];
  short local_20;
  short local_1e;
  undefined2 local_1c;
  uint local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d9d4b;
  local_10 = ExceptionList;
  local_18 = DAT_00659ffc ^ (uint)(local_24 + 0x20);
  ExceptionList = &local_10;
  HidD_GetHidGuid(&local_34,local_18);
  DeviceInfoSet = SetupDiGetClassDevsW(&local_34,(PCWSTR)0x0,(HWND)0x0,0x12);
  local_50.cbSize = 0x1c;
  BVar2 = SetupDiEnumDeviceInterfaces
                    (DeviceInfoSet,(PSP_DEVINFO_DATA)0x0,&local_34,param_2,&local_50);
  if (BVar2 == 0) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
    goto LAB_004362b2;
  }
  SetupDiGetDeviceInterfaceDetailW
            (DeviceInfoSet,&local_50,(PSP_DEVICE_INTERFACE_DETAIL_DATA_W)0x0,0,&local_98,
             (PSP_DEVINFO_DATA)0x0);
  local_94 = (PSP_DEVICE_INTERFACE_DETAIL_DATA_W)FUN_005be5f2(local_98);
  local_94->cbSize = 6;
  BVar2 = SetupDiGetDeviceInterfaceDetailW
                    (DeviceInfoSet,&local_50,local_94,local_98,&local_98,(PSP_DEVINFO_DATA)0x0);
  if (BVar2 == 0) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
    FID_conflict__free(local_94);
    goto LAB_004362b2;
  }
  lpFileName = local_94->DevicePath;
  hObject = CreateFileW(lpFileName,0xc0000000,3,(LPSECURITY_ATTRIBUTES)0x0,3,0,(HANDLE)0x0);
  if (hObject == (HANDLE)0xffffffff) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
    FID_conflict__free(local_94);
    goto LAB_004362b2;
  }
  HidD_GetAttributes(hObject,local_24);
  HidD_GetPreparsedData(hObject,&local_9c);
  HidP_GetCaps(local_9c,local_90);
  FUN_0043e990(lpFileName);
  local_8 = 0;
  iVar3 = FUN_0043d520(*(undefined4 *)(param_1 + 0xe17c0),0);
  if ((-1 < iVar3) && (local_20 == 0x4f3)) {
    if (local_1e == 0x26e) {
      if (local_8c != 0x20) {
        if (local_8e == 10) {
          *(undefined4 *)(param_1 + 0x1fc) = 1;
          *(DWORD *)(param_1 + 0x238) = param_2;
          FUN_0043e940(lpFileName);
          DAT_00665960._0_2_ = local_1c;
        }
        goto LAB_00436260;
      }
      *(DWORD *)(param_1 + 0x230) = param_2;
    }
    else if (local_1e == 0x26f) {
      if (local_8c == 0x20) {
        *(DWORD *)(param_1 + 0x224) = param_2;
      }
      else {
        if (local_8e != 10) goto LAB_00436260;
        *(undefined4 *)(param_1 + 0x1f8) = 1;
        *(DWORD *)(param_1 + 0x22c) = param_2;
      }
    }
    else {
      if (local_1e != 0x26d) goto LAB_00436260;
      if (local_8c == 0x20) {
        *(DWORD *)(param_1 + 0x218) = param_2;
      }
      else {
        if (local_8e != 10) goto LAB_00436260;
        *(undefined4 *)(param_1 + 0x200) = 1;
        *(DWORD *)(param_1 + 0x220) = param_2;
      }
    }
    FUN_0043e940(lpFileName);
  }
LAB_00436260:
  HidD_FreePreparsedData(local_9c);
  SetupDiDestroyDeviceInfoList(DeviceInfoSet);
  FID_conflict__free(local_94);
  CloseHandle(hObject);
  local_8 = 0xffffffff;
  LOCK();
  piVar1 = (int *)(local_a4 + -4);
  iVar3 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar3 + -1 < 1) {
    (**(code **)(**(int **)(local_a4 + -0x10) + 4))((undefined4 *)(local_a4 + -0x10));
  }
LAB_004362b2:
  ExceptionList = local_10;
  __security_check_cookie(local_18 ^ (uint)(local_24 + 0x20));
  return;
}


// ===== D0 FUN_004362e0 @ 004362e0

void __fastcall FUN_004362e0(int param_1)

{
  HDEVINFO DeviceInfoSet;
  BOOL BVar1;
  PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData;
  undefined4 local_8c;
  DWORD local_88;
  undefined1 local_84 [68];
  _SP_DEVICE_INTERFACE_DATA local_40;
  GUID local_24;
  undefined1 local_14 [4];
  short local_10;
  short local_e;
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_14 + 0x10);
  HidD_GetHidGuid(&local_24);
  DeviceInfoSet = SetupDiGetClassDevsW(&local_24,(PCWSTR)0x0,(HWND)0x0,0x12);
  local_40.cbSize = 0x1c;
  BVar1 = SetupDiEnumDeviceInterfaces
                    (DeviceInfoSet,(PSP_DEVINFO_DATA)0x0,&local_24,*(DWORD *)(param_1 + 0x238),
                     &local_40);
  if (BVar1 == 0) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
    __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
    return;
  }
  SetupDiGetDeviceInterfaceDetailW
            (DeviceInfoSet,&local_40,(PSP_DEVICE_INTERFACE_DETAIL_DATA_W)0x0,0,&local_88,
             (PSP_DEVINFO_DATA)0x0);
  DeviceInterfaceDetailData = (PSP_DEVICE_INTERFACE_DETAIL_DATA_W)FUN_005be5f2(local_88);
  DeviceInterfaceDetailData->cbSize = 6;
  BVar1 = SetupDiGetDeviceInterfaceDetailW
                    (DeviceInfoSet,&local_40,DeviceInterfaceDetailData,local_88,&local_88,
                     (PSP_DEVINFO_DATA)0x0);
  if (BVar1 != 0) {
    if (DAT_00665958 != (HANDLE)0x0) {
      CloseHandle(DAT_00665958);
      DAT_00665958 = (HANDLE)0x0;
    }
    DAT_00665958 = CreateFileW(DeviceInterfaceDetailData->DevicePath,0xc0000000,3,
                               (LPSECURITY_ATTRIBUTES)0x0,3,0,(HANDLE)0x0);
    if (DAT_00665958 != (HANDLE)0xffffffff) {
      HidD_GetAttributes(DAT_00665958,local_14);
      HidD_GetPreparsedData(DAT_00665958,&local_8c);
      HidP_GetCaps(local_8c,local_84);
      if ((local_10 != 0x4f3) || (local_e != 0x26e)) {
        HidD_FreePreparsedData(local_8c);
        SetupDiDestroyDeviceInfoList(DeviceInfoSet);
        FID_conflict__free(DeviceInterfaceDetailData);
        CloseHandle(DAT_00665958);
        DAT_00665958 = (HANDLE)0x0;
        __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
        return;
      }
      HidD_FreePreparsedData(local_8c);
    }
  }
  SetupDiDestroyDeviceInfoList(DeviceInfoSet);
  FID_conflict__free(DeviceInterfaceDetailData);
  __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
  return;
}


// ===== D0 FUN_00436490 @ 00436490

void __fastcall FUN_00436490(int param_1)

{
  HDEVINFO DeviceInfoSet;
  BOOL BVar1;
  PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData;
  HANDLE pvVar2;
  undefined4 local_8c;
  DWORD local_88;
  undefined1 local_84 [68];
  _SP_DEVICE_INTERFACE_DATA local_40;
  GUID local_24;
  undefined1 local_14 [4];
  short local_10;
  short local_e;
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_14 + 0x10);
  HidD_GetHidGuid(&local_24);
  DeviceInfoSet = SetupDiGetClassDevsW(&local_24,(PCWSTR)0x0,(HWND)0x0,0x12);
  local_40.cbSize = 0x1c;
  BVar1 = SetupDiEnumDeviceInterfaces
                    (DeviceInfoSet,(PSP_DEVINFO_DATA)0x0,&local_24,*(DWORD *)(param_1 + 0x22c),
                     &local_40);
  if (BVar1 == 0) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
    __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
    return;
  }
  SetupDiGetDeviceInterfaceDetailW
            (DeviceInfoSet,&local_40,(PSP_DEVICE_INTERFACE_DETAIL_DATA_W)0x0,0,&local_88,
             (PSP_DEVINFO_DATA)0x0);
  DeviceInterfaceDetailData = (PSP_DEVICE_INTERFACE_DETAIL_DATA_W)FUN_005be5f2(local_88);
  DeviceInterfaceDetailData->cbSize = 6;
  BVar1 = SetupDiGetDeviceInterfaceDetailW
                    (DeviceInfoSet,&local_40,DeviceInterfaceDetailData,local_88,&local_88,
                     (PSP_DEVINFO_DATA)0x0);
  if (BVar1 != 0) {
    if (*(HANDLE *)(param_1 + 0x240) != (HANDLE)0x0) {
      CloseHandle(*(HANDLE *)(param_1 + 0x240));
      *(undefined4 *)(param_1 + 0x240) = 0;
    }
    pvVar2 = CreateFileW(DeviceInterfaceDetailData->DevicePath,0xc0000000,3,
                         (LPSECURITY_ATTRIBUTES)0x0,3,0,(HANDLE)0x0);
    *(HANDLE *)(param_1 + 0x240) = pvVar2;
    if (pvVar2 != (HANDLE)0xffffffff) {
      HidD_GetAttributes(pvVar2,local_14);
      HidD_GetPreparsedData(*(undefined4 *)(param_1 + 0x240),&local_8c);
      HidP_GetCaps(local_8c,local_84);
      if ((local_10 != 0x4f3) || (local_e != 0x26f)) {
        HidD_FreePreparsedData(local_8c);
        SetupDiDestroyDeviceInfoList(DeviceInfoSet);
        FID_conflict__free(DeviceInterfaceDetailData);
        CloseHandle(*(HANDLE *)(param_1 + 0x240));
        *(undefined4 *)(param_1 + 0x240) = 0;
        __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
        return;
      }
      HidD_FreePreparsedData(local_8c);
    }
  }
  SetupDiDestroyDeviceInfoList(DeviceInfoSet);
  FID_conflict__free(DeviceInterfaceDetailData);
  __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
  return;
}


// ===== D0 FUN_00436650 @ 00436650

void __fastcall FUN_00436650(int param_1)

{
  HDEVINFO DeviceInfoSet;
  BOOL BVar1;
  PSP_DEVICE_INTERFACE_DETAIL_DATA_W DeviceInterfaceDetailData;
  HANDLE pvVar2;
  undefined4 local_8c;
  DWORD local_88;
  undefined1 local_84 [68];
  _SP_DEVICE_INTERFACE_DATA local_40;
  GUID local_24;
  undefined1 local_14 [4];
  short local_10;
  short local_e;
  undefined4 local_8;
  
  local_8 = DAT_00659ffc ^ (uint)(local_14 + 0x10);
  HidD_GetHidGuid(&local_24);
  DeviceInfoSet = SetupDiGetClassDevsW(&local_24,(PCWSTR)0x0,(HWND)0x0,0x12);
  local_40.cbSize = 0x1c;
  BVar1 = SetupDiEnumDeviceInterfaces
                    (DeviceInfoSet,(PSP_DEVINFO_DATA)0x0,&local_24,*(DWORD *)(param_1 + 0x220),
                     &local_40);
  if (BVar1 == 0) {
    SetupDiDestroyDeviceInfoList(DeviceInfoSet);
    __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
    return;
  }
  SetupDiGetDeviceInterfaceDetailW
            (DeviceInfoSet,&local_40,(PSP_DEVICE_INTERFACE_DETAIL_DATA_W)0x0,0,&local_88,
             (PSP_DEVINFO_DATA)0x0);
  DeviceInterfaceDetailData = (PSP_DEVICE_INTERFACE_DETAIL_DATA_W)FUN_005be5f2(local_88);
  DeviceInterfaceDetailData->cbSize = 6;
  BVar1 = SetupDiGetDeviceInterfaceDetailW
                    (DeviceInfoSet,&local_40,DeviceInterfaceDetailData,local_88,&local_88,
                     (PSP_DEVINFO_DATA)0x0);
  if (BVar1 != 0) {
    if (*(HANDLE *)(param_1 + 0x23c) != (HANDLE)0x0) {
      CloseHandle(*(HANDLE *)(param_1 + 0x23c));
      *(undefined4 *)(param_1 + 0x23c) = 0;
    }
    pvVar2 = CreateFileW(DeviceInterfaceDetailData->DevicePath,0xc0000000,3,
                         (LPSECURITY_ATTRIBUTES)0x0,3,0,(HANDLE)0x0);
    *(HANDLE *)(param_1 + 0x23c) = pvVar2;
    if (pvVar2 != (HANDLE)0xffffffff) {
      HidD_GetAttributes(pvVar2,local_14);
      HidD_GetPreparsedData(*(undefined4 *)(param_1 + 0x23c),&local_8c);
      HidP_GetCaps(local_8c,local_84);
      if ((local_10 != 0x4f3) || (local_e != 0x26d)) {
        HidD_FreePreparsedData(local_8c);
        SetupDiDestroyDeviceInfoList(DeviceInfoSet);
        FID_conflict__free(DeviceInterfaceDetailData);
        CloseHandle(*(HANDLE *)(param_1 + 0x23c));
        *(undefined4 *)(param_1 + 0x23c) = 0;
        __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
        return;
      }
      HidD_FreePreparsedData(local_8c);
    }
  }
  SetupDiDestroyDeviceInfoList(DeviceInfoSet);
  FID_conflict__free(DeviceInterfaceDetailData);
  __security_check_cookie(local_8 ^ (uint)(local_14 + 0x10));
  return;
}


// ===== D1 FUN_00439600 @ 00439600

/* WARNING: Removing unreachable block (ram,0x0043996b) */
/* WARNING: Removing unreachable block (ram,0x004399bb) */

void __fastcall FUN_00439600(int param_1)

{
  int *piVar1;
  char *_Dst;
  int iVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  char cVar5;
  byte bVar6;
  undefined4 uVar7;
  undefined1 uVar8;
  undefined4 *puVar9;
  long lVar10;
  int iVar11;
  int iVar12;
  undefined1 *puVar13;
  int iVar14;
  
  _memset((void *)(param_1 + 0xd7ae0),0xff,0x400);
  puVar9 = (undefined4 *)FUN_0043ee30(DAT_009c181c + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar14 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar14 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  iVar14 = lVar10 * 0x3ec;
  *(undefined *)(param_1 + 0xd7ae2) = (&DAT_009c1938)[iVar14];
  *(undefined *)(param_1 + 0xd7ae3) = (&DAT_009c1939)[iVar14];
  *(undefined *)(param_1 + 0xd7ae4) = (&DAT_009c193a)[iVar14];
  *(undefined *)(param_1 + 0xd7ae5) = (&DAT_009c194c)[iVar14];
  *(undefined *)(param_1 + 0xd7ae6) = (&DAT_009c194d)[iVar14];
  *(undefined *)(param_1 + 0xd7ae7) = (&DAT_009c194e)[iVar14];
  *(undefined *)(param_1 + 0xd7ae8) = (&DAT_009c1960)[iVar14];
  *(undefined *)(param_1 + 0xd7ae9) = (&DAT_009c1961)[iVar14];
  *(undefined *)(param_1 + 0xd7aea) = (&DAT_009c1962)[iVar14];
  *(undefined *)(param_1 + 0xd7aeb) = (&DAT_009c1974)[iVar14];
  *(undefined *)(param_1 + 0xd7aec) = (&DAT_009c1975)[iVar14];
  *(undefined *)(param_1 + 0xd7aed) = (&DAT_009c1976)[iVar14];
  *(undefined *)(param_1 + 0xd7aee) = (&DAT_009c1988)[iVar14];
  *(undefined *)(param_1 + 0xd7aef) = (&DAT_009c1989)[iVar14];
  *(undefined *)(param_1 + 0xd7af0) = (&DAT_009c198a)[iVar14];
  *(undefined *)(param_1 + 0xd7af1) = (&DAT_009c199c)[iVar14];
  *(undefined *)(param_1 + 0xd7af2) = (&DAT_009c199d)[iVar14];
  *(undefined *)(param_1 + 0xd7af3) = (&DAT_009c199e)[iVar14];
  *(undefined *)(param_1 + 0xd7af4) = (&DAT_009c19b0)[iVar14];
  *(undefined *)(param_1 + 0xd7af5) = (&DAT_009c19b1)[iVar14];
  uVar8 = *(undefined1 *)(param_1 + 0xd7aee);
  uVar3 = *(undefined1 *)(param_1 + 0xd7aef);
  *(undefined *)(param_1 + 0xd7af6) = (&DAT_009c19b2)[iVar14];
  uVar4 = *(undefined1 *)(param_1 + 0xd7af0);
  *(undefined *)(param_1 + 0xd7af7) = (&DAT_009c19c4)[iVar14];
  *(undefined *)(param_1 + 0xd7af8) = (&DAT_009c19c5)[iVar14];
  *(undefined *)(param_1 + 0xd7af9) = (&DAT_009c19c6)[iVar14];
  *(undefined *)(param_1 + 0xd7afa) = (&DAT_009c19d8)[iVar14];
  *(undefined *)(param_1 + 0xd7afb) = (&DAT_009c19d9)[iVar14];
  *(undefined *)(param_1 + 0xd7afc) = (&DAT_009c19da)[iVar14];
  *(undefined1 *)(param_1 + 0xd7aee) = *(undefined1 *)(param_1 + 0xd7aeb);
  *(undefined1 *)(param_1 + 0xd7aef) = *(undefined1 *)(param_1 + 0xd7aec);
  *(undefined1 *)(param_1 + 0xd7af0) = *(undefined1 *)(param_1 + 0xd7aed);
  *(undefined1 *)(param_1 + 0xd7aeb) = uVar8;
  *(undefined1 *)(param_1 + 0xd7aec) = uVar3;
  *(undefined1 *)(param_1 + 0xd7aed) = uVar4;
  cVar5 = (&DAT_009c19e8)[iVar14];
  if (cVar5 == '\0') {
    *(undefined1 *)(param_1 + 0xd9ae0) = 8;
  }
  else if (cVar5 == '\x01') {
    *(undefined1 *)(param_1 + 0xd9ae0) = 4;
  }
  else if (cVar5 == '\x02') {
    *(undefined1 *)(param_1 + 0xd9ae0) = 2;
  }
  else if (cVar5 == '\x03') {
    *(undefined1 *)(param_1 + 0xd9ae0) = 1;
  }
  else if (cVar5 == '\x04') {
    *(undefined1 *)(param_1 + 0xd9ae0) = 0x11;
  }
  else {
    *(char *)(param_1 + 0xd9ae0) = (cVar5 != '\x05') * '\x02' + '\x12';
  }
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c1904 + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar12 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar12 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  if (lVar10 == 1) {
    *(undefined1 *)(param_1 + 0xda2e0) = 1;
  }
  else {
    uVar8 = 7;
    if (lVar10 == 2) {
      uVar8 = 2;
    }
    *(undefined1 *)(param_1 + 0xda2e0) = uVar8;
  }
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c190c + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar12 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar12 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(char *)(param_1 + 0xdaae0) = (char)lVar10;
  _memset((undefined1 *)(param_1 + 0xd8ae0),0,0x400);
  puVar13 = (undefined1 *)(param_1 + 0xd8ae3);
  uVar8 = (&DAT_009c1c1c)[iVar14];
  *(undefined1 *)(param_1 + 0xd8ae0) = (&DAT_009c1c3e)[iVar14];
  *(undefined1 *)(param_1 + 0xd8ae1) = uVar8;
  iVar12 = 0;
  do {
    iVar11 = iVar12;
    if (7 < iVar12) {
      iVar11 = 0;
    }
    puVar13[-1] = (char)(&DAT_006659e0)[*(ushort *)(&DAT_009c1c1e + iVar11 * 2 + iVar14)];
    iVar11 = iVar12;
    if (7 < iVar12) {
      iVar11 = 0;
    }
    *puVar13 = *(undefined1 *)
                ((int)&DAT_006659e0 + (uint)*(ushort *)(&DAT_009c1c1e + iVar11 * 2 + iVar14) * 2 + 1
                );
    iVar11 = iVar12;
    if (7 < iVar12) {
      iVar11 = 0;
    }
    puVar13[0xf] = (char)(&DAT_006659e0)[*(ushort *)(&DAT_009c1c2e + iVar11 * 2 + iVar14)];
    iVar11 = iVar12;
    if (7 < iVar12) {
      iVar11 = 0;
    }
    iVar12 = iVar12 + 1;
    puVar13[0x10] =
         *(undefined1 *)
          ((int)&DAT_006659e0 + (uint)*(ushort *)(&DAT_009c1c2e + iVar11 * 2 + iVar14) * 2 + 1);
    puVar13 = puVar13 + 2;
  } while (iVar12 < 7);
  uVar7 = *(undefined4 *)(&DAT_009c1c40 + iVar14);
  *(char *)(param_1 + 0xd92e0) = (char)uVar7;
  *(char *)(param_1 + 0xd92e1) = (char)((uint)uVar7 >> 8);
  *(char *)(param_1 + 0xd92e2) = (char)((uint)uVar7 >> 0x10);
  uVar7 = *(undefined4 *)(&DAT_009c1c44 + iVar14);
  *(char *)(param_1 + 0xd92e3) = (char)uVar7;
  *(char *)(param_1 + 0xd92e4) = (char)((uint)uVar7 >> 8);
  *(char *)(param_1 + 0xd92e5) = (char)((uint)uVar7 >> 0x10);
  uVar7 = *(undefined4 *)(&DAT_009c1c48 + iVar14);
  *(char *)(param_1 + 0xd92e6) = (char)uVar7;
  *(char *)(param_1 + 0xd92e7) = (char)((uint)uVar7 >> 8);
  *(char *)(param_1 + 0xd92e8) = (char)((uint)uVar7 >> 0x10);
  uVar7 = *(undefined4 *)(&DAT_009c1c4c + iVar14);
  *(char *)(param_1 + 0xd92e9) = (char)uVar7;
  *(char *)(param_1 + 0xd92ea) = (char)((uint)uVar7 >> 8);
  *(char *)(param_1 + 0xd92eb) = (char)((uint)uVar7 >> 0x10);
  uVar7 = *(undefined4 *)(&DAT_009c1c50 + iVar14);
  *(char *)(param_1 + 0xd92ec) = (char)uVar7;
  *(char *)(param_1 + 0xd92ed) = (char)((uint)uVar7 >> 8);
  *(char *)(param_1 + 0xd92ee) = (char)((uint)uVar7 >> 0x10);
  uVar7 = *(undefined4 *)(&DAT_009c1c54 + iVar14);
  *(char *)(param_1 + 0xd92ef) = (char)uVar7;
  *(char *)(param_1 + 0xd92f0) = (char)((uint)uVar7 >> 8);
  *(char *)(param_1 + 0xd92f1) = (char)((uint)uVar7 >> 0x10);
  uVar7 = *(undefined4 *)(&DAT_009c1c58 + iVar14);
  *(char *)(param_1 + 0xd92f2) = (char)uVar7;
  *(char *)(param_1 + 0xd92f3) = (char)((uint)uVar7 >> 8);
  *(char *)(param_1 + 0xd92f4) = (char)((uint)uVar7 >> 0x10);
  uVar7 = *(undefined4 *)(&DAT_009c1c5c + iVar14);
  *(char *)(param_1 + 0xd92f5) = (char)uVar7;
  _Dst = (char *)(param_1 + 0xd82e0);
  *(char *)(param_1 + 0xd92f6) = (char)((uint)uVar7 >> 8);
  *(char *)(param_1 + 0xd92f7) = (char)((uint)uVar7 >> 0x10);
  _memset(_Dst,0,0x400);
  bVar6 = (&DAT_009c19f4)[iVar14];
  *(byte *)(param_1 + 0xd82e1) = bVar6;
  cVar5 = *(char *)(param_1 + 0xd82e1);
  *(byte *)(param_1 + 0xd82e2) =
       ((&DAT_009c1a01)[iVar14 + (uint)bVar6] + '\x01') * '\x10' |
       (&DAT_009c19f7)[iVar14 + (uint)bVar6] + 1 & 0xf;
  if (cVar5 != '\0') {
    if (cVar5 == '\x01') {
      *_Dst = '\x03';
      *(undefined *)(param_1 + 0xd82e3) = (&DAT_009c1c01)[iVar14];
      goto LAB_00439efc;
    }
    if (cVar5 == '\x02') {
      iVar12 = 0;
      if (((&DAT_009c1a1f)[iVar14] != '\0') &&
         (iVar11 = *(int *)(&DAT_009c1ac0 + iVar14), iVar11 != 0)) {
        *(char *)(param_1 + 0xd82e4) = (char)iVar11;
        iVar12 = 1;
        *(char *)(param_1 + 0xd82e5) = (char)((uint)iVar11 >> 8);
        *(char *)(param_1 + 0xd82e6) = (char)((uint)iVar11 >> 0x10);
      }
      if (((&DAT_009c1a20)[iVar14] != '\0') &&
         (iVar11 = *(int *)(&DAT_009c1ac4 + iVar14), iVar11 != 0)) {
        iVar2 = param_1 + iVar12 * 2;
        *(char *)(iVar2 + 0xd82e4 + iVar12) = (char)iVar11;
        *(char *)(iVar12 * 3 + 0xd82e5 + param_1) = (char)((uint)iVar11 >> 8);
        *(char *)(iVar2 + 0xd82e6 + iVar12) = (char)((uint)iVar11 >> 0x10);
        iVar12 = iVar12 + 1;
      }
      if (((&DAT_009c1a21)[iVar14] != '\0') &&
         (iVar11 = *(int *)(&DAT_009c1ac8 + iVar14), iVar11 != 0)) {
        iVar2 = param_1 + iVar12 * 2;
        *(char *)(iVar2 + 0xd82e4 + iVar12) = (char)iVar11;
        *(char *)(iVar12 * 3 + 0xd82e5 + param_1) = (char)((uint)iVar11 >> 8);
        *(char *)(iVar2 + 0xd82e6 + iVar12) = (char)((uint)iVar11 >> 0x10);
        iVar12 = iVar12 + 1;
      }
      if (((&DAT_009c1a22)[iVar14] != '\0') &&
         (iVar11 = *(int *)(&DAT_009c1acc + iVar14), iVar11 != 0)) {
        iVar2 = param_1 + iVar12 * 2;
        *(char *)(iVar2 + 0xd82e4 + iVar12) = (char)iVar11;
        *(char *)(iVar12 * 3 + 0xd82e5 + param_1) = (char)((uint)iVar11 >> 8);
        *(char *)(iVar2 + 0xd82e6 + iVar12) = (char)((uint)iVar11 >> 0x10);
        iVar12 = iVar12 + 1;
      }
      if (((&DAT_009c1a23)[iVar14] != '\0') &&
         (iVar11 = *(int *)(&DAT_009c1ad0 + iVar14), iVar11 != 0)) {
        iVar2 = param_1 + iVar12 * 2;
        *(char *)(iVar2 + 0xd82e4 + iVar12) = (char)iVar11;
        *(char *)(iVar12 * 3 + 0xd82e5 + param_1) = (char)((uint)iVar11 >> 8);
        *(char *)(iVar2 + 0xd82e6 + iVar12) = (char)((uint)iVar11 >> 0x10);
        iVar12 = iVar12 + 1;
      }
      if (((&DAT_009c1a24)[iVar14] != '\0') &&
         (iVar11 = *(int *)(&DAT_009c1ad4 + iVar14), iVar11 != 0)) {
        iVar2 = param_1 + iVar12 * 2;
        *(char *)(iVar2 + 0xd82e4 + iVar12) = (char)iVar11;
        *(char *)(iVar12 * 3 + 0xd82e5 + param_1) = (char)((uint)iVar11 >> 8);
        *(char *)(iVar2 + 0xd82e6 + iVar12) = (char)((uint)iVar11 >> 0x10);
        iVar12 = iVar12 + 1;
      }
      if (((&DAT_009c1a25)[iVar14] != '\0') &&
         (iVar11 = *(int *)(&DAT_009c1ad8 + iVar14), iVar11 != 0)) {
        iVar2 = param_1 + iVar12 * 2;
        *(char *)(iVar2 + 0xd82e4 + iVar12) = (char)iVar11;
        *(char *)(iVar12 * 3 + 0xd82e5 + param_1) = (char)((uint)iVar11 >> 8);
        *(char *)(iVar2 + 0xd82e6 + iVar12) = (char)((uint)iVar11 >> 0x10);
        iVar12 = iVar12 + 1;
      }
      *(char *)(param_1 + 0xd82e3) = (char)iVar12;
      *_Dst = ((char)iVar12 + '\x01') * '\x03';
      goto LAB_00439efc;
    }
    if (cVar5 == '\x03') {
      *_Dst = '\x05';
      uVar7 = *(undefined4 *)(&DAT_009c1ae8 + iVar14);
      *(char *)(param_1 + 0xd82e3) = (char)uVar7;
      *(char *)(param_1 + 0xd82e4) = (char)((uint)uVar7 >> 8);
      *(char *)(param_1 + 0xd82e5) = (char)((uint)uVar7 >> 0x10);
      goto LAB_00439efc;
    }
    if ((cVar5 != '\x04') && (cVar5 != '\x05')) {
      if (cVar5 == '\x06') {
        *_Dst = '\x17';
        if ((&DAT_009c1a47)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1b60 + iVar14);
          *(char *)(param_1 + 0xd82e3) = (char)uVar7;
          *(char *)(param_1 + 0xd82e4) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82e5) = (char)((uint)uVar7 >> 0x10);
        }
        if ((&DAT_009c1a48)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1b64 + iVar14);
          *(char *)(param_1 + 0xd82e6) = (char)uVar7;
          *(char *)(param_1 + 0xd82e7) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82e8) = (char)((uint)uVar7 >> 0x10);
        }
        if ((&DAT_009c1a49)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1b68 + iVar14);
          *(char *)(param_1 + 0xd82e9) = (char)uVar7;
          *(char *)(param_1 + 0xd82ea) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82eb) = (char)((uint)uVar7 >> 0x10);
        }
        if ((&DAT_009c1a4a)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1b6c + iVar14);
          *(char *)(param_1 + 0xd82ec) = (char)uVar7;
          *(char *)(param_1 + 0xd82ed) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82ee) = (char)((uint)uVar7 >> 0x10);
        }
        if ((&DAT_009c1a4b)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1b70 + iVar14);
          *(char *)(param_1 + 0xd82ef) = (char)uVar7;
          *(char *)(param_1 + 0xd82f0) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82f1) = (char)((uint)uVar7 >> 0x10);
        }
        if ((&DAT_009c1a4c)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1b74 + iVar14);
          *(char *)(param_1 + 0xd82f2) = (char)uVar7;
          *(char *)(param_1 + 0xd82f3) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82f4) = (char)((uint)uVar7 >> 0x10);
        }
        if ((&DAT_009c1a4d)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1b78 + iVar14);
          *(char *)(param_1 + 0xd82f5) = (char)uVar7;
          *(char *)(param_1 + 0xd82f6) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82f7) = (char)((uint)uVar7 >> 0x10);
        }
        goto LAB_00439efc;
      }
      if (cVar5 == '\b') {
        *_Dst = '\b';
        if ((&DAT_009c1a5b)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1bb0 + iVar14);
          *(char *)(param_1 + 0xd82e3) = (char)uVar7;
          *(char *)(param_1 + 0xd82e4) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82e5) = (char)((uint)uVar7 >> 0x10);
        }
        if ((&DAT_009c1a5c)[iVar14] != '\0') {
          uVar7 = *(undefined4 *)(&DAT_009c1bb4 + iVar14);
          *(char *)(param_1 + 0xd82e6) = (char)uVar7;
          *(char *)(param_1 + 0xd82e7) = (char)((uint)uVar7 >> 8);
          *(char *)(param_1 + 0xd82e8) = (char)((uint)uVar7 >> 0x10);
        }
        goto LAB_00439efc;
      }
      if ((cVar5 != '\t') && (cVar5 != '\a')) goto LAB_00439efc;
    }
  }
  *_Dst = '\x02';
LAB_00439efc:
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c18fc + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar12 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar12 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(char *)(param_1 + 0xdb2e0) = (char)lVar10;
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c18f4 + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar12 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar12 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(char *)(param_1 + 0xdb2e2) = (char)lVar10;
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c1914 + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar12 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar12 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(char *)(param_1 + 0xdb2e1) = (char)lVar10;
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c1914 + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar12 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar12 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(char *)(param_1 + 0xdbae0) = (char)lVar10;
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c191c + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar12 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar12 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(char *)(param_1 + 0xdc2e0) = (char)lVar10;
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c1924 + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar12 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar12 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(char *)(param_1 + 0xdc2e1) = (char)lVar10;
  puVar9 = (undefined4 *)FUN_0043ee30(*(int *)(&DAT_009c192c + iVar14) + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar14 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar14 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(char *)(param_1 + 0xdc2e2) = (char)lVar10;
  FUN_00438810();
  FUN_00438cd0(0);
  return;
}


// ===== D1 FUN_00422f40 @ 00422f40

void __fastcall FUN_00422f40(int param_1)

{
  uint uVar1;
  int iVar2;
  CWnd *this;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d8e1e;
  local_10 = ExceptionList;
  uVar1 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  *(undefined4 *)(param_1 + 0xe1774) = 0;
  if (*(int *)(param_1 + 0xe16f8) != 0) {
    if (((DAT_00665978 == 0) && (DAT_00665958 == 0)) && (*(int *)(param_1 + 0x23c) == 0)) {
      iVar2 = FUN_00489915();
      local_8 = 0;
      if (iVar2 == 0) {
        this = (CWnd *)0x0;
      }
      else {
        FUN_0043eea0();
        local_8._0_1_ = 1;
        FUN_0043eea0(&DAT_009c2e70);
        local_8 = (uint)local_8._1_3_ << 8;
        this = (CWnd *)FUN_00457970();
      }
      local_8 = 0xffffffff;
      (**(code **)(*(int *)this + 0x164))();
      CWnd::ShowWindow(this,1);
      SetWindowPos(*(HWND *)(this + 0x20),(HWND)0xffffffff,0,0,0,0,3);
    }
    else {
      FUN_00438810();
      if (*(int *)(param_1 + 0xe16e0) != 0) {
        FUN_0043a100();
      }
      if (*(int *)(param_1 + 0xe16e4) != 0) {
        FUN_0043a500();
      }
      if (*(int *)(param_1 + 0xe16e8) != 0) {
        FUN_0043b560();
      }
      if (*(int *)(param_1 + 0xe16f0) != 0) {
        FUN_0043b830();
      }
      *(undefined4 *)(param_1 + 0xe16e0) = 0;
      *(undefined4 *)(param_1 + 0xe16e4) = 0;
      *(undefined4 *)(param_1 + 0xe16e8) = 0;
      *(undefined4 *)(param_1 + 0xe16ec) = 0;
      *(undefined4 *)(param_1 + 0xe16f0) = 0;
      *(undefined4 *)(param_1 + 0xe16f4) = 0;
      FUN_00438cd0();
      if ((*(int *)(param_1 + 0xe1774) != 0) && (*(int *)(param_1 + 0xe1798) == 0)) {
        *(undefined4 *)(param_1 + 0xe1794) = 0;
        FUN_0043e990();
        local_8 = 2;
        FUN_0043ee30(DAT_009c2e60 + -0x10);
        local_8 = 0xffffffff;
        FUN_00473590();
        local_8 = 3;
        FUN_004935d9();
        local_8 = 0xffffffff;
        FUN_00473780();
      }
      *(undefined4 *)(param_1 + 0xe1798) = 0;
      KillTimer(*(HWND *)(param_1 + 0x20),0x46);
      *(undefined4 *)(param_1 + 0xe1770) = 1;
      SetTimer(*(HWND *)(param_1 + 0x20),0x46,10000,(TIMERPROC)0x0);
      if ((*(int *)(param_1 + 0xe16fc) != 0) && (*(int *)(param_1 + 0xe1774) != 0)) {
        *(undefined4 *)(param_1 + 0xe16fc) = 0;
        FUN_00446b50();
        FUN_0042fd20();
      }
      FUN_0042fe10();
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(uVar1 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D1 FUN_0041ce20 @ 0041ce20

void __thiscall FUN_0041ce20(int param_1,undefined4 param_2,int param_3)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  CWnd *this;
  undefined4 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  int local_40c;
  int local_408;
  int local_3c;
  int local_34;
  int local_30;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d87a6;
  local_10 = ExceptionList;
  uVar2 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  if (param_3 == 2) {
    if (((DAT_00665978 == 0) && (DAT_00665958 == 0)) && (*(int *)(param_1 + 0x23c) == 0)) {
      iVar3 = FUN_00489915();
      local_8 = 0;
      if (iVar3 == 0) {
        this = (CWnd *)0x0;
      }
      else {
        FUN_0043eea0();
        local_8._0_1_ = 1;
        FUN_0043eea0(&DAT_009c2e70);
        local_8 = (uint)local_8._1_3_ << 8;
        this = (CWnd *)FUN_00457970();
      }
      local_8 = 0xffffffff;
      (**(code **)(*(int *)this + 0x164))();
      CWnd::ShowWindow(this,1);
      SetWindowPos(*(HWND *)(this + 0x20),(HWND)0xffffffff,0,0,0,0,3);
    }
    else {
      FUN_00465580();
      local_8 = 2;
      iVar3 = FUN_004935d9();
      if (iVar3 == 1) {
        FUN_0043ca30();
        puVar4 = (undefined4 *)FUN_0043ee30();
        _wcstol((wchar_t *)(puVar4 + 4),(wchar_t **)0x0,10);
        LOCK();
        piVar1 = puVar4 + 3;
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 + -1 < 1) {
          (**(code **)(*(int *)*puVar4 + 4))();
        }
        FUN_00449320();
        local_8._0_1_ = 3;
        FUN_004474a0();
        puVar4 = (undefined4 *)FUN_0043ee30();
        local_8._0_1_ = 4;
        FUN_0043ed70();
        local_8._0_1_ = 3;
        LOCK();
        piVar1 = puVar4 + 3;
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 + -1 < 1) {
          (**(code **)(*(int *)*puVar4 + 4))();
        }
        FUN_00447290();
        local_8._0_1_ = 5;
        FUN_0043ee30();
        FUN_00432860();
        FUN_00439600();
        iVar3 = 0;
        do {
          iVar6 = 0xb;
          puVar5 = (undefined1 *)(param_1 + 0xdc6e0 + iVar3);
          do {
            *puVar5 = 0;
            puVar5 = puVar5 + 0x400;
            iVar6 = iVar6 + -1;
          } while (iVar6 != 0);
          iVar3 = iVar3 + 1;
        } while (iVar3 < 0x400);
        FUN_0042fe10();
        *(undefined4 *)(param_1 + 0x26c) = 0;
        *(undefined4 *)(param_1 + 0x270) = 0;
        *(undefined4 *)(param_1 + 0x274) = 0;
        *(undefined4 *)(param_1 + 0x278) = 0;
        *(undefined4 *)(param_1 + 0x27c) = 0;
        *(undefined4 *)(param_1 + 0x280) = 0;
        *(undefined4 *)(param_1 + 0x284) = 0;
        *(undefined4 *)(param_1 + 0x288) = 0;
        *(undefined4 *)(param_1 + 0x28c) = 0;
        *(undefined4 *)(param_1 + 0x290) = 0;
        *(undefined4 *)(param_1 + 0x294) = 0;
        *(undefined4 *)(param_1 + 0x298) = 0;
        *(undefined4 *)(param_1 + 0x29c) = 0;
        *(undefined4 *)(param_1 + 0x2a0) = 0;
        *(undefined4 *)(param_1 + 0x2a4) = 0;
        *(undefined4 *)(param_1 + 0x2a8) = 0;
        *(undefined4 *)(param_1 + 0x2ac) = 0;
        *(undefined4 *)(param_1 + 0x2b0) = 0;
        *(undefined4 *)(param_1 + 0x2b4) = 0;
        *(undefined4 *)(param_1 + 0x2b8) = 0;
        *(undefined4 *)(param_1 + 700) = 0;
        *(undefined4 *)(param_1 + 0x2c0) = 0;
        *(undefined4 *)(param_1 + 0x2c4) = 0;
        *(undefined4 *)(param_1 + 0x2c8) = 0;
        *(undefined4 *)(param_1 + 0x2cc) = 0;
        *(undefined4 *)(param_1 + 0xe1794) = 0;
        FUN_0043e990();
        local_8._0_1_ = 6;
        FUN_0043ee30(DAT_009c2e60 + -0x10);
        local_8._0_1_ = 5;
        FUN_00473590();
        local_8._0_1_ = 7;
        FUN_004935d9();
        local_8 = CONCAT31(local_8._1_3_,8);
        LOCK();
        piVar1 = (int *)(local_30 + -4);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 + -1 < 1) {
          (**(code **)(**(int **)(local_30 + -0x10) + 4))();
        }
        LOCK();
        piVar1 = (int *)(local_34 + -4);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 + -1 < 1) {
          (**(code **)(**(int **)(local_34 + -0x10) + 4))();
        }
        local_8._0_1_ = 9;
        LOCK();
        piVar1 = (int *)(local_3c + -4);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 + -1 < 1) {
          (**(code **)(**(int **)(local_3c + -0x10) + 4))();
        }
        FUN_0047ff10();
        local_8._0_1_ = 3;
        LOCK();
        piVar1 = (int *)(local_408 + -4);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 + -1 < 1) {
          (**(code **)(**(int **)(local_408 + -0x10) + 4))();
        }
        local_8 = CONCAT31(local_8._1_3_,2);
        LOCK();
        piVar1 = (int *)(local_40c + -4);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 + -1 < 1) {
          (**(code **)(**(int **)(local_40c + -0x10) + 4))();
        }
      }
      FUN_00465670();
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(uVar2 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D1 FUN_00427870 @ 00427870

void __fastcall FUN_00427870(int param_1)

{
  undefined4 ****ppppuVar1;
  int *piVar2;
  undefined4 ***pppuVar3;
  undefined4 ****ppppuVar4;
  int iVar5;
  undefined4 ****ppppuStack_3c;
  uint uStack_38;
  undefined4 ***local_28;
  undefined4 ****local_24;
  int local_20;
  undefined4 ****local_1c;
  undefined4 ****local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d91e8;
  local_10 = ExceptionList;
  uStack_38 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  local_14 = uStack_38;
  if (DAT_00665958 != 0) {
    ppppuStack_3c = (undefined4 ****)0x4278af;
    FUN_0043ca30();
    ppppuStack_3c = (undefined4 ****)(DAT_009c181c + -0x10);
    ppppuVar4 = (undefined4 ****)FUN_0043ee30();
    local_1c = (undefined4 ****)_wcstol((wchar_t *)(ppppuVar4 + 4),(wchar_t **)0x0,10);
    LOCK();
    ppppuVar1 = ppppuVar4 + 3;
    pppuVar3 = *ppppuVar1;
    *ppppuVar1 = (undefined4 ***)((int)*ppppuVar1 + -1);
    UNLOCK();
    if ((int)pppuVar3 + -1 < 1) {
      ppppuStack_3c = ppppuVar4;
      (*(code *)(**ppppuVar4)[1])();
    }
    ppppuStack_3c = &local_28;
    FUN_00449320();
    ppppuStack_3c = local_1c;
    local_8 = 0;
    FUN_004474a0();
    ppppuStack_3c = (undefined4 ****)(local_28 + -4);
    local_24 = ppppuStack_3c;
    ppppuVar4 = (undefined4 ****)FUN_0043ee30();
    local_18 = ppppuVar4 + 4;
    ppppuStack_3c = &local_18;
    local_8._0_1_ = 1;
    FUN_0043ed70();
    local_8 = (uint)local_8._1_3_ << 8;
    LOCK();
    ppppuVar1 = ppppuVar4 + 3;
    pppuVar3 = *ppppuVar1;
    *ppppuVar1 = (undefined4 ***)((int)*ppppuVar1 + -1);
    UNLOCK();
    if ((int)pppuVar3 + -1 < 1) {
      ppppuStack_3c = ppppuVar4;
      (*(code *)(**ppppuVar4)[1])();
    }
    ppppuStack_3c = (undefined4 ****)0x1;
    FUN_00447290(&local_20,local_1c + 3);
    local_18 = &ppppuStack_3c;
    local_8._0_1_ = 2;
    iVar5 = FUN_0043ee30(local_20 + -0x10);
    ppppuStack_3c = (undefined4 ****)(iVar5 + 0x10);
    FUN_00432860(local_1c);
    ppppuStack_3c = (undefined4 ****)0x42799f;
    FUN_00439600();
    ppppuStack_3c = (undefined4 ****)0x4279a6;
    FUN_0042fe10();
    local_8 = (uint)local_8._1_3_ << 8;
    *(undefined4 *)(param_1 + 0x26c) = 0;
    *(undefined4 *)(param_1 + 0x270) = 0;
    *(undefined4 *)(param_1 + 0x274) = 0;
    *(undefined4 *)(param_1 + 0x278) = 0;
    *(undefined4 *)(param_1 + 0x27c) = 0;
    *(undefined4 *)(param_1 + 0x280) = 0;
    *(undefined4 *)(param_1 + 0x284) = 0;
    *(undefined4 *)(param_1 + 0x288) = 0;
    *(undefined4 *)(param_1 + 0x28c) = 0;
    *(undefined4 *)(param_1 + 0x290) = 0;
    *(undefined4 *)(param_1 + 0x294) = 0;
    *(undefined4 *)(param_1 + 0x298) = 0;
    *(undefined4 *)(param_1 + 0x29c) = 0;
    *(undefined4 *)(param_1 + 0x2a0) = 0;
    *(undefined4 *)(param_1 + 0x2a4) = 0;
    *(undefined4 *)(param_1 + 0x2a8) = 0;
    *(undefined4 *)(param_1 + 0x2ac) = 0;
    *(undefined4 *)(param_1 + 0x2b0) = 0;
    *(undefined4 *)(param_1 + 0x2b4) = 0;
    *(undefined4 *)(param_1 + 0x2b8) = 0;
    *(undefined4 *)(param_1 + 700) = 0;
    *(undefined4 *)(param_1 + 0x2c0) = 0;
    *(undefined4 *)(param_1 + 0x2c4) = 0;
    *(undefined4 *)(param_1 + 0x2c8) = 0;
    *(undefined4 *)(param_1 + 0x2cc) = 0;
    LOCK();
    piVar2 = (int *)(local_20 + -4);
    iVar5 = *piVar2;
    *piVar2 = *piVar2 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      ppppuStack_3c = (undefined4 ****)(local_20 + -0x10);
      (*(code *)(**(undefined4 ****)(local_20 + -0x10))[1])();
    }
    local_8 = 0xffffffff;
    LOCK();
    ppppuVar1 = local_24 + 3;
    pppuVar3 = *ppppuVar1;
    *ppppuVar1 = (undefined4 ***)((int)*ppppuVar1 + -1);
    UNLOCK();
    if ((int)pppuVar3 + -1 < 1) {
      ppppuStack_3c = local_24;
      (*(code *)(**local_24)[1])();
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D1 FUN_0043bc30 @ 0043bc30

undefined4 __thiscall FUN_0043bc30(CWnd *param_1,int param_2,int param_3)

{
  LPPOINT lpPoint;
  HMENU pHVar1;
  undefined **local_18;
  HMENU local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d9efe;
  local_10 = ExceptionList;
  if (param_2 != 0x80) {
    return 1;
  }
  ExceptionList = &local_10;
  if (param_3 == 0x203) {
    if ((*(int *)(param_1 + 0xe16f8) == 0) || (DAT_00665978 == 0)) {
      FUN_0043cc20(DAT_00659ffc ^ (int)register0x00000010 - 4U);
    }
    else {
      SetForegroundWindow(*(HWND *)(param_1 + 0x20));
      CWnd::ShowWindow(param_1,1);
    }
  }
  else if (param_3 == 0x205) {
    lpPoint = (LPPOINT)FUN_00489915(8);
    GetCursorPos(lpPoint);
    local_18 = CMenu::vftable;
    local_14 = (HMENU)0x0;
    local_8 = 0;
    pHVar1 = CreatePopupMenu();
    CMenu::Attach((CMenu *)&local_18,pHVar1);
    AppendMenuW(local_14,0,0x81b,DAT_009c2c1c);
    AppendMenuW(local_14,0x800,0x81c,L"");
    AppendMenuW(local_14,0,0x81c,DAT_009c2c20);
    CMenu::TrackPopupMenu((CMenu *)&local_18,0,lpPoint->x,lpPoint->y,param_1,(tagRECT *)0x0);
    CMenu::Detach((CMenu *)&local_18);
    CMenu::DestroyMenu((CMenu *)&local_18);
    FUN_005b5fe4(lpPoint,8);
    local_8 = 1;
    local_18 = CMenu::vftable;
    CMenu::DestroyMenu((CMenu *)&local_18);
  }
  ExceptionList = local_10;
  return 0;
}


// ===== D1 FUN_00435b70 @ 00435b70

void __fastcall FUN_00435b70(int param_1)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  RECT *pRVar4;
  int iVar5;
  code *pcVar6;
  undefined1 auStack_24 [4];
  int *local_20;
  undefined1 auStack_1c [16];
  uint local_c;
  
  local_c = DAT_00659ffc ^ (uint)auStack_24;
  iVar5 = 0;
  *(undefined4 *)(param_1 + 500) = 0;
  *(undefined4 *)(param_1 + 0x1f8) = 0;
  *(undefined4 *)(param_1 + 0x1fc) = 0;
  *(undefined4 *)(param_1 + 0x200) = 0;
  do {
    FUN_00435fd0(iVar5);
    iVar5 = iVar5 + 1;
  } while (iVar5 < 0x96);
  if (((*(int *)(param_1 + 0x1f8) == 1) || (*(int *)(param_1 + 0x1fc) == 1)) ||
     (*(int *)(param_1 + 0x200) == 1)) {
    *(undefined4 *)(param_1 + 500) = 1;
  }
  if (*(int *)(param_1 + 0x1fc) == 1) {
    FUN_00494495(FUN_00436810,param_1,0xf,0,0,0);
    if (DAT_00665958 == (HANDLE)0x0) {
      FUN_004362e0();
    }
  }
  else {
    if (DAT_00665958 != (HANDLE)0x0) {
      CloseHandle(DAT_00665958);
      DAT_00665958 = (HANDLE)0x0;
    }
    FUN_0043ecc0(&DAT_006253a0,0);
  }
  if (*(int *)(param_1 + 0x1f8) == 1) {
    FUN_00494495(FUN_00436850,param_1,0xf,0,0,0);
    if (*(int *)(param_1 + 0x240) == 0) {
      FUN_00436490();
    }
  }
  else {
    if (*(HANDLE *)(param_1 + 0x240) != (HANDLE)0x0) {
      CloseHandle(*(HANDLE *)(param_1 + 0x240));
      *(undefined4 *)(param_1 + 0x240) = 0;
    }
    FUN_0043ecc0(&DAT_006253a0,0);
  }
  if (*(int *)(param_1 + 0x200) == 1) {
    FUN_00494495(FUN_00436890,param_1,0xf,0,0,0);
    if (*(int *)(param_1 + 0x23c) == 0) {
      FUN_00436650();
    }
  }
  else {
    if (*(HANDLE *)(param_1 + 0x23c) != (HANDLE)0x0) {
      CloseHandle(*(HANDLE *)(param_1 + 0x23c));
      *(undefined4 *)(param_1 + 0x23c) = 0;
    }
    FUN_0043ecc0(&DAT_006253a0,0);
  }
  if (*(int *)(param_1 + 500) != 1) {
    piVar1 = (int *)FUN_004816f0(0xd50);
    piVar2 = (int *)FUN_004816f0(0xd51);
    local_20 = (int *)FUN_004816f0(0xd52);
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 0x24))(0);
    }
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 0x24))(0);
    }
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x24))(0);
    }
    if (piVar2 != (int *)0x0) {
      pRVar4 = (RECT *)(**(code **)(*piVar2 + 0x14))(auStack_1c);
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar4,1);
    }
    pcVar6 = SetTimer_exref;
    goto LAB_00435f5c;
  }
  SetTimer(*(HWND *)(param_1 + 0x20),0x6e,1000,(TIMERPROC)0x0);
  piVar1 = (int *)FUN_004816f0(0xd50);
  local_20 = (int *)FUN_004816f0(0xd51);
  piVar2 = (int *)FUN_004816f0(0xd52);
  if (*(int *)(param_1 + 0x1fc) == 1) {
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 0x24))(1);
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 0x24))(0);
    }
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x24))(0);
    }
    if (*(int *)(param_1 + 0x20c) == 0) {
      FUN_0043cc20();
    }
LAB_00435e9f:
    if (DAT_00665994 != 0) {
      *(undefined4 *)(DAT_00665994 + 0x20) = 0;
    }
  }
  else {
    if (*(int *)(param_1 + 0x200) != 1) {
      if (local_20 != (int *)0x0) {
        (**(code **)(*local_20 + 0x24))(0);
      }
      if (piVar2 != (int *)0x0) {
        (**(code **)(*piVar2 + 0x24))(1);
      }
      if (piVar1 != (int *)0x0) {
        (**(code **)(*piVar1 + 0x24))(0);
      }
      if (*(int *)(param_1 + 0x208) == 0) {
        FUN_0043cc20();
      }
      iVar5 = *(int *)(param_1 + 0xe17a8);
      if (iVar5 == 8) {
        iVar5 = 0;
        do {
          iVar3 = FUN_004816f0(iVar5 + 0xbda);
          if (iVar3 != 0) {
            *(undefined4 *)(iVar3 + 0x20) = 0;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < 7);
      }
      else if (iVar5 == 4) {
        iVar5 = 0;
        do {
          iVar3 = FUN_004816f0(iVar5 + 0xbda);
          if (iVar3 != 0) {
            *(undefined4 *)(iVar3 + 0x20) = 0;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < 6);
      }
      else if (iVar5 == 2) {
        iVar5 = 0;
        do {
          iVar3 = FUN_004816f0(iVar5 + 0xbda);
          if (iVar3 != 0) {
            *(undefined4 *)(iVar3 + 0x20) = 0;
          }
          iVar5 = iVar5 + 1;
        } while (iVar5 < 5);
      }
      goto LAB_00435e9f;
    }
    if (local_20 != (int *)0x0) {
      (**(code **)(*local_20 + 0x24))(0);
    }
    if (piVar2 != (int *)0x0) {
      (**(code **)(*piVar2 + 0x24))(0);
    }
    if (piVar1 != (int *)0x0) {
      (**(code **)(*piVar1 + 0x24))(1);
    }
    if (*(int *)(param_1 + 0x204) == 0) {
      FUN_0043cc20();
    }
  }
  if (local_20 != (int *)0x0) {
    pRVar4 = (RECT *)(**(code **)(*local_20 + 0x14))(auStack_1c);
    InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar4,1);
  }
  pcVar6 = SetTimer_exref;
  SetTimer(*(HWND *)(param_1 + 0x20),0x50,1000,(TIMERPROC)0x0);
LAB_00435f5c:
  iVar5 = *(int *)(param_1 + 0x200);
  if ((*(int *)(param_1 + 0x204) != iVar5) && (*(int *)(param_1 + 0x204) = iVar5, iVar5 == 0)) {
    (*pcVar6)(*(undefined4 *)(param_1 + 0x20),0x78,300,0);
  }
  if (*(int *)(param_1 + 0x208) != *(int *)(param_1 + 0x1f8)) {
    *(int *)(param_1 + 0x208) = *(int *)(param_1 + 0x1f8);
    *(undefined4 *)(param_1 + 0x210) = 1;
  }
  if (*(int *)(param_1 + 0x20c) != *(int *)(param_1 + 0x1fc)) {
    *(int *)(param_1 + 0x20c) = *(int *)(param_1 + 0x1fc);
    *(undefined4 *)(param_1 + 0x214) = 1;
  }
  __security_check_cookie(local_c ^ (uint)auStack_24);
  return;
}


// ===== D1 FUN_0041cd80 @ 0041cd80

undefined4 __fastcall FUN_0041cd80(CWnd *param_1)

{
  if ((*(int *)(param_1 + 0xe16f8) == 0) || (DAT_00665978 == 0)) {
    FUN_0043cc20();
    return 0;
  }
  SetForegroundWindow(*(HWND *)(param_1 + 0x20));
  CWnd::ShowWindow(param_1,1);
  return 0;
}


// ===== D1 FUN_0043bd90 @ 0043bd90

void __fastcall FUN_0043bd90(CWnd *param_1)

{
  if ((*(int *)(param_1 + 0xe16f8) == 0) || (DAT_00665978 == 0)) {
    FUN_0043cc20();
    return;
  }
  SetForegroundWindow(*(HWND *)(param_1 + 0x20));
  CWnd::ShowWindow(param_1,1);
  return;
}


// ===== D1 __write @ 005cd8c7

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __write
   
   Library: Visual Studio 2015 Release */

int __cdecl __write(int _FileHandle,void *_Buf,uint _MaxCharCount)

{
  ulong *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  if (_FileHandle == -2) {
    puVar1 = ___doserrno();
    *puVar1 = 0;
    piVar2 = __errno();
    *piVar2 = 9;
  }
  else {
    if ((-1 < _FileHandle) && ((uint)_FileHandle < DAT_00665608)) {
      iVar3 = (_FileHandle & 0x3fU) * 0x30;
      if ((*(byte *)((&DAT_00665408)[_FileHandle >> 6] + 0x28 + iVar3) & 1) != 0) {
        ___acrt_lowio_lock_fh(_FileHandle);
        iVar4 = -1;
        if ((*(byte *)((&DAT_00665408)[_FileHandle >> 6] + 0x28 + iVar3) & 1) == 0) {
          piVar2 = __errno();
          *piVar2 = 9;
          puVar1 = ___doserrno();
          *puVar1 = 0;
        }
        else {
          iVar4 = __write_nolock(_FileHandle,_Buf,_MaxCharCount);
        }
        FUN_005cd989();
        return iVar4;
      }
    }
    puVar1 = ___doserrno();
    *puVar1 = 0;
    piVar2 = __errno();
    *piVar2 = 9;
    FUN_005bb872();
  }
  return -1;
}


// ===== D1 FUN_0045da30 @ 0045da30

/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */

void FUN_0045da30(undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int iVar2;
  uint uStack_185c;
  CInternetSession local_1848 [20];
  CFile local_1834 [20];
  undefined4 local_1820;
  int *local_181c;
  undefined1 local_1818 [6144];
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005de696;
  local_10 = ExceptionList;
  uStack_185c = DAT_00659ffc ^ (uint)(local_1818 + 0x1814);
  local_14 = (undefined1 *)&uStack_185c;
  ExceptionList = &local_10;
  local_18 = uStack_185c;
  FUN_00498a88(L"MFC Downloader/1.0",1,0,0,0,0);
  local_8 = 0;
  local_181c = (int *)0x0;
  CFile::CFile(local_1834);
  local_8 = CONCAT31(local_8._1_3_,2);
  local_1820 = 0;
  piVar1 = (int *)FUN_004994bf(*param_2,1,0x84000000,0,0);
  local_181c = piVar1;
  if (piVar1 != (int *)0x0) {
    iVar2 = FUN_0049a3ce(*param_1,0x1001,0);
    if (iVar2 != 0) {
      while( true ) {
        iVar2 = (**(code **)(*piVar1 + 0x38))(local_1818,0x1000);
        if (iVar2 == 0) break;
        FUN_0049a723(local_1818,iVar2);
      }
      local_8 = 1;
      FUN_0045dba1();
      return;
    }
    (**(code **)(*piVar1 + 0x50))();
    (**(code **)(*piVar1 + 4))(1);
  }
  CFile::~CFile(local_1834);
  CInternetSession::~CInternetSession(local_1848);
  ExceptionList = local_10;
  __security_check_cookie(local_18 ^ (uint)(local_1818 + 0x1814));
  return;
}


// ===== D1 FUN_0041d380 @ 0041d380

/* WARNING: Function: __alloca_probe replaced with injection: alloca_probe */

void FUN_0041d380(undefined4 *param_1,undefined4 *param_2)

{
  int *piVar1;
  int iVar2;
  uint uStack_1874;
  CInternetSession local_184c [20];
  CFile local_1838 [20];
  undefined4 *local_1824;
  undefined4 local_1820;
  int *local_181c;
  undefined1 local_1818 [6144];
  uint local_18;
  undefined1 *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d8881;
  local_10 = ExceptionList;
  uStack_1874 = DAT_00659ffc ^ (uint)(local_1818 + 0x1814);
  local_14 = (undefined1 *)&uStack_1874;
  ExceptionList = &local_10;
  local_1824 = param_1;
  local_18 = uStack_1874;
  FUN_00498a88(L"MFC Downloader/1.0",1,0,0,0,0);
  local_8 = 0;
  local_181c = (int *)0x0;
  CFile::CFile(local_1838);
  local_8 = CONCAT31(local_8._1_3_,2);
  local_1820 = 0;
  piVar1 = (int *)FUN_004994bf(*param_2,1,0x84000000,0,0);
  local_181c = piVar1;
  if (piVar1 != (int *)0x0) {
    iVar2 = FUN_0049a3ce(*param_1,0x1001,0);
    if (iVar2 != 0) {
      while( true ) {
        iVar2 = (**(code **)(*piVar1 + 0x38))(local_1818,0x1000);
        if (iVar2 == 0) break;
        FUN_0049a723(local_1818,iVar2);
      }
      local_8 = 1;
      FUN_0041d4f7();
      return;
    }
    (**(code **)(*piVar1 + 0x50))();
    (**(code **)(*piVar1 + 4))(1);
  }
  CFile::~CFile(local_1838);
  CInternetSession::~CInternetSession(local_184c);
  ExceptionList = local_10;
  __security_check_cookie(local_18 ^ (uint)(local_1818 + 0x1814));
  return;
}


// ===== D1 FUN_00441e60 @ 00441e60

void __thiscall FUN_00441e60(int *param_1,wchar_t *param_2)

{
  int iVar1;
  ulong *puVar2;
  longlong lVar3;
  undefined4 local_9c;
  undefined1 *local_98;
  undefined1 local_94 [128];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005dc41b;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_94 + 0x90);
  ExceptionList = &local_10;
  if (param_2 == (wchar_t *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0049608a();
  }
  if ((char)param_1[6] == '\0') {
    local_98 = local_94;
    FUN_004422f0(param_2,3);
    local_8 = 0;
    FUN_00441f50(local_98);
    if (local_98 != local_94) {
      FID_conflict__free(local_98);
    }
  }
  else {
    lVar3 = (**(code **)(*param_1 + 0xc))(local_14);
    if (lVar3 == 0) {
      local_9c = 0xfeff;
      FUN_0049a723(&local_9c,2);
    }
    iVar1 = _fputws(param_2,(FILE *)param_1[5]);
    if (iVar1 == 0xffff) {
      iVar1 = param_1[3];
      puVar2 = ___doserrno();
                    /* WARNING: Subroutine does not return */
      FUN_0049daba(0xd,*puVar2,iVar1);
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_94 + 0x90));
  return;
}


// ===== D1 FUN_00442020 @ 00442020

undefined1 __fastcall FUN_00442020(undefined4 *param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  undefined1 uVar5;
  undefined **local_3c [4];
  int local_2c;
  CFile local_28 [20];
  short local_14 [2];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005dc4a6;
  local_10 = ExceptionList;
  uVar2 = DAT_00659ffc ^ (uint)(local_14 + 8);
  ExceptionList = &local_10;
  CFile::CFile(local_28);
  local_8 = 0;
  FUN_00442a60(0,0xffffffff,0);
  local_8 = CONCAT31(local_8._1_3_,1);
  uVar5 = 0;
  iVar3 = FUN_0049a3ce(*param_1,0x8000,local_3c);
  if (iVar3 != 0) {
    uVar4 = CFile::Read(local_28,local_14,2);
    if (uVar4 != 0) {
      uVar5 = 0;
      if (local_14[0] == -0x101) {
        uVar5 = 1;
      }
    }
    CFile::Close(local_28);
  }
  local_8 = CONCAT31(local_8._1_3_,2);
  local_3c[0] = CFileException::vftable;
  LOCK();
  piVar1 = (int *)(local_2c + -4);
  iVar3 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar3 + -1 < 1) {
    (**(code **)(**(int **)(local_2c + -0x10) + 4))((undefined4 *)(local_2c + -0x10),uVar2);
  }
  CFile::~CFile(local_28);
  ExceptionList = local_10;
  return uVar5;
}


// ===== D1 __read @ 005ce0a6

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    __read
   
   Library: Visual Studio 2015 Release */

int __cdecl __read(int _FileHandle,void *_DstBuf,uint _MaxCharCount)

{
  ulong *puVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  if (_FileHandle == -2) {
    puVar1 = ___doserrno();
    *puVar1 = 0;
    piVar2 = __errno();
    *piVar2 = 9;
    return -1;
  }
  if ((-1 < _FileHandle) && ((uint)_FileHandle < DAT_00665608)) {
    iVar3 = (_FileHandle & 0x3fU) * 0x30;
    if ((*(byte *)((&DAT_00665408)[_FileHandle >> 6] + 0x28 + iVar3) & 1) != 0) {
      if (_MaxCharCount < 0x80000000) {
        ___acrt_lowio_lock_fh(_FileHandle);
        iVar4 = -1;
        if ((*(byte *)((&DAT_00665408)[_FileHandle >> 6] + 0x28 + iVar3) & 1) == 0) {
          piVar2 = __errno();
          *piVar2 = 9;
          puVar1 = ___doserrno();
          *puVar1 = 0;
        }
        else {
          iVar4 = __read_nolock(_FileHandle,_DstBuf,_MaxCharCount);
        }
        FUN_005ce190();
        return iVar4;
      }
      puVar1 = ___doserrno();
      *puVar1 = 0;
      piVar2 = __errno();
      *piVar2 = 0x16;
      goto LAB_005ce1ab;
    }
  }
  puVar1 = ___doserrno();
  *puVar1 = 0;
  piVar2 = __errno();
  *piVar2 = 9;
LAB_005ce1ab:
  FUN_005bb872();
  return -1;
}


// ===== D1 __fread_nolock_s @ 005c0040

/* Library Function - Single Match
    __fread_nolock_s
   
   Library: Visual Studio 2015 Release */

size_t __cdecl
__fread_nolock_s(void *_DstBuf,size_t _DstSize,size_t _ElementSize,size_t _Count,FILE *_File)

{
  int *piVar1;
  int iVar2;
  char *_DstSize_00;
  char *pcVar3;
  undefined1 *_DstBuf_00;
  uint uVar4;
  char *local_18;
  char *local_10;
  undefined1 *local_8;
  
  if (_ElementSize == 0) {
    return 0;
  }
  if (_Count == 0) {
    return 0;
  }
  if (_DstBuf == (void *)0x0) {
LAB_005c005f:
    piVar1 = __errno();
    *piVar1 = 0x16;
LAB_005c006a:
    FUN_005bb872();
    return 0;
  }
  if ((_File == (FILE *)0x0) || ((uint)(0xffffffff / (ulonglong)_ElementSize) < _Count)) {
    if (_DstSize != 0xffffffff) {
      _memset(_DstBuf,0,_DstSize);
    }
    if ((_File == (FILE *)0x0) || ((uint)(0xffffffff / (ulonglong)_ElementSize) < _Count))
    goto LAB_005c005f;
  }
  piVar1 = &_File->_flag;
  if ((*piVar1 & 0x4c0U) == 0) {
    local_10 = (char *)0x1000;
  }
  else {
    local_10 = (char *)_File->_bufsiz;
  }
  local_8 = _DstBuf;
  _DstSize_00 = (char *)_DstSize;
  pcVar3 = (char *)(_ElementSize * _Count);
LAB_005c01bd:
  while( true ) {
    if (pcVar3 == (char *)0x0) {
      return _Count;
    }
    if ((_File->_flag & 0x4c0U) == 0) break;
    local_18 = _File->_base;
    if (local_18 == (char *)0x0) break;
    if ((int)local_18 < 0) {
LAB_005c01f1:
      uVar4 = 0x10;
      goto LAB_005c01f3;
    }
    if (pcVar3 < local_18) {
      local_18 = pcVar3;
    }
    if (_DstSize_00 < local_18) goto LAB_005c01ce;
    _memcpy_s(local_8,(rsize_t)_DstSize_00,_File->_ptr,(rsize_t)local_18);
    pcVar3 = pcVar3 + -(int)local_18;
    local_8 = local_8 + (int)local_18;
    _File->_base = _File->_base + -(int)local_18;
    _File->_ptr = local_18 + (int)_File->_ptr;
    _DstSize_00 = _DstSize_00 + -(int)local_18;
  }
  if (pcVar3 < local_10) {
    iVar2 = FUN_005ce8ab(_File);
    if (iVar2 == -1) goto LAB_005c01fa;
    if (_DstSize_00 != (char *)0x0) {
      *local_8 = (char)iVar2;
      local_8 = local_8 + 1;
      pcVar3 = pcVar3 + -1;
      _DstSize_00 = _DstSize_00 + -1;
      local_10 = (char *)_File->_bufsiz;
      goto LAB_005c01bd;
    }
  }
  else {
    if (pcVar3 < (char *)0x80000000) {
      local_18 = pcVar3;
    }
    else {
      local_18 = (char *)0x7fffffff;
    }
    if (local_10 != (char *)0x0) {
      local_18 = local_18 + -((uint)local_18 % (uint)local_10);
    }
    if (local_18 <= _DstSize_00) {
      _DstBuf_00 = local_8;
      iVar2 = __fileno(_File);
      iVar2 = __read_nolock(iVar2,_DstBuf_00,(uint)local_18);
      if (iVar2 == 0) {
        uVar4 = 8;
LAB_005c01f3:
        LOCK();
        *piVar1 = *piVar1 | uVar4;
        UNLOCK();
LAB_005c01fa:
        return (uint)((int)(_ElementSize * _Count) - (int)pcVar3) / _ElementSize;
      }
      if (iVar2 < 0) goto LAB_005c01f1;
      pcVar3 = pcVar3 + -iVar2;
      local_8 = local_8 + iVar2;
      _DstSize_00 = _DstSize_00 + -iVar2;
      goto LAB_005c01bd;
    }
  }
LAB_005c01ce:
  if (_DstSize != 0xffffffff) {
    _memset(_DstBuf,0,_DstSize);
  }
  piVar1 = __errno();
  *piVar1 = 0x22;
  goto LAB_005c006a;
}


// ===== D1 translate_ansi_or_utf8_nolock @ 005cded5

/* Library Function - Single Match
    int __cdecl translate_ansi_or_utf8_nolock(int,char * const,unsigned int,wchar_t * const,unsigned
   int)
   
   Library: Visual Studio 2015 Release */

int __cdecl
translate_ansi_or_utf8_nolock(int param_1,char *param_2,uint param_3,wchar_t *param_4,uint param_5)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  DWORD DVar5;
  int iVar6;
  uint uVar7;
  int unaff_ESI;
  byte *pbVar8;
  byte *pbVar9;
  int iVar10;
  
  iVar3 = translate_text_mode_nolock<char>(param_1,param_2,param_3);
  if (iVar3 == 0) {
    return 0;
  }
  iVar6 = param_1 >> 6;
  iVar10 = (param_1 & 0x3fU) * 0x30;
  iVar2 = (&DAT_00665408)[iVar6];
  if (*(char *)(iVar2 + 0x29 + iVar10) == '\0') {
    return iVar3;
  }
  pbVar8 = (byte *)(param_2 + iVar3 + -1);
  bVar1 = *pbVar8;
  if ((char)bVar1 < '\0') {
    uVar7 = 1;
    while ((((&DAT_0065a2e0)[bVar1] == '\0' && (uVar7 < 5)) && (param_2 <= pbVar8))) {
      pbVar8 = pbVar8 + -1;
      uVar7 = uVar7 + 1;
      bVar1 = *pbVar8;
    }
    if ((char)(&DAT_0065a2e0)[*pbVar8] == 0) {
      piVar4 = __errno();
      *piVar4 = 0x2a;
      return -1;
    }
    if ((int)(char)(&DAT_0065a2e0)[*pbVar8] + 1U == uVar7) {
      pbVar8 = pbVar8 + uVar7;
    }
    else if ((*(byte *)(iVar2 + 0x28 + iVar10) & 0x48) == 0) {
      __lseeki64_nolock(param_1,CONCAT44(1,(int)-uVar7 >> 0x1f),unaff_ESI);
    }
    else {
      pbVar9 = pbVar8 + 1;
      *(byte *)(iVar2 + 0x2a + iVar10) = *pbVar8;
      if (1 < uVar7) {
        bVar1 = *pbVar9;
        pbVar9 = pbVar8 + 2;
        *(byte *)((&DAT_00665408)[iVar6] + 0x2b + iVar10) = bVar1;
      }
      if (uVar7 == 3) {
        bVar1 = *pbVar9;
        pbVar9 = pbVar9 + 1;
        *(byte *)((&DAT_00665408)[iVar6] + 0x2c + iVar10) = bVar1;
      }
      pbVar8 = pbVar9 + -uVar7;
    }
  }
  else {
    pbVar8 = pbVar8 + 1;
  }
  iVar3 = MultiByteToWideChar(0xfde9,0,param_2,(int)pbVar8 - (int)param_2,param_4,param_5);
  if (iVar3 == 0) {
    DVar5 = GetLastError();
    ___acrt_errno_map_os_error(DVar5);
    return -1;
  }
  pbVar9 = (byte *)((&DAT_00665408)[iVar6] + 0x2d + iVar10);
  *pbVar9 = *pbVar9 ^ ((iVar3 != (int)pbVar8 - (int)param_2) * '\x02' ^
                      *(byte *)((&DAT_00665408)[iVar6] + 0x2d + iVar10)) & 2;
  return iVar3 * 2;
}


// ===== D1 FUN_00436810 @ 00436810

undefined4 __fastcall FUN_00436810(undefined4 param_1)

{
  if (DAT_006659d4 == 0) {
    DAT_006659d4 = 1;
    FUN_004368d0(param_1);
    DAT_006659d4 = 0;
    FUN_0043ecc0(&DAT_006253a0,0);
  }
  return 0;
}


// ===== D1 FUN_00436850 @ 00436850

undefined4 __fastcall FUN_00436850(undefined4 param_1)

{
  if (DAT_006659d0 == 0) {
    DAT_006659d0 = 1;
    FUN_004379f0(param_1);
    DAT_006659d0 = 0;
    FUN_0043ecc0(&DAT_006253a0,0);
  }
  return 0;
}


// ===== D1 FUN_00436890 @ 00436890

undefined4 __fastcall FUN_00436890(undefined4 param_1)

{
  if (DAT_006659cc == 0) {
    DAT_006659cc = 1;
    FUN_004371c0(param_1);
    DAT_006659cc = 0;
    FUN_0043ecc0(&DAT_006253a0,0);
  }
  return 0;
}


// ===== D1 common_ftell_nolock<__int64> @ 005c06aa

/* Library Function - Single Match
    __int64 __cdecl common_ftell_nolock<__int64>(class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

__int64 __cdecl common_ftell_nolock<__int64>(FILE *param_1)

{
  char cVar1;
  int *piVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int unaff_EDI;
  uint uVar8;
  uint uVar9;
  bool bVar10;
  longlong lVar11;
  __int64 _Var12;
  longlong lVar13;
  
  if (param_1 == (FILE *)0x0) {
    piVar2 = __errno();
    *piVar2 = 0x16;
    FUN_005bb872();
    return -1;
  }
  uVar3 = __fileno(param_1);
  if ((int)param_1->_base < 0) {
    param_1->_base = (char *)0x0;
  }
  lVar11 = __lseeki64(uVar3,0x100000000,unaff_EDI);
  if (((int)((ulonglong)lVar11 >> 0x20) != 0 && -1 < lVar11) || (-1 < lVar11)) {
    if ((param_1->_flag & 0xc0U) == 0) {
      return lVar11 - (int)param_1->_base;
    }
    iVar4 = (int)uVar3 >> 6;
    iVar5 = (uVar3 & 0x3f) * 0x30;
    cVar1 = *(char *)(iVar5 + 0x29 + (&DAT_00665408)[iVar4]);
    uVar3 = (int)param_1->_ptr - param_1->_cnt;
    iVar7 = (int)uVar3 >> 0x1f;
    if ((param_1->_flag & 3U) == 0) {
      if (((uint)param_1->_flag >> 2 & 1) == 0) {
        piVar2 = __errno();
        *piVar2 = 0x16;
        goto LAB_005c07f7;
      }
    }
    else {
      if ((cVar1 == '\x01') && ((*(byte *)(iVar5 + 0x2d + (&DAT_00665408)[iVar4]) & 2) != 0)) {
        _Var12 = common_ftell_translated_utf8_nolock(param_1,lVar11);
        return _Var12;
      }
      if (((*(byte *)(iVar5 + 0x28 + (&DAT_00665408)[iVar4]) & 0x80) != 0) &&
         (uVar8 = ~-(uint)(param_1->_ptr < (char *)param_1->_cnt) &
                  (int)param_1->_ptr - param_1->_cnt, uVar8 != 0)) {
        pcVar6 = (char *)param_1->_cnt;
        uVar9 = 0;
        do {
          if (*pcVar6 == '\n') {
            bVar10 = 0xfffffffe < uVar3;
            uVar3 = uVar3 + 1;
            iVar7 = iVar7 + (uint)bVar10;
          }
          pcVar6 = pcVar6 + 1;
          uVar9 = uVar9 + 1;
        } while (uVar9 != uVar8);
      }
    }
    lVar13 = CONCAT44(iVar7,uVar3);
    if (lVar11 != 0) {
      if ((param_1->_flag & 1U) == 0) {
        if (cVar1 == '\x01') {
          lVar13 = __alldiv(uVar3,iVar7,2,0);
        }
        lVar13 = lVar11 + lVar13;
      }
      else {
        lVar13 = common_ftell_read_mode_nolock(param_1,lVar11,uVar3,iVar7);
      }
    }
  }
  else {
LAB_005c07f7:
    lVar13 = -1;
  }
  return lVar13;
}


// ===== D2 FUN_0040a4a0 @ 0040a4a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_0040a4a0(CWnd *param_1)

{
  int *piVar1;
  LPCWSTR pWVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  BOOL BVar6;
  HDC pHVar7;
  CDC *pCVar8;
  undefined4 *puVar9;
  long lVar10;
  int iVar11;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  float fVar12;
  float fVar13;
  int local_804;
  int local_800;
  LPCWSTR local_7fc;
  int local_7f8;
  tagRECT local_7f4;
  WCHAR local_7e4 [1000];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d6c77;
  local_10 = ExceptionList;
  uVar3 = DAT_00659ffc ^ (uint)(local_7e4 + 0x3f0);
  ExceptionList = &local_10;
  local_14 = uVar3;
  GetModuleFileNameW((HMODULE)0x0,local_7e4,1000);
  FUN_0043e990(local_7e4);
  local_8 = 0;
  iVar4 = FUN_005b8284(local_7f8,0x5c,uVar3);
  if (iVar4 == 0) {
    iVar4 = -1;
  }
  else {
    iVar4 = iVar4 - local_7f8 >> 1;
  }
  uVar5 = FUN_0043d400(&local_800,iVar4 + 1);
  local_8._0_1_ = 1;
  FUN_0043ed70(uVar5);
  local_8 = (uint)local_8._1_3_ << 8;
  LOCK();
  piVar1 = (int *)(local_800 + -4);
  iVar4 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar4 + -1 < 1) {
    (**(code **)(**(int **)(local_800 + -0x10) + 4))((undefined4 *)(local_800 + -0x10));
  }
  SHGetFolderPathW(0,0x1a,0,0,local_7e4);
  FUN_0043e990(local_7e4);
  local_8._0_1_ = 2;
  uVar5 = FUN_0043e310(&local_800,&local_804,L"\\GamingMouseData20251021E");
  local_8._0_1_ = 3;
  FUN_0043ed70(uVar5);
  local_8 = CONCAT31(local_8._1_3_,2);
  LOCK();
  piVar1 = (int *)(local_800 + -4);
  iVar4 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar4 + -1 < 1) {
    (**(code **)(**(int **)(local_800 + -0x10) + 4))((undefined4 *)(local_800 + -0x10));
  }
  BVar6 = PathIsDirectoryW(DAT_009c17ec);
  if (BVar6 == 0) {
    CreateDirectoryW(DAT_009c17ec,(LPSECURITY_ATTRIBUTES)0x0);
  }
  FUN_0043e110(&DAT_006253a4,1);
  FUN_0043e310(&local_7fc,&DAT_009c17ec,L"config");
  local_8 = CONCAT31(local_8._1_3_,4);
  BVar6 = PathIsDirectoryW(local_7fc);
  if (BVar6 == 0) {
    CreateDirectoryW(local_7fc,(LPSECURITY_ATTRIBUTES)0x0);
  }
  *(undefined4 *)(param_1 + 0xe17a8) = 1;
  iVar4 = GetSystemMetrics(0x10);
  *(int *)(param_1 + 0xd6ec8) = iVar4;
  iVar4 = GetSystemMetrics(0x11);
  *(int *)(param_1 + 0xd6ecc) = iVar4;
  DAT_0065a994 = 1.0;
  pHVar7 = GetDC(*(HWND *)(param_1 + 0x20));
  pCVar8 = CDC::FromHandle(pHVar7);
  pHVar7 = (HDC)0x0;
  if (pCVar8 != (CDC *)0x0) {
    pHVar7 = *(HDC *)(pCVar8 + 4);
  }
  iVar4 = GetDeviceCaps(pHVar7,0x58);
  _DAT_0065a990 = (float)((double)iVar4 / _DAT_0062fe58);
  FUN_0042ef90();
  FUN_0042e5f0();
  FUN_0042f4a0();
  FUN_004089f0();
  local_7f4.left = 0;
  local_7f4.top = 0;
  local_7f4.right = 0;
  local_7f4.bottom = 0;
  GetClientRect(*(HWND *)(param_1 + 0x20),&local_7f4);
  (**(code **)(*(int *)param_1 + 0x194))
            (local_7f4.left,local_7f4.top,local_7f4.right,local_7f4.bottom);
  FUN_00480860();
  SendMessageW(*(HWND *)(param_1 + 0x20),0x80,1,*(LPARAM *)(param_1 + 0x1d8));
  SendMessageW(*(HWND *)(param_1 + 0x20),0x80,0,*(LPARAM *)(param_1 + 0x1d8));
  fVar13 = DAT_0065a994 * _DAT_006300d4;
  if ((float)*(int *)(param_1 + 0xd6ec8) <= fVar13) {
    iVar4 = 0;
  }
  else {
    iVar4 = (int)(((float)*(int *)(param_1 + 0xd6ec8) - fVar13) * DAT_0062fe30);
  }
  fVar12 = DAT_0065a994 * _DAT_006300b0;
  if ((float)*(int *)(param_1 + 0xd6ecc) <= fVar12) {
    iVar11 = 0;
  }
  else {
    iVar11 = (int)(((float)*(int *)(param_1 + 0xd6ecc) - fVar12) * DAT_0062fe30);
  }
  CWnd::SetWindowPos(param_1,(CWnd *)0x0,iVar4,iVar11,(int)fVar13,(int)fVar12,0x40);
  _DAT_006659c4 = 0;
  _DAT_006659c8 = 0;
  DAT_006659a4 = 0;
  DAT_006659a8 = 0;
  DAT_006659ac = 0;
  DAT_006659b0 = 0;
  *(undefined4 *)(param_1 + 0xd6ed0) = 2;
  DAT_006659b4 = 0;
  uRam006659b8 = 0;
  uRam006659bc = 0;
  uRam006659c0 = 0;
  *(undefined4 *)(param_1 + 0xe16e0) = 0;
  *(undefined4 *)(param_1 + 0xe16e4) = 0;
  *(undefined4 *)(param_1 + 0xe16e8) = 0;
  *(undefined4 *)(param_1 + 0xe16ec) = 0;
  *(undefined4 *)(param_1 + 0xe16f0) = 0;
  *(undefined4 *)(param_1 + 0xe16f4) = 0;
  *(undefined4 *)(param_1 + 0xe1770) = 0;
  param_1[0xe1784] = (CWnd)0x1;
  *(undefined4 *)(param_1 + 0xe1788) = 0;
  param_1[0xe178c] = (CWnd)0x64;
  *(undefined4 *)(param_1 + 0xe1790) = 0;
  *(undefined4 *)(param_1 + 0xe1794) = 0;
  *(undefined4 *)(param_1 + 0xe1798) = 0;
  *(undefined4 *)(param_1 + 0xe179c) = 0;
  *(undefined4 *)(param_1 + 0x204) = 0;
  *(undefined4 *)(param_1 + 0x208) = 0;
  *(undefined4 *)(param_1 + 0x20c) = 0;
  *(undefined4 *)(param_1 + 0x210) = 0;
  *(undefined4 *)(param_1 + 0x214) = 0;
  *(undefined4 *)(param_1 + 0xe17a4) = 0;
  DAT_00665978 = 0;
  *(undefined4 *)(param_1 + 0xe16fc) = 0;
  *(undefined4 *)(param_1 + 0xe1700) = 0;
  FUN_0043ecc0(&DAT_006253a0,0);
  FUN_0043ecc0(&DAT_006253a0,0);
  FUN_0043ecc0(&DAT_006253a0,0);
  FUN_0043ecc0(&DAT_006253a0,0);
  *(undefined4 *)(param_1 + 0xe17ac) = 0;
  *(undefined4 *)(param_1 + 0xe17b0) = 0;
  *(undefined4 *)(param_1 + 0xe17b4) = 0;
  *(undefined4 *)(param_1 + 0xe17b8) = 0;
  ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
            (this,(char *)(param_1 + 0xe17c0),L"%.4x",0x4f3);
  FUN_0043bbb0();
  puVar9 = (undefined4 *)FUN_0043ee30(DAT_009c17f4 + -0x10);
  lVar10 = _wcstol((wchar_t *)(puVar9 + 4),(wchar_t **)0x0,10);
  LOCK();
  piVar1 = puVar9 + 3;
  iVar4 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar4 + -1 < 1) {
    (**(code **)(*(int *)*puVar9 + 4))(puVar9);
  }
  *(long *)(param_1 + 0xe1778) = lVar10;
  if (lVar10 == 1) {
    CWnd::ShowWindow(param_1,6);
  }
  if (*(int *)(param_1 + 0xe1778) != 0) {
    *(undefined4 *)(param_1 + 0xe16f8) = 0;
  }
  else {
    *(undefined4 *)(param_1 + 0xe16f8) = 1;
  }
  DAT_00665978 = (uint)(*(int *)(param_1 + 0xe1778) == 0);
  FUN_0042fe10();
  FUN_00435920();
  FUN_00439600();
  FUN_00435b70();
  if ((*(int *)(param_1 + 500) != 0) && (*(int *)(param_1 + 0x260) != 0)) {
    *(undefined4 *)(param_1 + 0x260) = 0;
    FUN_0042fe10();
  }
  *(undefined4 *)(param_1 + 0x268) = 0;
  FUN_00480a50(0x16c);
  SetTimer(*(HWND *)(param_1 + 0x20),0x28,100,(TIMERPROC)0x0);
  SetTimer(*(HWND *)(param_1 + 0x20),0x50,2000,(TIMERPROC)0x0);
  local_8._0_1_ = 2;
  LOCK();
  pWVar2 = local_7fc + -2;
  iVar4 = *(int *)pWVar2;
  *(int *)pWVar2 = *(int *)pWVar2 + -1;
  UNLOCK();
  if (iVar4 + -1 < 1) {
    (**(code **)(**(int **)(local_7fc + -8) + 4))(local_7fc + -8);
  }
  local_8 = (uint)local_8._1_3_ << 8;
  LOCK();
  piVar1 = (int *)(local_804 + -4);
  iVar4 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar4 + -1 < 1) {
    (**(code **)(**(int **)(local_804 + -0x10) + 4))((undefined4 *)(local_804 + -0x10));
  }
  local_8 = 0xffffffff;
  LOCK();
  piVar1 = (int *)(local_7f8 + -4);
  iVar4 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar4 + -1 < 1) {
    (**(code **)(**(int **)(local_7f8 + -0x10) + 4))((undefined4 *)(local_7f8 + -0x10));
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_7e4 + 0x3f0));
  return;
}


// ===== D2 FUN_00422ee0 @ 00422ee0

undefined4 __thiscall FUN_00422ee0(CWnd *param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 2) {
    FUN_00422f40();
    CWnd::ShowWindow(param_1,0);
  }
  return 0;
}


// ===== D2 FUN_00422f10 @ 00422f10

undefined4 __thiscall FUN_00422f10(int param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 2) {
    *(undefined4 *)(param_1 + 0xe16e0) = 1;
    *(undefined4 *)(param_1 + 0xe16e4) = 1;
    FUN_00422f40();
  }
  return 0;
}


// ===== D2 FUN_0043c010 @ 0043c010

void __thiscall FUN_0043c010(CWnd *param_1,UINT_PTR param_2)

{
  int iVar1;
  int iVar2;
  CWnd CVar3;
  char cVar4;
  int *piVar5;
  int iVar6;
  RECT *pRVar7;
  CWnd *pCVar8;
  LPWSTR pWVar9;
  undefined4 *puVar10;
  undefined4 uVar11;
  int iVar12;
  CWnd *pCVar13;
  undefined1 auStack_726 [2];
  undefined1 *local_710 [447];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined1 *local_8;
  
  local_8 = (undefined1 *)0xffffffff;
  puStack_c = &LAB_005d9fe8;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_710 + 0x1c3);
  ExceptionList = &local_10;
  if (param_2 - 1 < 8) {
    KillTimer(*(HWND *)(param_1 + 0x20),param_2);
    piVar5 = (int *)FUN_004816f0();
    if (piVar5 != (int *)0x0) {
      if ((piVar5[0x1a] == 0) || (cVar4 = FUN_0043cdc0(), cVar4 == '\0')) {
        piVar5[0x1a] = 1;
      }
      else {
        piVar5[0x1a] = 0;
      }
      iVar6 = FUN_00446c00();
      *(char *)(iVar6 * 0x3ec + (uint)(byte)(&DAT_009c19f4)[iVar6 * 0x3ec] * 10 + param_2 + 0x9c1a0a
               ) = (char)piVar5[0x1a];
      pRVar7 = (RECT *)(**(code **)(*piVar5 + 0x14))();
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
    }
    *(undefined4 *)(param_1 + 0xe16e4) = 1;
    SetTimer(*(HWND *)(param_1 + 0x20),0x1e,0x14,(TIMERPROC)0x0);
    goto LAB_0043ca07;
  }
  if (param_2 == 0x14) {
    KillTimer(*(HWND *)(param_1 + 0x20),0x14);
    local_710[0] = auStack_726 + -10;
    FUN_0043ee30();
    local_710[0] = auStack_726 + -0xe;
    local_8 = (undefined1 *)0x0;
    FUN_0043ee30(DAT_009c2e70 + -0x10);
    local_8 = (undefined1 *)0xffffffff;
    FUN_00457970();
    local_8 = (undefined1 *)0x1;
LAB_0043c163:
    FUN_004935d9();
    local_8 = (undefined1 *)0xffffffff;
    FUN_00457b30();
    goto LAB_0043ca07;
  }
  if (param_2 != 0x50) {
    if (param_2 == 0x1e) {
      KillTimer(*(HWND *)(param_1 + 0x20),0x1e);
      FUN_00422f40();
      goto LAB_0043ca07;
    }
    if (param_2 == 0x28) {
      if (*(int *)(param_1 + 0xe16f8) == 0) {
        CWnd::ShowWindow(param_1,0);
      }
      goto LAB_0043ca07;
    }
    if (param_2 == 0x32) {
      if (*(int *)(param_1 + 0xe174c) == 0) {
        KillTimer(*(HWND *)(param_1 + 0x20),0x32);
        if (*(int **)(param_1 + 0xe1748) != (int *)0x0) {
          (**(code **)(**(int **)(param_1 + 0xe1748) + 0x60))();
          if (*(int **)(param_1 + 0xe1748) != (int *)0x0) {
            (**(code **)(**(int **)(param_1 + 0xe1748) + 4))();
          }
          *(undefined4 *)(param_1 + 0xe1748) = 0;
        }
      }
      else {
        *(int *)(param_1 + 0xe174c) = *(int *)(param_1 + 0xe174c) + -1;
      }
      goto LAB_0043ca07;
    }
    if (param_2 != 0x3c) {
      if (param_2 == 0x46) {
        KillTimer(*(HWND *)(param_1 + 0x20),0x46);
        *(undefined4 *)(param_1 + 0xe1770) = 0;
        FUN_0042fd20();
        FUN_00433340();
      }
      else if (param_2 == 0x6e) {
        if (*(int *)(param_1 + 0xe16f8) == 1) {
          if (100 < (byte)param_1[0xe178c]) {
            param_1[0xe178c] = (CWnd)0x0;
          }
          piVar5 = (int *)FUN_004816f0();
          if (piVar5 != (int *)0x0) {
            piVar5[0x1c] = piVar5[0x1c] + 0x19;
            if (100 < (uint)piVar5[0x1c]) {
              piVar5[0x1c] = 0x19;
            }
            iVar6 = *(int *)(param_1 + 0xe1788);
            *(CWnd *)(piVar5 + 0x19) = param_1[0xe178c];
            piVar5[0x18] = iVar6;
            pRVar7 = (RECT *)(**(code **)(*piVar5 + 0x14))();
            InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
          }
          piVar5 = (int *)FUN_004816f0();
          if (piVar5 != (int *)0x0) {
            FUN_0043e630();
            local_8 = (undefined1 *)0x11;
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      ((CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)
                       (uint)(byte)param_1[0xe178c],(char *)local_710);
            FUN_0043eea0();
            FUN_004087d0();
            (**(code **)(*piVar5 + 0x20))();
            pRVar7 = (RECT *)(**(code **)(*piVar5 + 0x14))();
            InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
            local_8 = (undefined1 *)0xffffffff;
            FUN_00408780();
          }
        }
      }
      else if (param_2 == 0x78) {
        KillTimer(*(HWND *)(param_1 + 0x20),0x78);
        *(undefined4 *)(param_1 + 0x208) = 0;
        FUN_00435b70();
      }
      goto LAB_0043ca07;
    }
    KillTimer(*(HWND *)(param_1 + 0x20),0x3c);
    CVar3 = param_1[0xe1768];
    if (CVar3 == (CWnd)0x0) {
      FUN_0049b1fd(1,&DAT_00624570,L".psf",0x1801,L"psf file(*.psf)|*.psf||");
      local_8 = (undefined1 *)0x4;
      FUN_0043e630();
      local_8._0_1_ = 5;
      pWVar9 = (LPWSTR)FUN_0043ebe0();
      GetCurrentDirectoryW(0x104,pWVar9);
      iVar6 = FUN_0049be64();
      *(undefined1 **)(iVar6 + 0x2c) = local_710[0];
      iVar6 = FUN_0049be64();
      *(undefined4 *)(iVar6 + 0x18) = 1;
      iVar6 = FUN_0049be64();
      *(undefined4 *)(iVar6 + 4) = *(undefined4 *)(param_1 + 0x20);
      puVar10 = (undefined4 *)FUN_0049be64();
      *puVar10 = 0x58;
      uVar11 = DAT_009c2e50;
      iVar6 = FUN_0049be64();
      *(undefined4 *)(iVar6 + 0x30) = uVar11;
      iVar6 = FUN_0049be64();
      *(undefined4 *)(iVar6 + 0x20) = 0x104;
      iVar6 = FUN_0049bbc2();
      if (iVar6 == 1) {
        FUN_0049be6b();
        local_8._0_1_ = 6;
        FUN_0043eea0();
        FUN_00431010();
        FUN_0042fd20();
        FUN_00433340();
        FUN_0042fe10();
LAB_0043c5a7:
        FUN_00408780();
      }
    }
    else {
      if (CVar3 != (CWnd)0x1) {
        if (CVar3 == (CWnd)0x2) {
          FUN_004631d0();
          local_8 = (undefined1 *)0xa;
          iVar6 = FUN_004935d9();
          if (iVar6 == 1) {
            FUN_0042fd20();
            FUN_00433340();
            FUN_0042fe10();
          }
          local_8 = (undefined1 *)0xffffffff;
          FUN_00463300();
          goto LAB_0043ca07;
        }
        if (CVar3 != (CWnd)0x3) {
          if (CVar3 == (CWnd)0x4) {
            iVar6 = FUN_00446cf0();
            *(int *)(param_1 + 0xe1750) = iVar6;
            if (iVar6 < 5) {
              uVar11 = FUN_00446de0();
              *(undefined4 *)(param_1 + 0xe1754) = uVar11;
              uVar11 = FUN_00446ed0();
              *(undefined4 *)(param_1 + 0xe1758) = uVar11;
              uVar11 = FUN_00446fc0();
              *(undefined4 *)(param_1 + 0xe175c) = uVar11;
              uVar11 = FUN_004470b0();
              *(undefined4 *)(param_1 + 0xe1760) = uVar11;
              uVar11 = FUN_004471a0();
              *(undefined4 *)(param_1 + 0xe1764) = uVar11;
              FUN_00456a10();
              local_8 = (undefined1 *)0xd;
              iVar6 = FUN_004935d9();
              if (iVar6 == 1) {
                FUN_0042fd20();
                FUN_00433340();
                FUN_0042fe10();
              }
              local_8 = (undefined1 *)0xffffffff;
              FUN_00456b50();
            }
          }
          else if (CVar3 == (CWnd)0x5) {
            FUN_0043e630();
            local_8 = (undefined1 *)0xe;
            FUN_0043eea0();
            local_8._0_1_ = 0xf;
            FUN_0043eea0(&DAT_009c2e70);
            local_8._0_1_ = 0xe;
            FUN_00457970();
            local_8 = (undefined1 *)CONCAT31(local_8._1_3_,0x10);
            FUN_004935d9();
            FUN_00457b30();
            local_8 = (undefined1 *)0xffffffff;
            FUN_00408780();
          }
          goto LAB_0043ca07;
        }
        iVar6 = FUN_00446c00();
        if (*(int *)(param_1 + 0xe176c) != iVar6) {
          uVar11 = FUN_00446cf0();
          *(undefined4 *)(param_1 + 0xe1750) = uVar11;
          pCVar8 = param_1 + 0xe1754;
          iVar6 = FUN_00446de0();
          *(int *)pCVar8 = iVar6;
          uVar11 = FUN_00446ed0();
          *(undefined4 *)(param_1 + 0xe1758) = uVar11;
          uVar11 = FUN_00446fc0();
          *(undefined4 *)(param_1 + 0xe175c) = uVar11;
          uVar11 = FUN_004470b0();
          *(undefined4 *)(param_1 + 0xe1760) = uVar11;
          uVar11 = FUN_004471a0();
          *(undefined4 *)(param_1 + 0xe1764) = uVar11;
          iVar6 = 0;
          do {
            if (*(int *)pCVar8 == *(int *)(param_1 + 0xe176c)) break;
            iVar6 = iVar6 + 1;
            pCVar8 = pCVar8 + 4;
          } while (iVar6 < 5);
          if (iVar6 < 4) {
            iVar12 = 4 - iVar6;
            iVar1 = iVar6 * 4;
            iVar2 = iVar6 * 4;
            iVar6 = iVar6 + iVar12;
            pCVar8 = param_1 + iVar1 + 0xe1758;
            pCVar13 = param_1 + iVar2 + 0xe1754;
            for (; iVar12 != 0; iVar12 = iVar12 + -1) {
              *(undefined4 *)pCVar13 = *(undefined4 *)pCVar8;
              pCVar8 = pCVar8 + 4;
              pCVar13 = pCVar13 + 4;
            }
          }
          *(undefined4 *)(param_1 + iVar6 * 4 + 0xe1754) = *(undefined4 *)(param_1 + 0xe176c);
          *(int *)(param_1 + 0xe1750) = *(int *)(param_1 + 0xe1750) + -1;
          FUN_00446d30();
          FUN_00446e20();
          FUN_00446f10();
          FUN_00447000();
          FUN_004470f0();
          FUN_004471e0();
          FUN_0042fd20();
          FUN_00433340();
          FUN_0042fe10();
          goto LAB_0043ca07;
        }
        FUN_0043eea0();
        local_8 = (undefined1 *)0xb;
        FUN_0043eea0(&DAT_009c2e70);
        local_8 = (undefined1 *)0xffffffff;
        FUN_00457970();
        local_8 = (undefined1 *)0xc;
        goto LAB_0043c163;
      }
      FUN_0049b1fd(0,&DAT_00624570,L".psf",0x1801,L"psf file(*.psf)|*.psf||");
      local_8 = (undefined1 *)0x7;
      FUN_0043e630();
      local_8._0_1_ = 8;
      pWVar9 = (LPWSTR)FUN_0043ebe0();
      GetCurrentDirectoryW(0x104,pWVar9);
      iVar6 = FUN_0049be64();
      *(undefined1 **)(iVar6 + 0x2c) = local_710[0];
      iVar6 = FUN_0049be64();
      *(undefined4 *)(iVar6 + 0x18) = 1;
      iVar6 = FUN_0049be64();
      *(undefined4 *)(iVar6 + 4) = *(undefined4 *)(param_1 + 0x20);
      puVar10 = (undefined4 *)FUN_0049be64();
      *puVar10 = 0x58;
      uVar11 = DAT_009c2e54;
      iVar6 = FUN_0049be64();
      *(undefined4 *)(iVar6 + 0x30) = uVar11;
      iVar6 = FUN_0049be64();
      *(undefined4 *)(iVar6 + 0x20) = 0x104;
      iVar6 = FUN_0049bbc2();
      if (iVar6 == 1) {
        FUN_0049be6b();
        local_8._0_1_ = 9;
        FUN_0043eea0();
        FUN_00432860();
        goto LAB_0043c5a7;
      }
    }
    FUN_00408780();
    local_8 = (undefined1 *)0xffffffff;
    FUN_0049b4c9();
    goto LAB_0043ca07;
  }
  KillTimer(*(HWND *)(param_1 + 0x20),0x50);
  piVar5 = (int *)FUN_004816f0();
  if ((DAT_00665958 == 0) && (*(int *)(param_1 + 0x23c) == 0)) {
    if (*(int *)(param_1 + 0x240) == 0) {
      iVar6 = FUN_00489915();
      local_8 = (undefined1 *)0x2;
      if (iVar6 == 0) {
        pCVar8 = (CWnd *)0x0;
      }
      else {
        local_710[0] = auStack_726 + -10;
        FUN_0043eea0();
        local_8._0_1_ = 3;
        FUN_0043eea0(&DAT_009c2e70);
        local_8 = (undefined1 *)CONCAT31(local_8._1_3_,2);
        pCVar8 = (CWnd *)FUN_00457970();
      }
      local_8 = (undefined1 *)0xffffffff;
      (**(code **)(*(int *)pCVar8 + 0x164))();
      CWnd::ShowWindow(pCVar8,1);
      SetWindowPos(*(HWND *)(pCVar8 + 0x20),(HWND)0xffffffff,0,0,0,0,3);
      goto LAB_0043ca07;
    }
    if (DAT_00665978 != 0) goto LAB_0043c1ed;
    if (DAT_00665964 == 2) goto LAB_0043ca07;
    DAT_00665964 = 2;
  }
  else {
LAB_0043c1ed:
    if (DAT_00665964 == 1) goto LAB_0043ca07;
    DAT_00665964 = 1;
  }
  if (piVar5 != (int *)0x0) {
    (**(code **)(*piVar5 + 0x24))();
    pRVar7 = (RECT *)(**(code **)(*piVar5 + 0x14))();
    InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar7,1);
  }
LAB_0043ca07:
  FUN_0048ca84();
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_710 + 0x1c3));
  return;
}


// ===== D2 FUN_0042eef0 @ 0042eef0

void __fastcall FUN_0042eef0(int param_1)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d960b;
  local_10 = ExceptionList;
  uVar1 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  uVar3 = uVar1;
  FUN_00467690();
  local_8 = 0;
  FUN_004935d9(uVar3);
  FUN_0042e5f0();
  iVar2 = FUN_0043bb00();
  if (iVar2 != 0) {
    *(undefined4 *)(param_1 + 0xe16e0) = 1;
    FUN_00422f40();
  }
  FUN_0042fe10();
  FUN_004677e0();
  ExceptionList = local_10;
  __security_check_cookie(uVar1 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D2 FUN_00435a20 @ 00435a20

void __thiscall FUN_00435a20(CWnd *param_1,int param_2,int param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  
  if (param_2 == 0x219) {
    if (param_3 == 0x8000) {
      if (((*(int *)(param_1 + 0x1f8) == 0) || (*(int *)(param_1 + 0x1fc) == 0)) ||
         (*(int *)(param_1 + 0x200) == 0)) {
        FUN_00435b70();
        *(undefined4 *)(param_1 + 0xe1794) = 0x13;
        if ((*(int *)(param_1 + 500) != 0) && (*(int *)(param_1 + 0x260) != 0)) {
          *(undefined4 *)(param_1 + 0x260) = 0;
          FUN_0042fe10();
        }
        FUN_0042fe10();
      }
    }
    else if ((param_3 == 0x8004) &&
            (((*(int *)(param_1 + 0x1f8) != 0 || (*(int *)(param_1 + 0x1fc) != 0)) ||
             (*(int *)(param_1 + 0x200) != 0)))) {
      FUN_00435b70();
      *(undefined4 *)(param_1 + 0xe1794) = 0x13;
      if (*(int *)(param_1 + 500) == 0) {
        if (DAT_0066595c == 0) {
          *(undefined4 *)(param_1 + 0x260) = 1;
          *(undefined4 *)(param_1 + 0xe16f8) = 0;
          CWnd::ShowWindow(param_1,0);
          puVar1 = &DAT_006659a4;
          do {
            if ((HWND)*puVar1 != (HWND)0x0) {
              SendMessageW((HWND)*puVar1,0x10,0,0);
            }
            puVar1 = puVar1 + 1;
          } while ((int)puVar1 < 0x6659cc);
          PostMessageW(*(HWND *)(param_1 + 0x20),0x12,0,0);
        }
        DAT_0066595c = 0;
      }
    }
  }
  FUN_0048ca39(param_2,param_3,param_4);
  return;
}


// ===== D2 ___acrt_stdio_flush_nolock @ 005bfe33

/* Library Function - Single Match
    ___acrt_stdio_flush_nolock
   
   Library: Visual Studio 2015 Release */

undefined4 ___acrt_stdio_flush_nolock(FILE *param_1)

{
  int *piVar1;
  int _FileHandle;
  uint uVar2;
  uint uVar3;
  char *_Buf;
  
  piVar1 = &param_1->_flag;
  if ((((byte)*piVar1 & 3) == 2) && ((*piVar1 & 0xc0U) != 0)) {
    _Buf = (char *)param_1->_cnt;
    uVar3 = (int)param_1->_ptr - (int)_Buf;
    param_1->_ptr = _Buf;
    param_1->_base = (char *)0x0;
    if (0 < (int)uVar3) {
      uVar2 = uVar3;
      _FileHandle = __fileno(param_1);
      uVar2 = __write(_FileHandle,_Buf,uVar2);
      if (uVar3 != uVar2) {
        LOCK();
        *piVar1 = *piVar1 | 0x10;
        UNLOCK();
        return 0xffffffff;
      }
      if (((uint)*piVar1 >> 2 & 1) != 0) {
        LOCK();
        *piVar1 = *piVar1 & 0xfffffffd;
        UNLOCK();
      }
    }
  }
  return 0;
}


// ===== D2 __fwrite_nolock @ 005c0c33

/* Library Function - Single Match
    __fwrite_nolock
   
   Library: Visual Studio 2015 Release */

size_t __cdecl __fwrite_nolock(void *_DstBuf,size_t _Size,size_t _Count,FILE *_File)

{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  char *pcVar4;
  char *pcVar5;
  char *local_c;
  char *local_8;
  
  if ((_Size != 0) && (_Count != 0)) {
    if ((_File != (FILE *)0x0) &&
       ((_DstBuf != (void *)0x0 && (_Count <= (uint)(0xffffffff / (ulonglong)_Size))))) {
      piVar1 = &_File->_flag;
      if ((*piVar1 & 0x4c0U) == 0) {
        local_8 = (char *)0x1000;
      }
      else {
        local_8 = (char *)_File->_bufsiz;
      }
      pcVar5 = (char *)(_Size * _Count);
      do {
        while( true ) {
          if (pcVar5 == (char *)0x0) {
            return _Count;
          }
          if ((_File->_flag & 0xc0U) != 0) break;
LAB_005c0ce7:
          if (local_8 <= pcVar5) {
            if (((_File->_flag & 0xc0U) != 0) &&
               (iVar2 = ___acrt_stdio_flush_nolock(_File), iVar2 != 0)) goto LAB_005c0d9e;
            if (local_8 == (char *)0x0) {
              local_c = pcVar5;
            }
            else {
              local_c = pcVar5 + -((uint)pcVar5 % (uint)local_8);
            }
            if (local_c == (char *)0xffffffff) {
              local_c = (char *)0xffffffff;
            }
            pcVar3 = _DstBuf;
            pcVar4 = local_c;
            iVar2 = __fileno(_File);
            pcVar3 = (char *)__write(iVar2,pcVar3,(uint)pcVar4);
            if (pcVar3 != (char *)0xffffffff) {
              pcVar4 = local_c;
              if (pcVar3 <= local_c) {
                pcVar4 = pcVar3;
              }
              pcVar5 = pcVar5 + -(int)pcVar4;
              if (local_c <= pcVar3) goto LAB_005c0d57;
            }
            goto LAB_005c0d95;
          }
          iVar2 = FUN_005cee40((int)*(char *)_DstBuf,_File);
          if (iVar2 == -1) goto LAB_005c0d9e;
          local_8 = (char *)_File->_bufsiz;
          _DstBuf = (void *)((int)_DstBuf + 1);
          pcVar5 = pcVar5 + -1;
          if ((int)local_8 < 1) {
            local_8 = (char *)0x1;
          }
        }
        local_c = _File->_base;
        if (local_c == (char *)0x0) goto LAB_005c0ce7;
        if ((int)local_c < 0) {
LAB_005c0d95:
          LOCK();
          *piVar1 = *piVar1 | 0x10;
          UNLOCK();
LAB_005c0d9e:
          return (uint)((int)(_Size * _Count) - (int)pcVar5) / _Size;
        }
        if (pcVar5 < local_c) {
          local_c = pcVar5;
        }
        FUN_005b8690(_File->_ptr,_DstBuf,local_c);
        _File->_base = _File->_base + -(int)local_c;
        pcVar5 = pcVar5 + -(int)local_c;
        _File->_ptr = local_c + (int)_File->_ptr;
        pcVar4 = local_c;
LAB_005c0d57:
        _DstBuf = (void *)((int)_DstBuf + (int)pcVar4);
      } while( true );
    }
    piVar1 = __errno();
    *piVar1 = 0x16;
    FUN_005bb872();
  }
  return 0;
}


// ===== D2 write_buffer_nolock<char> @ 005ceca0

/* Library Function - Single Match
    bool __cdecl write_buffer_nolock<char>(char,class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

bool __cdecl write_buffer_nolock<char>(undefined1 param_1,FILE *param_2)

{
  uint _FileHandle;
  undefined *puVar1;
  int iVar2;
  uint _MaxCharCount;
  int unaff_EDI;
  uint uVar3;
  char cVar4;
  longlong lVar5;
  
  _FileHandle = __fileno(param_2);
  if ((param_2->_flag & 0xc0U) == 0) {
    iVar2 = __write(_FileHandle,&param_1,1);
    cVar4 = '\x01' - (iVar2 != 1);
  }
  else {
    uVar3 = 0;
    _MaxCharCount = (int)param_2->_ptr - param_2->_cnt;
    param_2->_ptr = (char *)(param_2->_cnt + 1);
    param_2->_base = (char *)(param_2->_bufsiz + -1);
    if ((int)_MaxCharCount < 1) {
      if ((_FileHandle == 0xffffffff) || (_FileHandle == 0xfffffffe)) {
        puVar1 = &DAT_0065a208;
      }
      else {
        puVar1 = (undefined *)((_FileHandle & 0x3f) * 0x30 + (&DAT_00665408)[(int)_FileHandle >> 6])
        ;
      }
      if (((puVar1[0x28] & 0x20) != 0) &&
         (lVar5 = __lseeki64(_FileHandle,0x200000000,unaff_EDI), lVar5 == -1)) {
        LOCK();
        param_2->_flag = param_2->_flag | 0x10;
        UNLOCK();
        return true;
      }
    }
    else {
      uVar3 = __write(_FileHandle,(void *)param_2->_cnt,_MaxCharCount);
    }
    *(undefined1 *)param_2->_cnt = param_1;
    cVar4 = uVar3 == _MaxCharCount;
  }
  return (bool)cVar4;
}


// ===== D2 write_buffer_nolock<wchar_t> @ 005ced6c

/* Library Function - Single Match
    bool __cdecl write_buffer_nolock<wchar_t>(wchar_t,class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

bool __cdecl write_buffer_nolock<wchar_t>(undefined2 param_1,FILE *param_2)

{
  uint _FileHandle;
  undefined *puVar1;
  int iVar2;
  uint _MaxCharCount;
  int unaff_EDI;
  uint uVar3;
  char cVar4;
  longlong lVar5;
  
  _FileHandle = __fileno(param_2);
  if ((param_2->_flag & 0xc0U) == 0) {
    iVar2 = __write(_FileHandle,&param_1,2);
    cVar4 = '\x01' - (iVar2 != 2);
  }
  else {
    uVar3 = 0;
    _MaxCharCount = (int)param_2->_ptr - param_2->_cnt;
    param_2->_ptr = (char *)(param_2->_cnt + 2);
    param_2->_base = (char *)(param_2->_bufsiz + -2);
    if ((int)_MaxCharCount < 1) {
      if ((_FileHandle == 0xffffffff) || (_FileHandle == 0xfffffffe)) {
        puVar1 = &DAT_0065a208;
      }
      else {
        puVar1 = (undefined *)((_FileHandle & 0x3f) * 0x30 + (&DAT_00665408)[(int)_FileHandle >> 6])
        ;
      }
      if (((puVar1[0x28] & 0x20) != 0) &&
         (lVar5 = __lseeki64(_FileHandle,0x200000000,unaff_EDI), lVar5 == -1)) {
        LOCK();
        param_2->_flag = param_2->_flag | 0x10;
        UNLOCK();
        return true;
      }
    }
    else {
      uVar3 = __write(_FileHandle,(void *)param_2->_cnt,_MaxCharCount);
    }
    *(undefined2 *)param_2->_cnt = param_1;
    cVar4 = uVar3 == _MaxCharCount;
  }
  return (bool)cVar4;
}


// ===== D2 FUN_0045d9d0 @ 0045d9d0

undefined4 FUN_0045d9d0(int param_1)

{
  if (DAT_00667578 == 0) {
    DAT_00667578 = 1;
    FUN_0045da30(param_1 + 0x1e8,param_1 + 0x1ec);
    KillTimer(*(HWND *)(param_1 + 0x20),1);
    SetTimer(*(HWND *)(param_1 + 0x20),2,100,(TIMERPROC)0x0);
    DAT_00667578 = 0;
  }
  return 0;
}


// ===== D2 FUN_0041d960 @ 0041d960

void __thiscall FUN_0041d960(int *param_1,undefined4 param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_00;
  undefined1 auStackY_4e8 [128];
  undefined1 auStack_446 [2];
  undefined **local_438 [6];
  undefined1 local_420;
  undefined1 *local_41c;
  int *local_418;
  undefined1 *local_414;
  int local_410;
  int local_40c;
  int local_408;
  undefined1 *local_404;
  LPCWSTR local_400;
  int local_3fc;
  undefined1 *local_3f8;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d8a21;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  local_418 = param_1;
  if (param_3 == 2) {
    FUN_0043e310();
    local_8 = 0;
    piVar1 = (int *)FUN_004965dc();
    if (piVar1 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00();
    }
    local_3fc = (**(code **)(*piVar1 + 0xc))();
    local_3fc = local_3fc + 0x10;
    local_8._0_1_ = 1;
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format(this,(char *)&local_3fc);
    iVar2 = FUN_0041d380();
    if (iVar2 == 0) {
      local_404 = auStackY_4e8 + 0x90;
      local_3f8 = auStackY_4e8 + 0x90;
      FUN_0043ee30();
      local_3f8 = auStackY_4e8 + 0x8c;
      local_8._0_1_ = 0x11;
      FUN_0043ee30(DAT_009c2e70 + -0x10);
      local_8._0_1_ = 1;
      FUN_00457970();
      local_8._0_1_ = 0x12;
      FUN_004935d9();
      FUN_00457b30();
    }
    else {
      FUN_0043e310();
      local_8._0_1_ = 2;
      CStdioFile::CStdioFile((CStdioFile *)local_438);
      local_438[0] = CStdioFileEx::vftable;
      local_420 = 0;
      local_8._0_1_ = 3;
      piVar1 = (int *)FUN_004965dc();
      if (piVar1 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
        FUN_0043ee00();
      }
      iVar2 = (**(code **)(*piVar1 + 0xc))();
      local_8._0_1_ = 4;
      local_408 = iVar2 + 0x10;
      iVar3 = FUN_00441850();
      iVar2 = iVar2 + 0x10;
      if (iVar3 != 0) {
        iVar3 = FUN_00441920();
        FUN_0049acc0();
        iVar2 = local_408;
        if (iVar3 == 0) {
          local_404 = (undefined1 *)(local_438 + -6);
          local_3f8 = (undefined1 *)(local_438 + -6);
          FUN_0043ee30();
          local_3f8 = auStackY_4e8 + 0x94;
          local_8._0_1_ = 0xf;
          FUN_0043ee30();
          local_8._0_1_ = 4;
          FUN_00457970();
          local_8._0_1_ = 0x10;
          FUN_004935d9();
          FUN_00457b30();
          iVar2 = local_408;
        }
        else {
          local_400 = (LPCWSTR)(local_438 + -5);
          local_414 = (undefined1 *)(local_438 + -5);
          FUN_0043ee30();
          local_8._0_1_ = 5;
          FUN_0043e990();
          local_8._0_1_ = 4;
          iVar3 = FUN_0041d5c0();
          if (iVar3 == 0) {
            local_404 = (undefined1 *)(local_438 + -6);
            FUN_0043eea0();
            local_8._0_1_ = 0xd;
            FUN_0043eea0();
            local_8._0_1_ = 4;
            FUN_00457970();
            local_8._0_1_ = 0xe;
            FUN_004935d9();
            FUN_00457b30();
          }
          else {
            FUN_0043e310();
            local_8._0_1_ = 6;
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_00,(char *)&local_3fc,L"%s%s%s",
                       L"http://www.kzzi.com/work/KZZI_YL/software/Z1pro(523)/installer_V");
            local_414 = (undefined1 *)(local_438 + -6);
            FUN_0043eea0();
            local_41c = auStackY_4e8 + 0x94;
            local_8._0_1_ = 7;
            FUN_0043eea0();
            local_3f8 = auStackY_4e8 + 0x90;
            local_8._0_1_ = 8;
            FUN_0043eea0();
            local_8._0_1_ = 9;
            FUN_0043eea0(&DAT_009c2e70);
            local_8._0_1_ = 6;
            FUN_0045cd70();
            local_8._0_1_ = 10;
            iVar3 = FUN_004935d9();
            if (iVar3 == 1) {
              local_404 = (undefined1 *)(local_438 + -6);
              FUN_0043eea0();
              local_8._0_1_ = 0xb;
              FUN_0043eea0();
              local_8._0_1_ = 10;
              FUN_00457970();
              local_8._0_1_ = 0xc;
              FUN_004935d9();
              ShellExecuteW((HWND)0x0,L"open",local_400,(LPCWSTR)0x0,(LPCWSTR)0x0,1);
              (**(code **)(*local_418 + 0x180))();
              FUN_00457b30();
            }
            FUN_0045cff0();
            FUN_00408780();
          }
        }
      }
      local_8._0_1_ = 3;
      LOCK();
      piVar1 = (int *)(iVar2 + -4);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 + -1 < 1) {
        (**(code **)(**(int **)(iVar2 + -0x10) + 4))();
      }
      CStdioFile::~CStdioFile((CStdioFile *)local_438);
      local_8._0_1_ = 1;
      LOCK();
      piVar1 = (int *)(local_40c + -4);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 + -1 < 1) {
        (**(code **)(**(int **)(local_40c + -0x10) + 4))();
      }
    }
    local_8 = (uint)local_8._1_3_ << 8;
    LOCK();
    piVar1 = (int *)(local_3fc + -4);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 + -1 < 1) {
      (**(code **)(**(int **)(local_3fc + -0x10) + 4))();
    }
    local_8 = 0xffffffff;
    LOCK();
    piVar1 = (int *)(local_410 + -4);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 + -1 < 1) {
      (**(code **)(**(int **)(local_410 + -0x10) + 4))();
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D2 FUN_0046d090 @ 0046d090

int FUN_0046d090(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5)

{
  int iVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  uint uVar4;
  int *piVar5;
  undefined4 uVar6;
  int iVar7;
  byte *pbVar8;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_00;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_01;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_00;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_02;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_03;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_04;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_05;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_06;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_07;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_08;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_09;
  undefined4 extraout_ECX_01;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_02;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_03;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_10;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_11;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_12;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_13;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_14;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_15;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_16;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_17;
  undefined4 extraout_ECX_04;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_05;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_06;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *pCVar9;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_18;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_19;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_20;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_21;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_22;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_23;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_24;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_25;
  undefined4 extraout_ECX_07;
  undefined4 *puVar10;
  undefined4 *puVar11;
  undefined **local_74 [6];
  undefined1 local_5c;
  undefined1 local_58 [4];
  undefined1 local_54 [4];
  undefined1 local_50 [4];
  undefined1 local_4c [4];
  int local_48;
  int local_44;
  undefined4 *local_40;
  uint local_3c;
  undefined4 *local_38;
  uint local_34;
  undefined4 *local_30;
  undefined4 *local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  int local_1c;
  int local_18;
  byte local_13;
  byte local_12;
  byte local_11;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_005df940;
  local_10 = ExceptionList;
  uVar4 = DAT_00659ffc ^ (uint)(local_4c + 0x48);
  ExceptionList = &local_10;
  local_8 = 0;
  CStdioFile::CStdioFile((CStdioFile *)local_74);
  local_74[0] = CStdioFileEx::vftable;
  local_5c = 0;
  local_8._0_1_ = 1;
  local_44 = FUN_00441850(param_1,0x101001,0);
  if (local_44 != 0) {
    piVar5 = (int *)FUN_004965dc(uVar4);
    if (piVar5 == (int *)0x0) {
LAB_0046d10a:
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00(0x80004005);
    }
    local_18 = (**(code **)(*piVar5 + 0xc))();
    local_18 = local_18 + 0x10;
    local_8._0_1_ = 2;
    piVar5 = (int *)FUN_004965dc(uVar4);
    if (piVar5 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00(0x80004005);
    }
    local_1c = (**(code **)(*piVar5 + 0xc))();
    local_1c = local_1c + 0x10;
    local_8._0_1_ = 3;
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this,(char *)&local_18,L"[MacroLibrary]\n");
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_00,(char *)&local_18,L"MacroKeyIndex=%d\n",DAT_009c17e8);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_01,(char *)&local_18,
               L"Select Locaton:stage=%d;stage0Index=%d;stage1Index=%d;stage2Index=%d;\n",param_2,
               param_3,param_4,param_5);
    iVar7 = local_18;
    FUN_00441e60(local_18);
    local_20 = 0;
    local_2c = &DAT_00667730;
    do {
      puVar10 = local_2c;
      uVar6 = FUN_0043dac0(&local_40);
      local_8._0_1_ = 4;
      FUN_0043ed70(uVar6);
      local_8._0_1_ = 3;
      LOCK();
      piVar5 = local_40 + -1;
      iVar1 = *piVar5;
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      pCVar9 = extraout_ECX;
      if (iVar1 + -1 < 1) {
        (**(code **)(*(int *)local_40[-4] + 4))(local_40 + -4);
        pCVar9 = extraout_ECX_00;
      }
      if (*(int *)(local_1c + -0xc) != 0) {
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (pCVar9,(char *)&local_18,L"++++++++MacroItemName=%s\n",local_1c);
        FUN_00441e60(local_18);
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_02,(char *)&local_18,
                   L"MacroItemLocation:stage=%d;stage0Index=%d;stage1Index=%d;stage2Index=%d;\n",0,
                   local_20,0,0);
        FUN_00441e60(local_18);
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_03,(char *)&local_18,L"MacroItemIsFolder=%d\n",*puVar10);
        FUN_00441e60(local_18);
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_04,(char *)&local_18,L"MacroItemFolderIsOpen=%d\n",puVar10[1]);
        iVar7 = local_18;
        FUN_00441e60(local_18);
        uVar4 = puVar10[-1];
        local_24 = uVar4;
        if (uVar4 != 0) {
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_05,(char *)&local_18,L"MacroKeyIndex=%u\n",*(undefined4 *)(uVar4 + 4));
          FUN_00441e60(local_18);
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_06,(char *)&local_18,L"MacroKeyLoopType=%u\n",
                     (uint)*(byte *)(uVar4 + 0x3f8));
          FUN_00441e60(local_18);
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_07,(char *)&local_18,L"MacroKeyLoopNum=%u\n",
                     (uint)*(byte *)(uVar4 + 0x3f9));
          FUN_00441e60(local_18);
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_08,(char *)&local_18,L"MacroActionNum=%u\n",*(undefined4 *)(uVar4 + 8));
          FUN_00441e60(local_18);
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_09,(char *)&local_18,L"MacroCommandActionNum=%u\n",
                     (uint)*(byte *)(uVar4 + 0x3fa));
          FUN_00441e60(local_18);
          FUN_0043ecc0(L"AllAction=",10);
          uVar4 = 0;
          do {
            piVar5 = (int *)FUN_004965dc();
            if (piVar5 == (int *)0x0) goto LAB_0046d10a;
            local_28 = (**(code **)(*piVar5 + 0xc))();
            local_28 = local_28 + 0x10;
            local_8._0_1_ = 5;
            iVar7 = FUN_00443850(&local_48,uVar4);
            local_11 = *(byte *)(iVar7 + 3);
            iVar7 = FUN_00443850(&local_3c,uVar4);
            uVar2 = *(undefined1 *)(iVar7 + 2);
            iVar7 = FUN_00443850(&local_38,uVar4);
            uVar3 = *(undefined1 *)(iVar7 + 1);
            pbVar8 = (byte *)FUN_00443850(&local_34,uVar4);
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      ((CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)
                       CONCAT31((int3)((uint)extraout_ECX_01 >> 8),*pbVar8),(char *)&local_28,
                       L"%.2X%.2X%.2X%.2X",(uint)*pbVar8,uVar3,CONCAT21(0xffff,uVar2) & 0xff,
                       (uint)local_11);
            iVar7 = local_28;
            FUN_0043e110(local_28,*(undefined4 *)(local_28 + -0xc));
            local_8._0_1_ = 3;
            puVar10 = (undefined4 *)(iVar7 + -0x10);
            LOCK();
            piVar5 = (int *)(iVar7 + -4);
            iVar7 = *piVar5;
            *piVar5 = *piVar5 + -1;
            UNLOCK();
            if (iVar7 + -1 < 1) {
              (**(code **)(*(int *)*puVar10 + 4))(puVar10);
            }
            uVar4 = uVar4 + 1;
          } while (uVar4 < 0xfa);
          FUN_0043e110(&DAT_00624838,1);
          iVar7 = local_18;
          FUN_00441e60(local_18);
          puVar10 = local_2c;
        }
      }
      local_2c = puVar10 + 4;
      local_20 = local_20 + 1;
    } while (local_20 < 0x3c);
    local_20 = 0;
    local_38 = &DAT_00667af0;
    local_34 = 0;
    do {
      local_24 = 0;
      local_30 = local_38;
      do {
        uVar4 = local_24;
        puVar10 = local_30;
        uVar6 = FUN_0043dac0(&local_40);
        local_8._0_1_ = 6;
        FUN_0043ed70(uVar6);
        local_8._0_1_ = 3;
        LOCK();
        piVar5 = local_40 + -1;
        iVar1 = *piVar5;
        *piVar5 = *piVar5 + -1;
        UNLOCK();
        pCVar9 = extraout_ECX_02;
        if (iVar1 + -1 < 1) {
          (**(code **)(*(int *)local_40[-4] + 4))(local_40 + -4);
          pCVar9 = extraout_ECX_03;
        }
        if (*(int *)(local_1c + -0xc) != 0) {
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (pCVar9,(char *)&local_18,L"\t++++++++MacroItemName=%s\n",local_1c);
          FUN_00441e60(local_18);
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_10,(char *)&local_18,
                     L"\tMacroItemLocation:stage=%d;stage0Index=%d;stage1Index=%d;stage2Index=%d;\n"
                     ,1,local_20,uVar4,0);
          FUN_00441e60(local_18);
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_11,(char *)&local_18,L"\tMacroItemIsFolder=%d\n",*puVar10);
          FUN_00441e60(local_18);
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this_12,(char *)&local_18,L"\tMacroItemFolderIsOpen=%d\n",puVar10[1]);
          iVar7 = local_18;
          FUN_00441e60(local_18);
          iVar1 = puVar10[-1];
          local_28 = iVar1;
          if (iVar1 != 0) {
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_13,(char *)&local_18,L"\tMacroKeyIndex=%u\n",*(undefined4 *)(iVar1 + 4))
            ;
            FUN_00441e60(local_18);
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_14,(char *)&local_18,L"\tMacroKeyLoopType=%u\n",
                       (uint)*(byte *)(iVar1 + 0x3f8));
            FUN_00441e60(local_18);
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_15,(char *)&local_18,L"\tMacroKeyLoopNum=%u\n",
                       (uint)*(byte *)(iVar1 + 0x3f9));
            FUN_00441e60(local_18);
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_16,(char *)&local_18,L"\tMacroActionNum=%u\n",*(undefined4 *)(iVar1 + 8)
                      );
            FUN_00441e60(local_18);
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_17,(char *)&local_18,L"\tMacroCommandActionNum=%u\n",
                       (uint)*(byte *)(iVar1 + 0x3fa));
            FUN_00441e60(local_18);
            FUN_0043ecc0(L"\tAllAction=",0xb);
            uVar4 = 0;
            do {
              piVar5 = (int *)FUN_004965dc();
              if (piVar5 == (int *)0x0) goto LAB_0046d10a;
              iVar7 = (**(code **)(*piVar5 + 0xc))();
              local_2c = (undefined4 *)(iVar7 + 0x10);
              local_8._0_1_ = 7;
              iVar7 = FUN_00443850(&local_48,uVar4);
              local_11 = *(byte *)(iVar7 + 3);
              iVar7 = FUN_00443850(&local_3c,uVar4);
              uVar2 = *(undefined1 *)(iVar7 + 2);
              iVar7 = FUN_00443850(local_4c,uVar4);
              uVar3 = *(undefined1 *)(iVar7 + 1);
              pbVar8 = (byte *)FUN_00443850(local_50,uVar4);
              ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                        ((CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)
                         CONCAT31((int3)((uint)extraout_ECX_04 >> 8),*pbVar8),(char *)&local_2c,
                         L"%.2X%.2X%.2X%.2X",(uint)*pbVar8,uVar3,uVar2,(uint)local_11);
              puVar10 = local_2c;
              FUN_0043e110(local_2c,local_2c[-3]);
              local_8._0_1_ = 3;
              puVar11 = puVar10 + -4;
              LOCK();
              piVar5 = puVar10 + -1;
              iVar7 = *piVar5;
              *piVar5 = *piVar5 + -1;
              UNLOCK();
              if (iVar7 + -1 < 1) {
                (**(code **)(*(int *)*puVar11 + 4))(puVar11);
              }
              uVar4 = uVar4 + 1;
            } while (uVar4 < 0xfa);
            FUN_0043e110(&DAT_00624838,1);
            iVar7 = local_18;
            FUN_00441e60(local_18);
            puVar10 = local_30;
            uVar4 = local_24;
          }
        }
        local_24 = uVar4 + 1;
        local_30 = puVar10 + 4;
      } while (local_24 < 0x3c);
      local_34 = local_34 + 0x3c0;
      local_20 = local_20 + 1;
      local_38 = local_38 + 0xf0;
    } while (local_34 < 0xe100);
    local_28 = 0;
    local_40 = &DAT_00675bf0;
    local_3c = 0;
    do {
      local_24 = 0;
      local_2c = local_40;
      do {
        local_20 = 0;
        local_30 = local_2c;
        do {
          puVar10 = local_30;
          uVar6 = FUN_0043dac0(&local_48);
          local_8._0_1_ = 8;
          FUN_0043ed70(uVar6);
          local_8._0_1_ = 3;
          LOCK();
          piVar5 = (int *)(local_48 + -4);
          iVar1 = *piVar5;
          *piVar5 = *piVar5 + -1;
          UNLOCK();
          pCVar9 = extraout_ECX_05;
          if (iVar1 + -1 < 1) {
            (**(code **)(**(int **)(local_48 + -0x10) + 4))((undefined4 *)(local_48 + -0x10));
            pCVar9 = extraout_ECX_06;
          }
          iVar1 = local_1c;
          if (*(int *)(local_1c + -0xc) != 0) {
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (pCVar9,(char *)&local_18,L"\t\t++++++++MacroItemName=%s\n",local_1c);
            FUN_00441e60(local_18);
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_18,(char *)&local_18,
                       L"\t\tMacroItemLocation:stage=%d;stage0Index=%d;stage1Index=%d;stage2Index=%d;\n"
                       ,2,local_28,local_24,local_20);
            FUN_00441e60(local_18);
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_19,(char *)&local_18,L"\t\tMacroItemIsFolder=%d\n",*puVar10);
            FUN_00441e60(local_18);
            ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                      (this_20,(char *)&local_18,L"\t\tMacroItemFolderIsOpen=%d\n",puVar10[1]);
            iVar7 = local_18;
            FUN_00441e60(local_18);
            uVar4 = puVar10[-1];
            local_34 = uVar4;
            if (uVar4 != 0) {
              ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                        (this_21,(char *)&local_18,L"\t\tMacroKeyIndex=%u\n",
                         *(undefined4 *)(uVar4 + 4));
              FUN_00441e60(local_18);
              ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                        (this_22,(char *)&local_18,L"\t\tMacroKeyLoopType=%u\n",
                         (uint)*(byte *)(uVar4 + 0x3f8));
              FUN_00441e60(local_18);
              ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                        (this_23,(char *)&local_18,L"\t\tMacroKeyLoopNum=%u\n",
                         (uint)*(byte *)(uVar4 + 0x3f9));
              FUN_00441e60(local_18);
              ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                        (this_24,(char *)&local_18,L"\t\tMacroActionNum=%u\n",
                         *(undefined4 *)(uVar4 + 8));
              FUN_00441e60(local_18);
              ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                        (this_25,(char *)&local_18,L"\t\tMacroCommandActionNum=%u\n",
                         (uint)*(byte *)(uVar4 + 0x3fa));
              FUN_00441e60(local_18);
              FUN_0043ecc0(L"\t\tAllAction=",0xc);
              uVar4 = 0;
              do {
                piVar5 = (int *)FUN_004965dc();
                if (piVar5 == (int *)0x0) goto LAB_0046d10a;
                iVar7 = (**(code **)(*piVar5 + 0xc))();
                local_38 = (undefined4 *)(iVar7 + 0x10);
                local_8._0_1_ = 9;
                iVar7 = FUN_00443850(local_50,uVar4);
                local_11 = *(byte *)(iVar7 + 3);
                iVar7 = FUN_00443850(local_4c,uVar4);
                local_12 = *(byte *)(iVar7 + 2);
                iVar7 = FUN_00443850(local_54,uVar4);
                local_13 = *(byte *)(iVar7 + 1);
                pbVar8 = (byte *)FUN_00443850(local_58,uVar4);
                ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                          ((CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)
                           CONCAT31((int3)((uint)extraout_ECX_07 >> 8),*pbVar8),(char *)&local_38,
                           L"%.2X%.2X%.2X%.2X",(uint)*pbVar8,(uint)local_13,(uint)local_12,
                           (uint)local_11);
                puVar10 = local_38;
                FUN_0043e110(local_38,local_38[-3]);
                local_8._0_1_ = 3;
                puVar11 = puVar10 + -4;
                LOCK();
                piVar5 = puVar10 + -1;
                iVar7 = *piVar5;
                *piVar5 = *piVar5 + -1;
                UNLOCK();
                if (iVar7 + -1 < 1) {
                  (**(code **)(*(int *)*puVar11 + 4))(puVar11);
                }
                uVar4 = uVar4 + 1;
              } while (uVar4 < 0xfa);
              FUN_0043e110(&DAT_00624838,1);
              iVar7 = local_18;
              FUN_00441e60(local_18);
              puVar10 = local_30;
            }
          }
          local_30 = puVar10 + 4;
          local_20 = local_20 + 1;
        } while (local_20 < 0x3c);
        local_24 = local_24 + 1;
        local_2c = local_2c + 0xf0;
      } while (local_24 < 0x3c);
      local_3c = local_3c + 0xe100;
      local_28 = local_28 + 1;
      local_40 = local_40 + 0x3840;
    } while (local_3c < 0x34bc00);
    FUN_0049acc0();
    local_8._0_1_ = 2;
    puVar10 = (undefined4 *)(iVar1 + -0x10);
    LOCK();
    piVar5 = (int *)(iVar1 + -4);
    iVar1 = *piVar5;
    *piVar5 = *piVar5 + -1;
    UNLOCK();
    if (iVar1 + -1 < 1) {
      (**(code **)(*(int *)*puVar10 + 4))(puVar10);
    }
    local_8._0_1_ = 1;
    LOCK();
    piVar5 = (int *)(iVar7 + -4);
    iVar1 = *piVar5;
    *piVar5 = *piVar5 + -1;
    UNLOCK();
    if (iVar1 + -1 < 1) {
      (**(code **)(**(int **)(iVar7 + -0x10) + 4))((undefined4 *)(iVar7 + -0x10));
    }
  }
  iVar1 = local_44;
  CStdioFile::~CStdioFile((CStdioFile *)local_74);
  local_8 = 0xffffffff;
  LOCK();
  piVar5 = (int *)(param_1 + -4);
  iVar7 = *piVar5;
  *piVar5 = *piVar5 + -1;
  UNLOCK();
  if (iVar7 + -1 < 1) {
    (**(code **)(**(int **)(param_1 + -0x10) + 4))((undefined4 *)(param_1 + -0x10));
  }
  ExceptionList = local_10;
  return iVar1;
}


// ===== D2 FUN_00441e50 @ 00441e50

void FUN_00441e50(void)

{
  FUN_00441e60();
  return;
}


// ===== D2 FUN_00441f50 @ 00441f50

/* WARNING: Removing unreachable block (ram,0x00441ff3) */

void __thiscall FUN_00441f50(int param_1,char *param_2)

{
  undefined4 uVar1;
  int iVar2;
  ulong *puVar3;
  undefined1 local_114 [256];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005dc45b;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_114 + 0x110);
  ExceptionList = &local_10;
  if (param_2 == (char *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0049608a(local_14);
  }
  if (*(char *)(param_1 + 0x18) == '\0') {
    iVar2 = _fputs(param_2,*(FILE **)(param_1 + 0x14));
    if (iVar2 == 0xffff) {
      uVar1 = *(undefined4 *)(param_1 + 0xc);
      puVar3 = ___doserrno();
                    /* WARNING: Subroutine does not return */
      FUN_0049daba(0xd,*puVar3,uVar1);
    }
  }
  else {
    FUN_004423e0(param_2,3);
    local_8 = 0;
    FUN_00441e60(local_114);
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_114 + 0x110));
  return;
}


// ===== D2 FUN_00432860 @ 00432860

void FUN_00432860(int param_1,int param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  undefined4 uVar5;
  uint uVar6;
  undefined4 *puVar7;
  int iVar8;
  undefined1 *puVar9;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_00;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_01;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_02;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_03;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_04;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_05;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_06;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_07;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_08;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_09;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_00;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_10;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_01;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_02;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_11;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_03;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_12;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_13;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_14;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_15;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_04;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *pCVar10;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *extraout_ECX_05;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_16;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_17;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_18;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_19;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_20;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_21;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_22;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_23;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_24;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_25;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_26;
  undefined4 extraout_ECX_06;
  uint uVar11;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *pCVar12;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *pCVar13;
  wchar_t *pwVar14;
  undefined1 local_74 [4];
  undefined1 local_70 [4];
  undefined1 local_6c [4];
  undefined1 local_68 [4];
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  uint local_4c;
  undefined **local_48 [6];
  undefined1 local_30;
  byte local_2b;
  byte local_2a;
  byte local_29;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *local_28;
  uint local_24;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *local_20;
  int local_1c;
  int local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined **local_8;
  
  puStack_c = &LAB_005d9ae0;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_48 + 0x11);
  ExceptionList = &local_10;
  local_8 = (undefined **)0x0;
  iVar3 = FUN_0043ee30(param_2 + -0x10,local_14);
  iVar3 = iVar3 + 0x10;
  local_8._0_1_ = 1;
  local_50 = iVar3;
  CStdioFile::CStdioFile((CStdioFile *)local_48);
  local_48[0] = CStdioFileEx::vftable;
  local_30 = 0;
  local_8._0_1_ = 2;
  local_58 = FUN_00441850(iVar3,0x101001,0);
  if (local_58 != 0) {
    piVar4 = (int *)FUN_004965dc();
    if (piVar4 == (int *)0x0) {
LAB_004328f4:
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00(0x80004005);
    }
    local_18 = (**(code **)(*piVar4 + 0xc))();
    local_18 = local_18 + 0x10;
    local_8._0_1_ = 3;
    piVar4 = (int *)FUN_004965dc();
    if (piVar4 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00(0x80004005);
    }
    local_1c = (**(code **)(*piVar4 + 0xc))();
    local_1c = local_1c + 0x10;
    local_8 = (undefined **)CONCAT31(local_8._1_3_,4);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this,(char *)&local_18,L"[Setting]\n");
    FUN_00441e60(local_18);
    uVar11 = 0;
    local_20 = (CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)(param_1 * 0x3ec);
    do {
      uVar5 = FUN_00448c10(&local_28,uVar11,0);
      local_8._0_1_ = 5;
      FUN_0043ed70(uVar5);
      local_8._0_1_ = 4;
      LOCK();
      pCVar13 = local_28 + -4;
      iVar3 = *(int *)pCVar13;
      *(int *)pCVar13 = *(int *)pCVar13 + -1;
      UNLOCK();
      if (iVar3 + -1 < 1) {
        (**(code **)(**(int **)(local_28 + -0x10) + 4))(local_28 + -0x10);
      }
      FUN_0043e110(&DAT_00625264,1);
      piVar4 = (int *)FUN_00448c10(&local_4c,uVar11,1);
      local_8._0_1_ = 6;
      FUN_0043e110(*piVar4,*(undefined4 *)(*piVar4 + -0xc));
      local_8 = (undefined **)CONCAT31(local_8._1_3_,4);
      LOCK();
      piVar4 = (int *)(local_4c - 4);
      iVar3 = *piVar4;
      *piVar4 = *piVar4 + -1;
      UNLOCK();
      if (iVar3 + -1 < 1) {
        (**(code **)(**(int **)(local_4c - 0x10) + 4))((undefined4 *)(local_4c - 0x10));
      }
      FUN_0043e110(&DAT_00624838,1);
      FUN_00441e60(local_18);
      pCVar13 = local_20;
      uVar11 = uVar11 + 1;
    } while (uVar11 < 0x17);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_00,(char *)&local_18,L"DPIOffOnFlagValue=%.2X\n",(uint)(byte)local_20[0x9c1c1c])
    ;
    FUN_00441e60(local_18);
    uVar11 = 0;
    do {
      uVar6 = uVar11;
      if (7 < (int)uVar11) {
        uVar6 = 0;
      }
      uVar1 = uVar11 + 1;
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                ((CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)0x0,(char *)&local_18,
                 L"\tXYSetting%dValueX=%.4X\n",uVar1,
                 (uint)*(ushort *)(pCVar13 + (int)(&DAT_009c1c1e + uVar6 * 2)));
      FUN_00441e60(local_18);
      if (7 < (int)uVar11) {
        uVar11 = 0;
      }
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (local_20,(char *)&local_18,L"\tXYSetting%dValueY=%.4X\n",uVar1,
                 (uint)*(ushort *)(local_20 + (int)(&DAT_009c1c2e + uVar11 * 2)));
      FUN_00441e60(local_18);
      pCVar13 = local_20;
      uVar11 = uVar1;
    } while (uVar1 < 8);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_01,(char *)&local_18,L"\tCurrentDPILevelValue=%.2X\n",
               (uint)(byte)local_20[0x9c1c3e]);
    FUN_00441e60(local_18);
    uVar11 = 0;
    do {
      uVar6 = uVar11;
      if (7 < (int)uVar11) {
        uVar6 = 0;
      }
      uVar6 = *(uint *)(pCVar13 + (int)(&DAT_009c1c40 + uVar6 * 4));
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                ((CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)(uVar6 >> 8),
                 (char *)&local_18,L"\tDPILevelIndication%dValuer=%.2X%.2X%.2X\n",uVar11,
                 uVar6 & 0xff,uVar6 >> 8 & 0xff,uVar6 >> 0x10 & 0xff);
      FUN_00441e60(local_18);
      uVar11 = uVar11 + 1;
    } while (uVar11 < 8);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_02,(char *)&local_18,L"\tAngleSnapValue=%.2X\n",(uint)(byte)pCVar13[0x9c1c60]);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_03,(char *)&local_18,L"\tLiftDetectionValue=%.2X\n",
               (uint)(byte)pCVar13[0x9c1c61]);
    FUN_00441e60(local_18);
    puVar7 = (undefined4 *)FUN_0043dac0(&local_28);
    local_8._0_1_ = 7;
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_04,(char *)&local_18,L"PollingRateName=%s\n",*puVar7);
    local_8._0_1_ = 4;
    LOCK();
    pCVar10 = local_28 + -4;
    iVar3 = *(int *)pCVar10;
    *(int *)pCVar10 = *(int *)pCVar10 + -1;
    UNLOCK();
    if (iVar3 + -1 < 1) {
      (**(code **)(**(int **)(local_28 + -0x10) + 4))(local_28 + -0x10);
    }
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_05,(char *)&local_18,L"\tPollingRateValue=%.2X%.2X%.2X\n",
               (uint)(byte)pCVar13[0x9c19e8],(uint)(byte)pCVar13[0x9c19e9],
               (uint)(byte)pCVar13[0x9c19ea]);
    FUN_00441e60(local_18);
    pCVar12 = local_20;
    pCVar10 = local_20 + 0x9c19ec;
    puVar7 = (undefined4 *)FUN_00449320(&local_28);
    local_8._0_1_ = 8;
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_06,(char *)&local_18,L"Lighting1Name=%s\n",*puVar7);
    local_8 = (undefined **)CONCAT31(local_8._1_3_,4);
    LOCK();
    pCVar13 = local_28 + -4;
    iVar3 = *(int *)pCVar13;
    *(int *)pCVar13 = *(int *)pCVar13 + -1;
    UNLOCK();
    if (iVar3 + -1 < 1) {
      (**(code **)(**(int **)(local_28 + -0x10) + 4))(local_28 + -0x10);
    }
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_07,(char *)&local_18,L"\tLighting1ModeValue=%.2X%.2X%.2X\n",
               (uint)(byte)pCVar12[0x9c19f4],(uint)(byte)pCVar12[0x9c19f5],
               (uint)(byte)pCVar12[0x9c19f6]);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_08,(char *)&local_18,L"\tLighting1OffOn=%.2X\n",(uint)(byte)*pCVar10);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_09,(char *)&local_18,L"\tLighting1Speed=");
    iVar3 = 0;
    pCVar13 = extraout_ECX;
    do {
      if (iVar3 < 9) {
        pwVar14 = L"%.2X|";
      }
      else {
        pwVar14 = L"%.2X\n";
      }
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (pCVar13,(char *)&local_1c,pwVar14,(uint)(byte)pCVar12[(int)(&DAT_009c19f7 + iVar3)]
                );
      FUN_0043e110(local_1c,*(undefined4 *)(local_1c + -0xc));
      iVar3 = iVar3 + 1;
      pCVar13 = extraout_ECX_00;
    } while (iVar3 < 10);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_10,(char *)&local_18,L"\tLighting1Brightness=");
    iVar3 = 0;
    pCVar13 = extraout_ECX_01;
    do {
      if (iVar3 < 9) {
        pwVar14 = L"%.2X|";
      }
      else {
        pwVar14 = L"%.2X\n";
      }
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (pCVar13,(char *)&local_1c,pwVar14,(uint)(byte)pCVar12[(int)(&DAT_009c1a01 + iVar3)]
                );
      FUN_0043e110(local_1c,*(undefined4 *)(local_1c + -0xc));
      iVar3 = iVar3 + 1;
      pCVar13 = extraout_ECX_02;
    } while (iVar3 < 10);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_11,(char *)&local_18,L"\tLighting1ColorSelected=");
    local_24 = 10;
    pCVar12 = pCVar12 + 0x9c1a0b;
    pCVar13 = extraout_ECX_03;
    do {
      iVar3 = 0;
      do {
        if (iVar3 < 9) {
          pwVar14 = L"%.2X|";
        }
        else {
          pwVar14 = L"%.2X;";
        }
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (pCVar13,(char *)&local_1c,pwVar14,(uint)(byte)pCVar12[iVar3]);
        FUN_0043e110(local_1c,*(undefined4 *)(local_1c + -0xc));
        iVar3 = iVar3 + 1;
        pCVar13 = this_12;
      } while (iVar3 < 10);
      pCVar12 = pCVar12 + 10;
      local_24 = local_24 + -1;
    } while (local_24 != 0);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_12,(char *)&local_1c,&DAT_00624838);
    FUN_0043e110(local_1c,*(undefined4 *)(local_1c + -0xc));
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_13,(char *)&local_18,L"\tLighting1FixedColor=");
    local_24 = 10;
    pCVar13 = local_20 + 0x9c1a70;
    do {
      iVar3 = 0;
      do {
        pCVar10 = *(CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> **)pCVar13;
        if (iVar3 < 9) {
          pwVar14 = L"%.2X%.2X%.2X|";
        }
        else {
          pwVar14 = L"%.2X%.2X%.2X;";
        }
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (pCVar10,(char *)&local_1c,pwVar14,(uint)pCVar10 & 0xff,(uint)pCVar10 >> 8 & 0xff,
                   (uint)pCVar10 >> 0x10 & 0xff);
        FUN_0043e110(local_1c,*(undefined4 *)(local_1c + -0xc));
        iVar3 = iVar3 + 1;
        pCVar13 = pCVar13 + 4;
      } while (iVar3 < 10);
      local_24 = local_24 + -1;
    } while (local_24 != 0);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_14,(char *)&local_1c,&DAT_00624838);
    FUN_0043e110(local_1c,*(undefined4 *)(local_1c + -0xc));
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_15,(char *)&local_18,L"\tLighting1Direction=");
    pCVar13 = local_20;
    iVar3 = 0;
    pCVar10 = extraout_ECX_04;
    do {
      if (iVar3 < 9) {
        pwVar14 = L"%.2X|";
      }
      else {
        pwVar14 = L"%.2X\n";
      }
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (pCVar10,(char *)&local_1c,pwVar14,(uint)(byte)pCVar13[(int)(&DAT_009c1c00 + iVar3)]
                );
      iVar2 = local_1c;
      FUN_0043e110(local_1c,*(undefined4 *)(local_1c + -0xc));
      iVar3 = iVar3 + 1;
      pCVar10 = extraout_ECX_05;
    } while (iVar3 < 10);
    FUN_00441e60(local_18);
    puVar7 = (undefined4 *)FUN_00449b10(&local_28);
    local_8._0_1_ = 9;
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_16,(char *)&local_18,L"Lighting2Name=%s\n",*puVar7);
    iVar3 = local_50;
    local_8._0_1_ = 4;
    LOCK();
    pCVar10 = local_28 + -4;
    iVar8 = *(int *)pCVar10;
    *(int *)pCVar10 = *(int *)pCVar10 + -1;
    UNLOCK();
    if (iVar8 + -1 < 1) {
      (**(code **)(**(int **)(local_28 + -0x10) + 4))(local_28 + -0x10);
    }
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_17,(char *)&local_18,L"\tLighting2ModeValue=%.2X%.2X%.2X\n",
               (uint)(byte)pCVar13[0x9c1c10],(uint)(byte)pCVar13[0x9c1c11],
               (uint)(byte)pCVar13[0x9c1c12]);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_18,(char *)&local_18,L"\tLighting2OffOn=%.2X\n",(uint)(byte)pCVar13[0x9c1c0a]);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_19,(char *)&local_18,L"\tLighting2Speed=%.2X\n",(uint)(byte)pCVar13[0x9c1c13]);
    FUN_00441e60(local_18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this_20,(char *)&local_18,L"\tLighting2Brightness=%.2X\n",
               (uint)(byte)pCVar13[0x9c1c14]);
    FUN_00441e60(local_18);
    pCVar13 = *(CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> **)(pCVar13 + 0x9c1c18);
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (pCVar13,(char *)&local_18,L"\tLighting2FixedColor=%.2X%.2X%.2X\n",
               (uint)pCVar13 & 0xff,(uint)pCVar13 >> 8 & 0xff,(uint)pCVar13 >> 0x10 & 0xff);
    FUN_00441e60(local_18);
    local_24 = 0;
    local_28 = local_20 + 0x9c1930;
    do {
      pCVar13 = local_28;
      puVar7 = (undefined4 *)FUN_0043dac0(&local_5c);
      local_8._0_1_ = 10;
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this_21,(char *)&local_18,L"Key%uName=%s\n",local_24,*puVar7);
      local_8._0_1_ = 4;
      LOCK();
      piVar4 = (int *)(local_5c + -4);
      iVar8 = *piVar4;
      *piVar4 = *piVar4 + -1;
      UNLOCK();
      if (iVar8 + -1 < 1) {
        (**(code **)(**(int **)(local_5c + -0x10) + 4))((undefined4 *)(local_5c + -0x10));
      }
      FUN_00441e60(local_18);
      puVar7 = (undefined4 *)FUN_00449320(&local_60);
      local_8._0_1_ = 0xb;
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this_22,(char *)&local_18,L"\tKey%uURL=%s\n",local_24,*puVar7);
      local_8._0_1_ = 4;
      LOCK();
      piVar4 = (int *)(local_60 + -4);
      iVar8 = *piVar4;
      *piVar4 = *piVar4 + -1;
      UNLOCK();
      if (iVar8 + -1 < 1) {
        (**(code **)(**(int **)(local_60 + -0x10) + 4))((undefined4 *)(local_60 + -0x10));
      }
      FUN_00441e60(local_18);
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this_23,(char *)&local_18,L"\tKey%uValue=%.2X%.2X%.2X\n",local_24,
                 (uint)(byte)pCVar13[8],(uint)(byte)pCVar13[9],(uint)(byte)pCVar13[10]);
      FUN_00441e60(local_18);
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this_24,(char *)&local_18,L"\tMacroKeyIndex=%u\n",*(undefined4 *)(pCVar13 + 0xc));
      FUN_00441e60(local_18);
      pCVar13 = *(CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> **)(pCVar13 + 0x10);
      local_20 = pCVar13;
      puVar7 = (undefined4 *)FUN_0043dac0(&local_64);
      local_8._0_1_ = 0xc;
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this_25,(char *)&local_18,L"\tMacroKey%uName=%s\n",local_24,*puVar7);
      local_8._0_1_ = 4;
      LOCK();
      piVar4 = (int *)(local_64 + -4);
      iVar8 = *piVar4;
      *piVar4 = *piVar4 + -1;
      UNLOCK();
      if (iVar8 + -1 < 1) {
        (**(code **)(**(int **)(local_64 + -0x10) + 4))((undefined4 *)(local_64 + -0x10));
      }
      FUN_00441e60(local_18);
      ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                (this_26,(char *)&local_18,L"\t\tMacroActionNum=%u\n",*(undefined4 *)(pCVar13 + 8));
      FUN_00441e60(local_18);
      FUN_0043ecc0(L"\t\tAllAction=",0xc);
      local_4c = 0;
      do {
        uVar11 = local_4c;
        piVar4 = (int *)FUN_004965dc();
        if (piVar4 == (int *)0x0) goto LAB_004328f4;
        local_54 = (**(code **)(*piVar4 + 0xc))();
        local_54 = local_54 + 0x10;
        local_8._0_1_ = 0xd;
        iVar8 = FUN_00443850(local_68,uVar11);
        local_29 = *(byte *)(iVar8 + 3);
        iVar8 = FUN_00443850(local_6c,uVar11);
        local_2a = *(byte *)(iVar8 + 2);
        iVar8 = FUN_00443850(local_70,uVar11);
        local_2b = *(byte *)(iVar8 + 1);
        puVar9 = (undefined1 *)FUN_00443850(local_74,uVar11);
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  ((CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *)
                   CONCAT31((int3)((uint)extraout_ECX_06 >> 8),*puVar9),(char *)&local_54,
                   L"%.2X%.2X%.2X%.2X",*puVar9,(uint)local_2b,(uint)local_2a,(uint)local_29);
        iVar8 = local_54;
        FUN_0043e110(local_54,*(undefined4 *)(local_54 + -0xc));
        local_8._0_1_ = 4;
        puVar7 = (undefined4 *)(iVar8 + -0x10);
        LOCK();
        piVar4 = (int *)(iVar8 + -4);
        iVar8 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        if (iVar8 + -1 < 1) {
          (**(code **)(*(int *)*puVar7 + 4))(puVar7);
        }
        local_4c = local_4c + 1;
      } while (local_4c < 0xfa);
      FUN_0043e110(&DAT_00624838,1);
      iVar8 = local_18;
      FUN_00441e60(local_18);
      local_24 = local_24 + 1;
      local_28 = local_28 + 0x14;
    } while (local_24 < 9);
    FUN_0049acc0();
    puVar7 = (undefined4 *)(iVar2 + -0x10);
    local_8._0_1_ = 3;
    LOCK();
    piVar4 = (int *)(iVar2 + -4);
    iVar2 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar2 + -1 < 1) {
      (**(code **)(*(int *)*puVar7 + 4))(puVar7);
    }
    local_8._0_1_ = 2;
    puVar7 = (undefined4 *)(iVar8 + -0x10);
    LOCK();
    piVar4 = (int *)(iVar8 + -4);
    iVar2 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar2 + -1 < 1) {
      (**(code **)(*(int *)*puVar7 + 4))(puVar7);
    }
  }
  CStdioFile::~CStdioFile((CStdioFile *)local_48);
  local_8 = (undefined **)((uint)local_8._1_3_ << 8);
  LOCK();
  piVar4 = (int *)(iVar3 + -4);
  iVar2 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar2 + -1 < 1) {
    (**(code **)(**(int **)(iVar3 + -0x10) + 4))((undefined4 *)(iVar3 + -0x10));
  }
  local_8 = (undefined **)0xffffffff;
  LOCK();
  piVar4 = (int *)(param_2 + -4);
  iVar3 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar3 + -1 < 1) {
    (**(code **)(**(int **)(param_2 + -0x10) + 4))((undefined4 *)(param_2 + -0x10));
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_48 + 0x11));
  return;
}


// ===== D2 FUN_0042fb40 @ 0042fb40

int FUN_0042fb40(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  undefined4 *puVar5;
  uint uVar6;
  undefined **local_40 [6];
  undefined1 local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined **local_8;
  
  local_8 = (undefined **)0xffffffff;
  puStack_c = &LAB_005d9778;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0043e310(&local_1c,&DAT_009c17ec,L"config\\config.ini",DAT_00659ffc ^ (uint)(local_40 + 0xf));
  local_8 = (undefined **)0x0;
  CStdioFile::CStdioFile((CStdioFile *)local_40);
  local_40[0] = CStdioFileEx::vftable;
  local_28 = 0;
  local_8._0_1_ = 1;
  local_18 = FUN_00441850(local_1c,0x101001,0);
  if (local_18 != 0) {
    piVar3 = (int *)FUN_004965dc();
    if (piVar3 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00(0x80004005);
    }
    local_14 = (**(code **)(*piVar3 + 0xc))();
    local_14 = local_14 + 0x10;
    local_8._0_1_ = 2;
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
              (this,(char *)&local_14,L"[Setting]\n");
    FUN_00441e60(local_14);
    uVar6 = 0;
    do {
      uVar4 = FUN_00447290(&local_20,uVar6,0);
      local_8._0_1_ = 3;
      FUN_0043ed70(uVar4);
      local_8._0_1_ = 2;
      LOCK();
      piVar3 = (int *)(local_20 + -4);
      iVar1 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar1 + -1 < 1) {
        (**(code **)(**(int **)(local_20 + -0x10) + 4))((undefined4 *)(local_20 + -0x10));
      }
      FUN_0043e110(&DAT_00625264,1);
      piVar3 = (int *)FUN_00447290(&local_24,uVar6,1);
      local_8._0_1_ = 4;
      FUN_0043e110(*piVar3,*(undefined4 *)(*piVar3 + -0xc));
      local_8._0_1_ = 2;
      LOCK();
      piVar3 = (int *)(local_24 + -4);
      iVar1 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar1 + -1 < 1) {
        (**(code **)(**(int **)(local_24 + -0x10) + 4))((undefined4 *)(local_24 + -0x10));
      }
      FUN_0043e110(&DAT_00624838,1);
      iVar1 = local_14;
      FUN_00441e60(local_14);
      uVar6 = uVar6 + 1;
    } while (uVar6 < 0x11);
    FUN_0049acc0();
    local_8._0_1_ = 1;
    puVar5 = (undefined4 *)(iVar1 + -0x10);
    LOCK();
    piVar3 = (int *)(iVar1 + -4);
    iVar1 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar1 + -1 < 1) {
      (**(code **)(*(int *)*puVar5 + 4))(puVar5);
    }
  }
  iVar2 = local_18;
  CStdioFile::~CStdioFile((CStdioFile *)local_40);
  local_8 = (undefined **)0xffffffff;
  LOCK();
  piVar3 = (int *)(local_1c + -4);
  iVar1 = *piVar3;
  *piVar3 = *piVar3 + -1;
  UNLOCK();
  if (iVar1 + -1 < 1) {
    (**(code **)(**(int **)(local_1c + -0x10) + 4))((undefined4 *)(local_1c + -0x10));
  }
  ExceptionList = local_10;
  return iVar2;
}


// ===== D2 FUN_00441850 @ 00441850

void __thiscall FUN_00441850(int param_1,undefined4 param_2,uint param_3,undefined4 param_4)

{
  int *piVar1;
  int iVar2;
  undefined1 uVar3;
  uint uVar4;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d9c88;
  local_10 = ExceptionList;
  uVar4 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  FUN_0043e990(param_2);
  local_8 = 0;
  *(undefined1 *)(param_1 + 0x18) = 0;
  if ((param_3 & 0x100000) == 0) {
    if ((param_3 & 0x5001) == 0x4000) {
      uVar3 = FUN_00442020(uVar4);
      *(undefined1 *)(param_1 + 0x18) = uVar3;
    }
  }
  else {
    *(undefined1 *)(param_1 + 0x18) = 1;
  }
  if (*(char *)(param_1 + 0x18) != '\0') {
    param_3 = param_3 & 0xffffbfff | 0x8000;
  }
  local_8 = 0xffffffff;
  LOCK();
  piVar1 = (int *)(param_1 + -4);
  iVar2 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar2 + -1 < 1) {
    (**(code **)(**(int **)(param_1 + -0x10) + 4))((undefined4 *)(param_1 + -0x10));
  }
  FUN_0049ae53(param_2,param_3,param_4);
  ExceptionList = local_10;
  return;
}


// ===== D2 common_refill_and_read_nolock<char> @ 005ce56e

/* Library Function - Single Match
    int __cdecl common_refill_and_read_nolock<char>(class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

int __cdecl common_refill_and_read_nolock<char>(FILE *param_1)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  undefined *puVar6;
  void *_DstBuf;
  
  if (param_1 == (FILE *)0x0) {
    piVar2 = __errno();
    *piVar2 = 0x16;
    FUN_005bb872();
  }
  else if ((((uint)param_1->_flag >> 0xd & 1) != 0) && (((uint)param_1->_flag >> 0xc & 1) == 0)) {
    if (((uint)param_1->_flag >> 1 & 1) == 0) {
      LOCK();
      param_1->_flag = param_1->_flag | 1;
      UNLOCK();
      if ((param_1->_flag & 0x4c0U) == 0) {
        ___acrt_stdio_allocate_buffer_nolock(param_1);
      }
      param_1->_ptr = (char *)param_1->_cnt;
      uVar5 = param_1->_bufsiz;
      _DstBuf = (void *)param_1->_cnt;
      iVar3 = __fileno(param_1);
      pcVar4 = (char *)__read(iVar3,_DstBuf,uVar5);
      param_1->_base = pcVar4;
      pcVar4 = param_1->_base;
      if ((pcVar4 != (char *)0x0) && (pcVar4 != (char *)0xffffffff)) {
        if ((param_1->_flag & 6U) == 0) {
          iVar3 = __fileno(param_1);
          if ((iVar3 == -1) || (iVar3 = __fileno(param_1), iVar3 == -2)) {
            puVar6 = &DAT_0065a208;
          }
          else {
            iVar3 = __fileno(param_1);
            uVar5 = __fileno(param_1);
            puVar6 = (undefined *)((uVar5 & 0x3f) * 0x30 + (&DAT_00665408)[iVar3 >> 6]);
          }
          if ((puVar6[0x28] & 0x82) == 0x82) {
            LOCK();
            param_1->_flag = param_1->_flag | 0x20;
            UNLOCK();
          }
        }
        if (((param_1->_bufsiz == 0x200) && (((uint)param_1->_flag >> 6 & 1) != 0)) &&
           ((param_1->_flag & 0x100U) == 0)) {
          param_1->_bufsiz = 0x1000;
        }
        param_1->_base = param_1->_base + -1;
        bVar1 = *param_1->_ptr;
        param_1->_ptr = param_1->_ptr + 1;
        return (uint)bVar1;
      }
      LOCK();
      param_1->_flag = param_1->_flag | (uint)(pcVar4 != (char *)0x0) * 8 + 8;
      UNLOCK();
      param_1->_base = (char *)0x0;
    }
    else {
      LOCK();
      param_1->_flag = param_1->_flag | 0x10;
      UNLOCK();
    }
  }
  return -1;
}


// ===== D2 common_refill_and_read_nolock<wchar_t> @ 005ce6ef

/* Library Function - Single Match
    int __cdecl common_refill_and_read_nolock<wchar_t>(class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

int __cdecl common_refill_and_read_nolock<wchar_t>(FILE *param_1)

{
  int *piVar1;
  int iVar2;
  char *pcVar3;
  uint uVar4;
  undefined *puVar5;
  ushort uVar6;
  char cVar7;
  bool bVar8;
  void *_DstBuf;
  
  if (param_1 == (FILE *)0x0) {
    piVar1 = __errno();
    *piVar1 = 0x16;
    FUN_005bb872();
  }
  else if ((((uint)param_1->_flag >> 0xd & 1) != 0) && (((uint)param_1->_flag >> 0xc & 1) == 0)) {
    if (((uint)param_1->_flag >> 1 & 1) == 0) {
      LOCK();
      param_1->_flag = param_1->_flag | 1;
      UNLOCK();
      if ((param_1->_flag & 0x4c0U) == 0) {
        ___acrt_stdio_allocate_buffer_nolock(param_1);
      }
      bVar8 = param_1->_base != (char *)0x1;
      if (bVar8) {
        cVar7 = '\0';
      }
      else {
        cVar7 = *param_1->_ptr;
      }
      param_1->_ptr = (char *)param_1->_cnt;
      uVar4 = param_1->_bufsiz;
      _DstBuf = (void *)param_1->_cnt;
      iVar2 = __fileno(param_1);
      pcVar3 = (char *)__read(iVar2,_DstBuf,uVar4);
      param_1->_base = pcVar3;
      pcVar3 = param_1->_base;
      if (((pcVar3 != (char *)0x0) && (pcVar3 != (char *)0x1)) && (pcVar3 != (char *)0xffffffff)) {
        if ((param_1->_flag & 6U) == 0) {
          iVar2 = __fileno(param_1);
          if ((iVar2 == -1) || (iVar2 = __fileno(param_1), iVar2 == -2)) {
            puVar5 = &DAT_0065a208;
          }
          else {
            iVar2 = __fileno(param_1);
            uVar4 = __fileno(param_1);
            puVar5 = (undefined *)((uVar4 & 0x3f) * 0x30 + (&DAT_00665408)[iVar2 >> 6]);
          }
          if ((puVar5[0x28] & 0x82) == 0x82) {
            LOCK();
            param_1->_flag = param_1->_flag | 0x20;
            UNLOCK();
          }
        }
        if (((param_1->_bufsiz == 0x200) && (((uint)param_1->_flag >> 6 & 1) != 0)) &&
           (((uint)param_1->_flag >> 8 & 1) == 0)) {
          param_1->_bufsiz = 0x1000;
        }
        if (bVar8) {
          uVar6 = *(ushort *)param_1->_ptr;
          param_1->_base = param_1->_base + -2;
          param_1->_ptr = param_1->_ptr + 2;
        }
        else {
          uVar6 = CONCAT11((char)*(ushort *)param_1->_ptr,cVar7);
          param_1->_base = param_1->_base + -1;
          param_1->_ptr = param_1->_ptr + 1;
        }
        return (uint)uVar6;
      }
      LOCK();
      param_1->_flag = param_1->_flag | (uint)(pcVar3 != (char *)0x0) * 8 + 8;
      UNLOCK();
      param_1->_base = (char *)0x0;
    }
    else {
      LOCK();
      param_1->_flag = param_1->_flag | 0x10;
      UNLOCK();
    }
  }
  return 0xffff;
}


// ===== D2 _fread_s @ 005c0229

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _fread_s
   
   Library: Visual Studio 2015 Release */

size_t __cdecl _fread_s(void *_DstBuf,size_t _DstSize,size_t _ElementSize,size_t _Count,FILE *_File)

{
  int *piVar1;
  size_t sVar2;
  
  if ((_ElementSize != 0) && (_Count != 0)) {
    if (_File != (FILE *)0x0) {
      __lock_file(_File);
      sVar2 = __fread_nolock_s(_DstBuf,_DstSize,_ElementSize,_Count,_File);
      FUN_005c02b4();
      return sVar2;
    }
    if (_DstSize != 0xffffffff) {
      _memset(_DstBuf,0,_DstSize);
    }
    piVar1 = __errno();
    *piVar1 = 0x16;
    FUN_005bb872();
  }
  return 0;
}


// ===== D2 FUN_005c0b5e @ 005c0b5e

__int64 FUN_005c0b5e(void)

{
  __int64 _Var1;
  
  _Var1 = common_ftell_nolock<__int64>();
  return _Var1;
}


// ===== D2 common_ftell_nolock<long> @ 005c067f

/* WARNING: Removing unreachable block (ram,0x005c0693) */
/* Library Function - Single Match
    long __cdecl common_ftell_nolock<long>(class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

long __cdecl common_ftell_nolock<long>(undefined4 param_1)

{
  int *piVar1;
  long lVar2;
  __int64 _Var3;
  
  _Var3 = common_ftell_nolock<__int64>(param_1);
  lVar2 = (long)_Var3;
  if (0x7fffffff < _Var3) {
    piVar1 = __errno();
    *piVar1 = 0x16;
    lVar2 = -1;
  }
  return lVar2;
}


// ===== D3 FUN_0042ac00 @ 0042ac00

undefined4 __thiscall FUN_0042ac00(int param_1,undefined4 param_2,int param_3)

{
  if (param_3 == 2) {
    *(undefined4 *)(param_1 + 0xd6ec4) = 1;
    FUN_0042eef0(param_1);
  }
  return 0;
}


// ===== D3 ___acrt_stdio_end_temporary_buffering_nolock @ 005cb637

/* Library Function - Single Match
    ___acrt_stdio_end_temporary_buffering_nolock
   
   Library: Visual Studio 2015 Release */

void ___acrt_stdio_end_temporary_buffering_nolock(char param_1,undefined4 *param_2)

{
  uint *puVar1;
  
  if ((param_1 != '\0') && (puVar1 = param_2 + 3, (*puVar1 >> 9 & 1) != 0)) {
    ___acrt_stdio_flush_nolock(param_2);
    LOCK();
    *puVar1 = *puVar1 & 0xfffffd7f;
    UNLOCK();
    param_2[6] = 0;
    param_2[1] = 0;
    *param_2 = 0;
  }
  return;
}


// ===== D3 common_fseek_nolock @ 005c051e

/* Library Function - Single Match
    int __cdecl common_fseek_nolock(class __crt_stdio_stream,__int64,int)
   
   Library: Visual Studio 2015 Release */

int __cdecl common_fseek_nolock(undefined4 *param_1,uint param_2,int param_3,int param_4)

{
  bool bVar1;
  int *piVar2;
  int unaff_EDI;
  undefined8 uVar3;
  longlong lVar4;
  
  if (((uint)param_1[3] >> 0xd & 1) == 0) {
    piVar2 = __errno();
    *piVar2 = 0x16;
    return -1;
  }
  LOCK();
  param_1[3] = param_1[3] & 0xfffffff7;
  UNLOCK();
  bVar1 = common_fseek_binary_mode_read_only_fast_track_nolock(param_1,param_2,param_3,param_4);
  if (!bVar1) {
    if (param_4 == 1) {
      uVar3 = FUN_005c0b5e(param_1);
      param_3 = param_3 + (int)((ulonglong)uVar3 >> 0x20) + (uint)CARRY4(param_2,(uint)uVar3);
      param_4 = 0;
    }
    ___acrt_stdio_flush_nolock(param_1);
    param_1[2] = 0;
    *param_1 = param_1[1];
    if (((uint)param_1[3] >> 2 & 1) == 0) {
      if ((((byte)param_1[3] & 0x41) == 0x41) && (((uint)param_1[3] >> 8 & 1) == 0)) {
        param_1[6] = 0x200;
      }
    }
    else {
      LOCK();
      param_1[3] = param_1[3] & 0xfffffffc;
      UNLOCK();
    }
    lVar4 = __lseeki64_nolock(param_1[4],CONCAT44(param_4,param_3),unaff_EDI);
    if (lVar4 == -1) {
      return -1;
    }
  }
  return 0;
}


// ===== D3 __fclose_nolock @ 005bf915

/* Library Function - Single Match
    __fclose_nolock
   
   Library: Visual Studio 2015 Release */

int __cdecl __fclose_nolock(FILE *_File)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  if (_File == (FILE *)0x0) {
    piVar1 = __errno();
    *piVar1 = 0x16;
    FUN_005bb872();
    iVar2 = -1;
  }
  else {
    iVar2 = -1;
    if (((uint)_File->_flag >> 0xd & 1) != 0) {
      iVar2 = ___acrt_stdio_flush_nolock(_File);
      ___acrt_stdio_free_buffer_nolock(_File);
      iVar3 = __fileno(_File);
      iVar3 = __close(iVar3);
      if (iVar3 < 0) {
        iVar2 = -1;
      }
      else if (_File->_tmpfname != (char *)0x0) {
        FID_conflict__free(_File->_tmpfname);
        _File->_tmpfname = (char *)0x0;
      }
    }
    __acrt_stdio_free_stream(_File);
  }
  return iVar2;
}


// ===== D3 __fflush_nolock @ 005bfe99

/* Library Function - Single Match
    __fflush_nolock
   
   Library: Visual Studio 2015 Release */

int __cdecl __fflush_nolock(FILE *_File)

{
  int iVar1;
  
  if (_File == (FILE *)0x0) {
    iVar1 = common_flush_all(0);
    return iVar1;
  }
  iVar1 = ___acrt_stdio_flush_nolock(_File);
  if (iVar1 == 0) {
    if (((uint)_File->_flag >> 0xb & 1) != 0) {
      iVar1 = __fileno(_File);
      iVar1 = __commit(iVar1);
      if (iVar1 != 0) goto LAB_005bfeba;
    }
    iVar1 = 0;
  }
  else {
LAB_005bfeba:
    iVar1 = -1;
  }
  return iVar1;
}


// ===== D3 operator() @ 005be9b3

/* Library Function - Single Match
    public: int __thiscall <lambda_9a20e10065b92b5193c3597a66cba9d4>::operator()(void)const 
   
   Library: Visual Studio 2015 Release */

int __thiscall
<lambda_9a20e10065b92b5193c3597a66cba9d4>::operator()
          (<lambda_9a20e10065b92b5193c3597a66cba9d4> *this)

{
  size_t sVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  size_t sVar4;
  
  uVar2 = **(undefined4 **)this;
  uVar3 = ___acrt_stdio_begin_temporary_buffering_nolock(uVar2);
  sVar4 = __fwrite_nolock((void *)**(undefined4 **)(this + 4),1,**(size_t **)(this + 8),
                          (FILE *)**(undefined4 **)this);
  sVar1 = **(size_t **)(this + 8);
  ___acrt_stdio_end_temporary_buffering_nolock(uVar3,uVar2);
  return (sVar4 == sVar1) - 1;
}


// ===== D3 operator() @ 005c0bed

/* Library Function - Single Match
    public: unsigned int __thiscall <lambda_b51c0495177f500e782686251704ae76>::operator()(void)const
   
   
   Library: Visual Studio 2015 Release */

uint __thiscall
<lambda_b51c0495177f500e782686251704ae76>::operator()
          (<lambda_b51c0495177f500e782686251704ae76> *this)

{
  undefined4 uVar1;
  undefined1 uVar2;
  size_t sVar3;
  
  uVar1 = **(undefined4 **)this;
  uVar2 = ___acrt_stdio_begin_temporary_buffering_nolock(uVar1);
  sVar3 = __fwrite_nolock((void *)**(undefined4 **)(this + 4),**(size_t **)(this + 8),
                          **(size_t **)(this + 0xc),(FILE *)**(undefined4 **)this);
  ___acrt_stdio_end_temporary_buffering_nolock(uVar2,uVar1);
  return sVar3;
}


// ===== D3 common_flush_and_write_nolock<char> @ 005cea7a

/* Library Function - Single Match
    int __cdecl common_flush_and_write_nolock<char>(int,class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

int __cdecl common_flush_and_write_nolock<char>(uint param_1,FILE *param_2)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  FILE *pFVar4;
  
  iVar2 = __fileno(param_2);
  if ((param_2->_flag & 6U) == 0) {
    piVar3 = __errno();
    *piVar3 = 9;
  }
  else {
    if (((uint)param_2->_flag >> 0xc & 1) == 0) {
      if ((param_2->_flag & 1U) != 0) {
        param_2->_base = (char *)0x0;
        if (((uint)param_2->_flag >> 3 & 1) == 0) goto LAB_005ceaa4;
        param_2->_ptr = (char *)param_2->_cnt;
        LOCK();
        param_2->_flag = param_2->_flag & 0xfffffffe;
        UNLOCK();
      }
      LOCK();
      param_2->_flag = param_2->_flag | 2;
      UNLOCK();
      LOCK();
      param_2->_flag = param_2->_flag & 0xfffffff7;
      UNLOCK();
      param_2->_base = (char *)0x0;
      if (((param_2->_flag & 0x4c0U) == 0) &&
         (((pFVar4 = (FILE *)___acrt_iob_func(1), param_2 != pFVar4 &&
           (pFVar4 = (FILE *)___acrt_iob_func(2), param_2 != pFVar4)) ||
          (iVar2 = __isatty(iVar2), iVar2 == 0)))) {
        ___acrt_stdio_allocate_buffer_nolock(param_2);
      }
      bVar1 = write_buffer_nolock<char>(param_1,param_2);
      if (bVar1) {
        return param_1 & 0xff;
      }
      LOCK();
      param_2->_flag = param_2->_flag | 0x10;
      UNLOCK();
      return -1;
    }
    piVar3 = __errno();
    *piVar3 = 0x22;
  }
LAB_005ceaa4:
  LOCK();
  param_2->_flag = param_2->_flag | 0x10;
  UNLOCK();
  return -1;
}


// ===== D3 common_flush_and_write_nolock<wchar_t> @ 005ceb8b

/* Library Function - Single Match
    int __cdecl common_flush_and_write_nolock<wchar_t>(int,class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

int __cdecl common_flush_and_write_nolock<wchar_t>(uint param_1,FILE *param_2)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  FILE *pFVar4;
  
  iVar2 = __fileno(param_2);
  if ((param_2->_flag & 6U) == 0) {
    piVar3 = __errno();
    *piVar3 = 9;
  }
  else {
    if (((uint)param_2->_flag >> 0xc & 1) == 0) {
      if ((param_2->_flag & 1U) != 0) {
        param_2->_base = (char *)0x0;
        if (((uint)param_2->_flag >> 3 & 1) == 0) goto LAB_005cebb5;
        param_2->_ptr = (char *)param_2->_cnt;
        LOCK();
        param_2->_flag = param_2->_flag & 0xfffffffe;
        UNLOCK();
      }
      LOCK();
      param_2->_flag = param_2->_flag | 2;
      UNLOCK();
      LOCK();
      param_2->_flag = param_2->_flag & 0xfffffff7;
      UNLOCK();
      param_2->_base = (char *)0x0;
      if (((param_2->_flag & 0x4c0U) == 0) &&
         (((pFVar4 = (FILE *)___acrt_iob_func(1), param_2 != pFVar4 &&
           (pFVar4 = (FILE *)___acrt_iob_func(2), param_2 != pFVar4)) ||
          (iVar2 = __isatty(iVar2), iVar2 == 0)))) {
        ___acrt_stdio_allocate_buffer_nolock(param_2);
      }
      bVar1 = write_buffer_nolock<wchar_t>(param_1,param_2);
      if (bVar1) {
        return param_1 & 0xffff;
      }
      LOCK();
      param_2->_flag = param_2->_flag | 0x10;
      UNLOCK();
      return 0xffff;
    }
    piVar3 = __errno();
    *piVar3 = 0x22;
  }
LAB_005cebb5:
  LOCK();
  param_2->_flag = param_2->_flag | 0x10;
  UNLOCK();
  return 0xffff;
}


// ===== D3 FUN_0046b050 @ 0046b050

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_0046b050(int param_1,byte param_2,uint param_3)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  int *piVar7;
  RECT *pRVar8;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 uVar9;
  undefined4 uVar10;
  wchar_t *local_22c;
  undefined4 local_224;
  undefined4 local_220;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005df6be;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  if (((7 < param_2) && (iVar3 = *(int *)(param_1 + 0x1e4), iVar3 != 0)) &&
     ((param_2 != *(byte *)(param_1 + 0x1f0) || ((int)(*(uint *)(param_1 + 500) ^ param_3) < 0)))) {
    local_224 = 0;
    if ((param_3 & 0x80000000) != 0) {
      local_224 = 0x80;
    }
    if (*(int *)(iVar3 + 8) == 0) {
      *(char *)(iVar3 + 0x3fa) = *(char *)(iVar3 + 0x3fa) + '\x01';
      local_224._1_3_ = (undefined3)local_224;
      local_224 = CONCAT31(local_224._1_3_,param_2);
      FUN_0046b5a0();
    }
    else {
      iVar3 = FUN_004816f0();
      if ((iVar3 == 0) || (*(int *)(iVar3 + 0x58) == 0)) {
        bVar1 = *(byte *)(*(int *)(param_1 + 0x1e4) + 0x3fa);
        if (bVar1 < 0x7d) {
          *(byte *)(*(int *)(param_1 + 0x1e4) + 0x3fa) = bVar1 + 1;
          local_220 = (uint)CONCAT11((char)local_224,param_2);
          FUN_0046b5a0();
        }
        else {
          piVar7 = (int *)FUN_004816f0();
          if (piVar7[0x16] != 0) {
            FUN_0046afa0();
            piVar7[8] = 0;
            piVar7[0x16] = 0;
            pRVar8 = (RECT *)(**(code **)(*piVar7 + 0x14))();
            InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar8,1);
            FUN_0043eea0(&DAT_009c2fc4);
            local_8 = 0xe;
            uVar9 = extraout_ECX_01;
            FUN_0043eea0(&DAT_009c2e70);
            local_8 = 0xffffffff;
            FUN_00457970(uVar9);
            local_8 = 0xf;
            FUN_004935d9();
            CKeyboardHook::StopHook((CKeyboardHook *)(param_1 + 0x1e8));
            *(undefined4 *)(param_1 + 0x1ec) = 0;
            FUN_0043e310();
            local_8 = CONCAT31(local_8._1_3_,0x10);
            uVar9 = extraout_ECX_02;
            uVar10 = _DAT_006300e0;
            FUN_0043eea0(&local_220);
            FUN_0046d090(uVar9,uVar10);
            FUN_00408780();
            local_8 = 0xffffffff;
            FUN_00457b30();
          }
        }
      }
      else {
        bVar1 = *(byte *)(*(int *)(param_1 + 0x1e4) + 0x3fa);
        if (bVar1 + 1 < 0x7e) {
          *(byte *)(*(int *)(param_1 + 0x1e4) + 0x3fa) = bVar1 + 1;
          FUN_0043e630();
          local_8 = 0;
          ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                    (this,(char *)&local_224);
          FUN_0043ded0();
          local_8._0_1_ = 1;
          lVar4 = _wcstol(local_22c,(wchar_t **)0x0,0x10);
          FUN_0043ded0();
          local_8._0_1_ = 2;
          FUN_0043ed70();
          local_8._0_1_ = 1;
          FUN_00408780();
          lVar5 = _wcstol(local_22c,(wchar_t **)0x0,0x10);
          FUN_0043ded0();
          local_8._0_1_ = 3;
          FUN_0043ed70();
          local_8 = CONCAT31(local_8._1_3_,1);
          FUN_00408780();
          lVar6 = _wcstol(local_22c,(wchar_t **)0x0,0x10);
          local_220._3_1_ = (undefined1)lVar6;
          local_220._0_3_ = CONCAT12((char)lVar5,CONCAT11((char)lVar4,3));
          FUN_0046b5a0();
          uVar2 = 0;
          if ((param_3 & 0x80000000) != 0) {
            uVar2 = 0x80;
          }
          local_220 = (uint)CONCAT11(uVar2,param_2);
          FUN_0046b5a0();
          FUN_00408780();
          local_8 = 0xffffffff;
          FUN_00408780();
        }
        else {
          piVar7 = (int *)FUN_004816f0();
          if (piVar7[0x16] != 0) {
            FUN_0046afa0();
            piVar7[8] = 0;
            piVar7[0x16] = 0;
            pRVar8 = (RECT *)(**(code **)(*piVar7 + 0x14))();
            InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar8,1);
            FUN_0043eea0(&DAT_009c2fc4);
            local_8 = 4;
            uVar9 = extraout_ECX;
            FUN_0043eea0(&DAT_009c2e70);
            local_8 = 0xffffffff;
            FUN_00457970(uVar9);
            local_8 = 5;
            FUN_004935d9();
            CKeyboardHook::StopHook((CKeyboardHook *)(param_1 + 0x1e8));
            *(undefined4 *)(param_1 + 0x1ec) = 0;
            FUN_0043e310();
            local_8 = CONCAT31(local_8._1_3_,6);
            uVar9 = extraout_ECX_00;
            uVar10 = _DAT_006300e0;
            FUN_0043eea0(&local_220);
            FUN_0046d090(uVar9,uVar10);
            FUN_00408780();
            local_8 = 0xffffffff;
            FUN_00457b30();
          }
        }
      }
    }
    piVar7 = (int *)FUN_004816f0();
    if (piVar7 != (int *)0x0) {
      pRVar8 = (RECT *)(**(code **)(*piVar7 + 0x14))();
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar8,1);
    }
    *(byte *)(param_1 + 0x1f0) = param_2;
    *(uint *)(param_1 + 500) = param_3;
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D3 FUN_0046f5e0 @ 0046f5e0

void __fastcall FUN_0046f5e0(int param_1)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined *puVar7;
  int iVar8;
  int iVar9;
  undefined4 uVar10;
  LPWSTR pWVar11;
  undefined4 *puVar12;
  int iVar13;
  int iVar14;
  int *piVar15;
  int iVar16;
  undefined1 *puVar17;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this_00;
  undefined4 extraout_ECX_06;
  undefined1 *puVar18;
  undefined *puVar19;
  undefined *puVar20;
  undefined4 uVar21;
  undefined4 uVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined4 uVar25;
  undefined1 auStack_e3a [2];
  int local_e04;
  undefined4 uStack_e00;
  undefined4 uStack_dfc;
  undefined4 uStack_df8;
  int local_df4;
  int local_df0;
  undefined4 local_dec;
  undefined *puStack_de8;
  undefined *puStack_de4;
  undefined *puStack_de0;
  undefined1 *local_ddc;
  undefined *local_dd8;
  undefined *local_dd4;
  undefined *local_dd0;
  undefined *local_dcc;
  int local_dc8;
  undefined *local_dc4;
  undefined1 *local_dc0;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8._0_1_ = 0xff;
  local_8._1_3_ = 0xffffff;
  puStack_c = &LAB_005dfcd8;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  cVar1 = *(char *)(param_1 + 0x210);
  local_df0 = param_1;
  if (cVar1 == '\0') {
    FUN_0046f0f0();
    goto LAB_0047167a;
  }
  if (cVar1 == '\x01') {
    FUN_00465eb0();
    local_8._0_1_ = 0;
    local_8._1_3_ = 0;
    iVar8 = FUN_004935d9();
    iVar9 = DAT_00667598;
    if (iVar8 == 1) {
      if (*(int *)(DAT_009c33f4 + -0xc) == 0) {
        local_dc0 = auStack_e3a + -10;
        local_ddc = auStack_e3a + -10;
        FUN_0043ee30();
        local_ddc = auStack_e3a + -0xe;
        local_8._0_1_ = 1;
        FUN_0043ee30(DAT_009c2e70 + -0x10);
        local_8 = (uint)local_8._1_3_ << 8;
        FUN_00457970();
        local_8._0_1_ = 2;
        FUN_004935d9();
        FUN_00457b30();
        FUN_00466000();
        goto LAB_0047167a;
      }
      local_dc0 = auStack_e3a + -10;
      FUN_0043ee30();
      iVar8 = FUN_004464f0();
      if (iVar8 == 1) {
        local_dc0 = auStack_e3a + -10;
        FUN_0043eea0();
        local_8._0_1_ = 3;
        FUN_0043eea0(&DAT_009c2e70);
        local_8 = (uint)local_8._1_3_ << 8;
        FUN_00457970();
        local_8._0_1_ = 4;
        FUN_004935d9();
        local_8._0_1_ = 0;
        FUN_00457b30();
      }
      else {
        iVar9 = FUN_00445e60(iVar9);
        if ((iVar9 != 0) && (*(int *)(iVar9 + 8) != 0)) {
          *(undefined4 *)(iVar9 + 0xc) = 1;
        }
        iVar9 = FUN_004816f0();
        if (iVar9 != 0) {
          uVar10 = FUN_00445c00(DAT_00667598);
          *(undefined4 *)(iVar9 + 0x68) = uVar10;
          FUN_00485460();
        }
      }
      FUN_0046c3e0();
      InvalidateRect(*(HWND *)(param_1 + 0x20),(RECT *)0x0,1);
    }
    FUN_00466000();
    goto LAB_0047167a;
  }
  if (cVar1 == '\x02') {
    iVar9 = FUN_00445e60(DAT_00667598);
    if ((iVar9 == 0) || (*(int *)(iVar9 + 8) != 0)) goto LAB_0047167a;
    FUN_0043e630();
    local_8 = 5;
    FUN_0043dac0();
    local_8._0_1_ = 6;
    ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format(this,(char *)&local_dd0);
    local_8._0_1_ = 5;
    FUN_00408780();
    FUN_0049b1fd(0,&DAT_0062cdac,local_dd0,0x1801,L"mkf file(*.mkf)|*.mkf||");
    FUN_0043e630();
    local_8._0_1_ = 8;
    pWVar11 = (LPWSTR)FUN_0043ebe0();
    GetCurrentDirectoryW(0x104,pWVar11);
    iVar9 = FUN_0049be64();
    *(undefined **)(iVar9 + 0x2c) = local_dd4;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x18) = 1;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 4) = *(undefined4 *)(param_1 + 0x20);
    puVar12 = (undefined4 *)FUN_0049be64();
    *puVar12 = 0x58;
    uVar10 = DAT_009c300c;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x30) = uVar10;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x20) = 0x104;
    iVar9 = FUN_0049bbc2();
    if (iVar9 == 1) {
      FUN_0049be6b();
      local_8._0_1_ = 9;
      uVar10 = extraout_ECX;
      iVar9 = DAT_00667598;
      FUN_0043eea0(&local_df0);
      FUN_0046d090(uVar10,iVar9);
      FUN_00408780();
    }
    FUN_00408780();
    FUN_0049b4c9();
LAB_00471675:
    FUN_00408780();
    goto LAB_0047167a;
  }
  if (cVar1 == '\x03') {
    FUN_0049b1fd(1,&DAT_0062cdac,L".mkf",0x1801,L"mkf file(*.mkf)|*.mkf||");
    local_8 = 10;
    FUN_0043e630();
    local_8._0_1_ = 0xb;
    pWVar11 = (LPWSTR)FUN_0043ebe0();
    GetCurrentDirectoryW(0x104,pWVar11);
    iVar9 = FUN_0049be64();
    puVar20 = local_dcc;
    *(undefined **)(iVar9 + 0x2c) = local_dcc;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x18) = 1;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 4) = *(undefined4 *)(param_1 + 0x20);
    puVar12 = (undefined4 *)FUN_0049be64();
    *puVar12 = 0x58;
    uVar10 = DAT_009c3010;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x30) = uVar10;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x20) = 0x104;
    iVar9 = FUN_0049bbc2();
    if (iVar9 == 1) {
      FUN_0049be6b();
      local_8._0_1_ = 0xc;
      FUN_0043eea0();
      FUN_0046c810();
      iVar8 = FUN_00445e60(DAT_00667580);
      iVar9 = DAT_00667598;
      FUN_0043dac0();
      iVar13 = FUN_00446340();
      if (iVar13 == 1) {
        local_dc0 = auStack_e3a + -10;
        FUN_0043eea0();
        local_8._0_1_ = 0xd;
        FUN_0043eea0(&DAT_009c2e70);
        local_8._0_1_ = 0xc;
        FUN_00457970();
        local_8._0_1_ = 0xe;
        FUN_004935d9();
        local_8._0_1_ = 0xc;
        FUN_00457b30();
      }
      else {
        iVar9 = FUN_00445e60(iVar9);
        if ((iVar9 != 0) && (*(int *)(iVar9 + 8) != 0)) {
          *(undefined4 *)(iVar9 + 0xc) = 1;
        }
        iVar13 = FUN_00445e60(DAT_00667598);
        iVar9 = *(int *)(iVar8 + 4);
        iVar8 = *(int *)(iVar13 + 4);
        if ((iVar9 != 0) && (iVar8 != 0)) {
          *(undefined1 *)(iVar8 + 0x3fa) = *(undefined1 *)(iVar9 + 0x3fa);
          *(undefined1 *)(iVar8 + 0x3f9) = *(undefined1 *)(iVar9 + 0x3f9);
          *(undefined1 *)(iVar8 + 0x3f8) = *(undefined1 *)(iVar9 + 0x3f8);
          FUN_0043ed70();
          *(undefined4 *)(iVar8 + 8) = *(undefined4 *)(iVar9 + 8);
          iVar13 = 0xfa;
          puVar17 = (undefined1 *)(iVar8 + 0xe);
          puVar18 = (undefined1 *)(iVar9 + 0xd);
          do {
            *puVar17 = puVar17[iVar9 - iVar8];
            puVar17[1] = puVar18[2];
            puVar17[-1] = *puVar18;
            puVar17[-2] = puVar18[-1];
            iVar13 = iVar13 + -1;
            puVar17 = puVar17 + 4;
            puVar18 = puVar18 + 4;
          } while (iVar13 != 0);
        }
        param_1 = local_df0;
        iVar9 = FUN_004816f0();
        if (iVar9 != 0) {
          uVar10 = FUN_00445c00(DAT_00667598);
          *(undefined4 *)(iVar9 + 0x68) = uVar10;
          FUN_00485460();
        }
      }
      FUN_0046c3e0();
      FUN_0046c570();
      InvalidateRect(*(HWND *)(param_1 + 0x20),(RECT *)0x0,1);
      FUN_004442b0();
      FUN_00408780();
    }
    local_8._0_1_ = 10;
    LOCK();
    piVar15 = (int *)(puVar20 + -4);
    iVar9 = *piVar15;
    *piVar15 = *piVar15 + -1;
    UNLOCK();
  }
  else {
    if (cVar1 == '\x04') {
      iVar9 = FUN_00445e60(DAT_00667598);
      FUN_0043e630();
      local_8 = 0xf;
      if (iVar9 == 0) {
        FUN_0043e940();
      }
      else {
        FUN_0043dac0();
        local_8._0_1_ = 0x10;
        FUN_0043ed70();
        local_8 = CONCAT31(local_8._1_3_,0xf);
        FUN_00408780();
      }
      FUN_0043eea0();
      FUN_00466a70();
      local_8._0_1_ = 0x11;
      iVar8 = FUN_004935d9();
      if (iVar8 == 1) {
        if (*(int *)(DAT_009c43f8 + -0xc) == 0) {
          local_dc0 = auStack_e3a + -10;
          FUN_0043eea0();
          local_8._0_1_ = 0x12;
          FUN_0043eea0(&DAT_009c2e70);
          local_8._0_1_ = 0x11;
          FUN_00457970();
          local_8._0_1_ = 0x13;
        }
        else {
          uVar10 = extraout_ECX_00;
          iVar8 = DAT_00667598;
          FUN_0043eea0(&DAT_009c43f8);
          iVar8 = FUN_00445210(uVar10,iVar8);
          if (iVar8 == 0) {
            if (iVar9 != 0) {
              FUN_0043eea0();
              FUN_0043daf0();
              InvalidateRect(*(HWND *)(param_1 + 0x20),(RECT *)0x0,1);
            }
            goto LAB_0046fe25;
          }
          local_dc0 = auStack_e3a + -10;
          FUN_0043eea0();
          local_8._0_1_ = 0x14;
          FUN_0043eea0(&DAT_009c2e70);
          local_8._0_1_ = 0x11;
          FUN_00457970();
          local_8._0_1_ = 0x15;
        }
        FUN_004935d9();
        FUN_00457b30();
        FUN_00466c20();
      }
      else {
LAB_0046fe25:
        FUN_00466c20();
      }
      goto LAB_00471675;
    }
    if (cVar1 == '\x05') {
      FUN_0046f310();
      goto LAB_0047167a;
    }
    if (cVar1 != '\x06') {
      if (cVar1 != '\a') goto LAB_0047167a;
      FUN_0043e630();
      local_8 = 0x23;
      iVar9 = FUN_00445e60(DAT_00667598);
      if (iVar9 == 0) {
        FUN_0043e940();
      }
      else {
        FUN_0043dac0();
        local_8._0_1_ = 0x24;
        ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
                  (this_00,(char *)&local_dd4);
        local_8 = CONCAT31(local_8._1_3_,0x23);
        FUN_00408780();
      }
      FUN_0049b1fd(0,&DAT_0062cdfc,local_dd4,0x1801,L"mbf file(*.mbf)|*.mbf||");
      FUN_0043e630();
      local_8._0_1_ = 0x26;
      pWVar11 = (LPWSTR)FUN_0043ebe0();
      GetCurrentDirectoryW(0x104,pWVar11);
      iVar9 = FUN_0049be64();
      *(int *)(iVar9 + 0x2c) = local_df0;
      iVar9 = FUN_0049be64();
      *(undefined4 *)(iVar9 + 0x18) = 1;
      iVar9 = FUN_0049be64();
      *(undefined4 *)(iVar9 + 4) = *(undefined4 *)(param_1 + 0x20);
      puVar12 = (undefined4 *)FUN_0049be64();
      *puVar12 = 0x58;
      uVar10 = DAT_009c3014;
      iVar9 = FUN_0049be64();
      *(undefined4 *)(iVar9 + 0x30) = uVar10;
      iVar9 = FUN_0049be64();
      *(undefined4 *)(iVar9 + 0x20) = 0x104;
      iVar9 = FUN_0049bbc2();
      if (iVar9 == 1) {
        FUN_0049be6b();
        local_8._0_1_ = 0x27;
        uVar10 = extraout_ECX_06;
        iVar9 = DAT_00667598;
        FUN_0043eea0(&local_df4);
        FUN_0046d090(uVar10,iVar9);
        FUN_00408780();
      }
      FUN_00408780();
      FUN_0049b4c9();
      goto LAB_00471675;
    }
    FUN_0049b1fd(1,&DAT_0062cdfc,L".mbf",0x1801,L"mbf file(*.mbf)|*.mbf||");
    local_8 = 0x16;
    FUN_0043e630();
    local_8._0_1_ = 0x17;
    pWVar11 = (LPWSTR)FUN_0043ebe0();
    GetCurrentDirectoryW(0x104,pWVar11);
    iVar9 = FUN_0049be64();
    puVar20 = local_dd4;
    *(undefined **)(iVar9 + 0x2c) = local_dd4;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x18) = 1;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 4) = *(undefined4 *)(param_1 + 0x20);
    puVar12 = (undefined4 *)FUN_0049be64();
    *puVar12 = 0x58;
    uVar10 = DAT_009c3018;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x30) = uVar10;
    iVar9 = FUN_0049be64();
    *(undefined4 *)(iVar9 + 0x20) = 0x104;
    iVar9 = FUN_0049bbc2();
    if (iVar9 == 1) {
      FUN_0049be6b();
      local_8._0_1_ = 0x18;
      FUN_0043eea0();
      FUN_0046c810();
      FUN_0043e630();
      local_8._0_1_ = 0x19;
      bVar2 = false;
      if (DAT_00667580 < 0) {
        local_dcc = &DAT_009c4418;
        do {
          FUN_0043dac0();
          local_8._0_1_ = 0x1a;
          FUN_0043ed70();
          local_8._0_1_ = 0x19;
          FUN_00408780();
          if (*(int *)(local_dc8 + -0xc) == 0) break;
          uVar10 = extraout_ECX_01;
          iVar9 = DAT_00667598;
          FUN_0043eea0(&local_dc8);
          iVar9 = FUN_00445430(uVar10,iVar9);
          if (iVar9 != 0) {
            bVar2 = true;
          }
          local_dcc = local_dcc + 0x10;
        } while ((int)local_dcc < 0x9c47d8);
LAB_00470579:
        if (!bVar2) {
LAB_00470096:
          iVar9 = DAT_00667580;
          goto LAB_0047009d;
        }
LAB_00470582:
        local_dc0 = auStack_e3a + -10;
        FUN_0043eea0();
        local_8._0_1_ = 0x21;
        FUN_0043eea0(&DAT_009c2e70);
        local_8._0_1_ = 0x19;
        FUN_00457970();
        local_8._0_1_ = 0x22;
        FUN_004935d9();
        local_8._0_1_ = 0x19;
        FUN_00457b30();
        iVar9 = local_df0;
      }
      else {
        iVar9 = DAT_00667580;
        if (DAT_00667580 == 0) {
          puVar19 = DAT_00667584;
          iVar8 = FUN_00445e60(0);
          if (*(int *)(iVar8 + 8) == 0) {
            DAT_00667584 = puVar19;
            if (0x3b < (int)puVar19) goto LAB_0047009d;
            puVar19 = &DAT_009c4418 + (int)puVar19 * 0x10;
            do {
              FUN_0043dac0();
              local_8._0_1_ = 0x1c;
              FUN_0043ed70();
              local_8._0_1_ = 0x19;
              FUN_00408780();
              if (*(int *)(local_dc8 + -0xc) == 0) break;
              uVar10 = extraout_ECX_03;
              iVar9 = DAT_00667598;
              FUN_0043eea0(&local_dc8);
              iVar9 = FUN_00445430(uVar10,iVar9);
              if (iVar9 != 0) {
                bVar2 = true;
              }
              puVar19 = puVar19 + 0x10;
            } while ((int)puVar19 < 0x9c47d8);
            goto LAB_00470579;
          }
          FUN_0043dac0();
          local_8._0_1_ = 0x1b;
LAB_0047004a:
          FUN_0043ed70();
          local_8._0_1_ = 0x19;
          FUN_00408780();
          uVar10 = extraout_ECX_02;
          iVar9 = DAT_00667598;
          FUN_0043eea0(&local_dc8);
          iVar9 = FUN_00445430(uVar10,iVar9);
          if (iVar9 == 0) goto LAB_00470096;
          goto LAB_00470582;
        }
        if (DAT_00667580 == 1) {
          puVar19 = DAT_00667588;
          iVar8 = FUN_00445e60(1);
          if (*(int *)(iVar8 + 8) != 0) {
            FUN_0043dac0();
            local_8._0_1_ = 0x1d;
            goto LAB_0047004a;
          }
          DAT_00667588 = puVar19;
          if ((int)puVar19 < 0x3c) {
            do {
              FUN_0043dac0();
              local_8._0_1_ = 0x1e;
              FUN_0043ed70();
              local_8._0_1_ = 0x19;
              FUN_00408780();
              if (*(int *)(local_dc8 + -0xc) == 0) break;
              uVar10 = extraout_ECX_04;
              iVar9 = DAT_00667598;
              FUN_0043eea0(&local_dc8);
              iVar9 = FUN_00445430(uVar10,iVar9);
              if (iVar9 != 0) {
                bVar2 = true;
              }
              puVar19 = puVar19 + 1;
            } while ((int)puVar19 < 0x3c);
            goto LAB_00470579;
          }
        }
        else {
          if (DAT_00667580 != 2) goto LAB_00470096;
          puVar19 = DAT_00667588;
          iVar8 = FUN_00445e60(2);
          if (*(int *)(iVar8 + 8) != 0) {
            FUN_0043dac0();
            local_8._0_1_ = 0x1f;
            goto LAB_0047004a;
          }
          DAT_00667588 = puVar19;
          if ((int)puVar19 < 0x3c) {
            do {
              FUN_0043dac0();
              local_8._0_1_ = 0x20;
              FUN_0043ed70();
              local_8._0_1_ = 0x19;
              FUN_00408780();
              if (*(int *)(local_dc8 + -0xc) == 0) break;
              uVar10 = extraout_ECX_05;
              iVar9 = DAT_00667598;
              FUN_0043eea0(&local_dc8);
              iVar9 = FUN_00445430(uVar10,iVar9);
              if (iVar9 != 0) {
                bVar2 = true;
              }
              puVar19 = puVar19 + 1;
            } while ((int)puVar19 < 0x3c);
            puVar20 = local_dd4;
            goto LAB_00470579;
          }
        }
LAB_0047009d:
        uVar6 = uRam006675a4;
        uVar5 = uRam006675a0;
        uVar4 = uRam0066759c;
        iVar3 = DAT_00667598;
        iVar13 = DAT_00667580;
        local_e04 = DAT_00667598;
        uStack_e00 = uRam0066759c;
        uStack_dfc = uRam006675a0;
        uStack_df8 = uRam006675a4;
        iVar16 = DAT_00667598;
        uVar23 = uRam0066759c;
        uVar24 = uRam006675a0;
        uVar25 = uRam006675a4;
        iVar8 = DAT_00667598;
        uVar10 = uRam0066759c;
        uVar21 = uRam006675a0;
        uVar22 = uRam006675a4;
        iVar14 = FUN_00445e60(DAT_00667598);
        puVar7 = puStack_de8;
        puVar19 = puStack_de4;
        if ((iVar14 == 0) || (*(int *)(iVar14 + 8) == 0)) {
          if (iVar13 < 1) {
            if (iVar13 < 0) {
              DAT_00667584 = (undefined *)0x0;
LAB_00470b37:
              local_dcc = (undefined *)0x3c;
            }
            else {
              iVar9 = FUN_00445e60(iVar9);
              if ((iVar9 == 0) || (*(int *)(iVar9 + 8) == 0)) goto LAB_00470b37;
              local_dcc = DAT_00667584 + 1;
            }
            local_dd0 = DAT_00667584;
            DAT_00667598 = iVar16;
            uRam0066759c = uVar23;
            uRam006675a0 = uVar24;
            uRam006675a4 = uVar25;
            puVar7 = puStack_de8;
            puVar19 = puStack_de4;
            if ((int)DAT_00667584 < (int)local_dcc) {
              do {
                local_dec = 0;
                puStack_de8 = local_dd0;
                iVar13 = FUN_00445e60(0);
                piVar15 = (int *)FUN_0043dac0();
                iVar9 = *(int *)(*piVar15 + -0xc);
                FUN_00408780();
                local_dd4 = puVar20;
                if (iVar9 == 0) goto LAB_004713ed;
                if (*(int *)(iVar13 + 8) == 0) {
                  FUN_0043dac0();
                  FUN_00446340();
                  local_e04 = DAT_00667598;
                  uStack_e00 = uRam0066759c;
                  uStack_dfc = uRam006675a0;
                  uStack_df8 = uRam006675a4;
                  iVar8 = DAT_00667598;
                  uVar10 = uRam0066759c;
                  uVar21 = uRam006675a0;
                  uVar22 = uRam006675a4;
                  iVar16 = FUN_00445e60(DAT_00667598);
                  iVar9 = *(int *)(iVar13 + 4);
                  iVar13 = *(int *)(iVar16 + 4);
                  if ((iVar9 != 0) && (iVar13 != 0)) {
                    *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar9 + 0x3fa);
                    *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar9 + 0x3f9);
                    *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar9 + 0x3f8);
                    FUN_0043ed70();
                    *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar9 + 8);
                    iVar8 = 0xfa;
                    puVar17 = (undefined1 *)(iVar13 + 0xe);
                    puVar18 = (undefined1 *)(iVar9 + 0xd);
                    do {
                      *puVar17 = puVar17[iVar9 - iVar13];
                      puVar17[1] = puVar18[2];
                      puVar17[-1] = *puVar18;
                      puVar17[-2] = puVar18[-1];
                      iVar8 = iVar8 + -1;
                      puVar17 = puVar17 + 4;
                      puVar18 = puVar18 + 4;
                    } while (iVar8 != 0);
                    goto LAB_00470f66;
                  }
                }
                else {
                  FUN_0043dac0();
                  FUN_004464f0();
                  uVar22 = uRam006675a4;
                  uVar21 = uRam006675a0;
                  uVar10 = uRam0066759c;
                  iVar8 = DAT_00667598;
                  local_dd8 = (undefined *)0x0;
                  local_e04 = DAT_00667598;
                  uStack_e00 = uRam0066759c;
                  uStack_dfc = uRam006675a0;
                  uStack_df8 = uRam006675a4;
                  do {
                    puStack_de8 = local_dd0;
                    local_dec = 1;
                    puStack_de4 = local_dd8;
                    iVar13 = FUN_00445e60(1);
                    piVar15 = (int *)FUN_0043dac0();
                    iVar9 = *(int *)(*piVar15 + -0xc);
                    FUN_00408780();
                    if (iVar9 == 0) goto LAB_00470f6d;
                    DAT_00667598 = iVar8;
                    uRam0066759c = uVar10;
                    uRam006675a0 = uVar21;
                    uRam006675a4 = uVar22;
                    if (*(int *)(iVar13 + 8) == 0) {
                      FUN_0043dac0();
                      FUN_00446340();
                      iVar16 = FUN_00445e60(DAT_00667598);
                      iVar9 = *(int *)(iVar13 + 4);
                      iVar13 = *(int *)(iVar16 + 4);
                      if ((iVar9 != 0) && (iVar13 != 0)) {
                        *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar9 + 0x3fa);
                        *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar9 + 0x3f9);
                        *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar9 + 0x3f8);
                        FUN_0043ed70();
                        *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar9 + 8);
                        iVar16 = 0xfa;
                        puVar17 = (undefined1 *)(iVar13 + 0xe);
                        puVar18 = (undefined1 *)(iVar9 + 0xd);
                        do {
                          *puVar17 = puVar17[iVar9 - iVar13];
                          puVar17[1] = puVar18[2];
                          puVar17[-1] = *puVar18;
                          puVar17[-2] = puVar18[-1];
                          iVar16 = iVar16 + -1;
                          puVar17 = puVar17 + 4;
                          puVar18 = puVar18 + 4;
                        } while (iVar16 != 0);
                      }
                    }
                    else {
                      FUN_0043dac0();
                      FUN_004464f0();
                      uVar25 = uRam006675a4;
                      uVar24 = uRam006675a0;
                      uVar23 = uRam0066759c;
                      iVar9 = DAT_00667598;
                      puStack_de8 = local_dd0;
                      local_dc4 = (undefined *)0x0;
                      local_dec = 2;
                      puStack_de4 = local_dd8;
                      do {
                        puStack_de0 = local_dc4;
                        iVar16 = FUN_00445e60(local_dec);
                        piVar15 = (int *)FUN_0043dac0();
                        iVar13 = *(int *)(*piVar15 + -0xc);
                        FUN_00408780();
                        if (iVar13 == 0) break;
                        if (*(int *)(iVar16 + 8) == 0) {
                          DAT_00667598 = iVar9;
                          uRam0066759c = uVar23;
                          uRam006675a0 = uVar24;
                          uRam006675a4 = uVar25;
                          FUN_0043dac0();
                          FUN_00446340();
                          iVar14 = FUN_00445e60(DAT_00667598);
                          iVar13 = *(int *)(iVar16 + 4);
                          iVar16 = *(int *)(iVar14 + 4);
                          if ((iVar13 != 0) && (iVar16 != 0)) {
                            *(undefined1 *)(iVar16 + 0x3fa) = *(undefined1 *)(iVar13 + 0x3fa);
                            *(undefined1 *)(iVar16 + 0x3f9) = *(undefined1 *)(iVar13 + 0x3f9);
                            *(undefined1 *)(iVar16 + 0x3f8) = *(undefined1 *)(iVar13 + 0x3f8);
                            FUN_0043ed70();
                            *(undefined4 *)(iVar16 + 8) = *(undefined4 *)(iVar13 + 8);
                            iVar14 = 0xfa;
                            puVar17 = (undefined1 *)(iVar16 + 0xe);
                            puVar18 = (undefined1 *)(iVar13 + 0xd);
                            do {
                              *puVar17 = puVar17[iVar13 - iVar16];
                              puVar17[1] = puVar18[2];
                              puVar17[-1] = *puVar18;
                              puVar17[-2] = puVar18[-1];
                              iVar14 = iVar14 + -1;
                              puVar17 = puVar17 + 4;
                              puVar18 = puVar18 + 4;
                            } while (iVar14 != 0);
                          }
                        }
                        local_dc4 = local_dc4 + 1;
                      } while ((int)local_dc4 < 0x3c);
                    }
                    local_dd8 = local_dd8 + 1;
                  } while ((int)local_dd8 < 0x3c);
LAB_00470f66:
                  iVar8 = local_e04;
                  uVar10 = uStack_e00;
                  uVar21 = uStack_dfc;
                  uVar22 = uStack_df8;
                }
LAB_00470f6d:
                local_dd0 = local_dd0 + 1;
                DAT_00667598 = iVar3;
                uRam0066759c = uVar4;
                uRam006675a0 = uVar5;
                uRam006675a4 = uVar6;
                puVar7 = puStack_de8;
                puVar19 = puStack_de4;
              } while ((int)local_dd0 < (int)local_dcc);
            }
          }
          else if (iVar13 == 1) {
            iVar9 = FUN_00445e60(iVar9);
            if ((iVar9 == 0) || (*(int *)(iVar9 + 8) == 0)) {
              local_dd8 = (undefined *)0x3c;
            }
            else {
              local_dd8 = DAT_00667584 + 1;
            }
            local_dcc = DAT_00667588;
            DAT_00667598 = iVar16;
            uRam0066759c = uVar23;
            uRam006675a0 = uVar24;
            uRam006675a4 = uVar25;
            puVar7 = puStack_de8;
            puVar19 = puStack_de4;
            if ((int)DAT_00667588 < (int)local_dd8) {
              do {
                puStack_de8 = DAT_00667584;
                local_dec = 1;
                puStack_de4 = local_dcc;
                iVar13 = FUN_00445e60(1);
                piVar15 = (int *)FUN_0043dac0();
                iVar9 = *(int *)(*piVar15 + -0xc);
                FUN_00408780();
                local_dd4 = puVar20;
                if (iVar9 == 0) goto LAB_004713ed;
                if (*(int *)(iVar13 + 8) == 0) {
                  FUN_0043dac0();
                  FUN_00446340();
                  local_e04 = DAT_00667598;
                  uStack_e00 = uRam0066759c;
                  uStack_dfc = uRam006675a0;
                  uStack_df8 = uRam006675a4;
                  iVar8 = DAT_00667598;
                  uVar10 = uRam0066759c;
                  uVar21 = uRam006675a0;
                  uVar22 = uRam006675a4;
                  iVar16 = FUN_00445e60(DAT_00667598);
                  iVar9 = *(int *)(iVar13 + 4);
                  iVar13 = *(int *)(iVar16 + 4);
                  if ((iVar9 != 0) && (iVar13 != 0)) {
                    *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar9 + 0x3fa);
                    *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar9 + 0x3f9);
                    *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar9 + 0x3f8);
                    FUN_0043ed70();
                    *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar9 + 8);
                    iVar8 = 0xfa;
                    puVar17 = (undefined1 *)(iVar13 + 0xe);
                    puVar18 = (undefined1 *)(iVar9 + 0xd);
                    do {
                      *puVar17 = puVar17[iVar9 - iVar13];
                      puVar17[1] = puVar18[2];
                      puVar17[-1] = *puVar18;
                      puVar17[-2] = puVar18[-1];
                      iVar8 = iVar8 + -1;
                      puVar17 = puVar17 + 4;
                      puVar18 = puVar18 + 4;
                    } while (iVar8 != 0);
                    goto LAB_00471266;
                  }
                }
                else {
                  FUN_0043dac0();
                  FUN_004464f0();
                  uVar22 = uRam006675a4;
                  uVar21 = uRam006675a0;
                  uVar10 = uRam0066759c;
                  iVar9 = DAT_00667598;
                  local_dc4 = (undefined *)0x0;
                  local_e04 = DAT_00667598;
                  uStack_e00 = uRam0066759c;
                  uStack_dfc = uRam006675a0;
                  uStack_df8 = uRam006675a4;
                  local_dec = 2;
                  puStack_de4 = local_dcc;
                  do {
                    puStack_de8 = DAT_00667584;
                    puStack_de0 = local_dc4;
                    iVar13 = FUN_00445e60(local_dec);
                    piVar15 = (int *)FUN_0043dac0();
                    iVar8 = *(int *)(*piVar15 + -0xc);
                    FUN_00408780();
                    if (iVar8 == 0) break;
                    if (*(int *)(iVar13 + 8) == 0) {
                      DAT_00667598 = iVar9;
                      uRam0066759c = uVar10;
                      uRam006675a0 = uVar21;
                      uRam006675a4 = uVar22;
                      FUN_0043dac0();
                      FUN_00446340();
                      iVar16 = FUN_00445e60(DAT_00667598);
                      iVar8 = *(int *)(iVar13 + 4);
                      iVar13 = *(int *)(iVar16 + 4);
                      if ((iVar8 != 0) && (iVar13 != 0)) {
                        *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar8 + 0x3fa);
                        *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar8 + 0x3f9);
                        *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar8 + 0x3f8);
                        FUN_0043ed70();
                        *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar8 + 8);
                        iVar16 = 0xfa;
                        puVar17 = (undefined1 *)(iVar13 + 0xe);
                        puVar18 = (undefined1 *)(iVar8 + 0xd);
                        do {
                          *puVar17 = puVar17[iVar8 - iVar13];
                          puVar17[1] = puVar18[2];
                          puVar17[-1] = *puVar18;
                          puVar17[-2] = puVar18[-1];
                          iVar16 = iVar16 + -1;
                          puVar17 = puVar17 + 4;
                          puVar18 = puVar18 + 4;
                        } while (iVar16 != 0);
                      }
                    }
                    local_dc4 = local_dc4 + 1;
                  } while ((int)local_dc4 < 0x3c);
LAB_00471266:
                  iVar8 = local_e04;
                  uVar10 = uStack_e00;
                  uVar21 = uStack_dfc;
                  uVar22 = uStack_df8;
                }
                local_dcc = local_dcc + 1;
                DAT_00667598 = iVar3;
                uRam0066759c = uVar4;
                uRam006675a0 = uVar5;
                uRam006675a4 = uVar6;
                puVar7 = puStack_de8;
                puVar19 = puStack_de4;
              } while ((int)local_dcc < (int)local_dd8);
            }
          }
          else if ((iVar13 == 2) && ((int)DAT_0066758c < 0x3c)) {
            local_dec = 2;
            puVar20 = DAT_0066758c;
            DAT_00667598 = iVar16;
            uRam0066759c = uVar23;
            uRam006675a0 = uVar24;
            uRam006675a4 = uVar25;
            do {
              puStack_de8 = DAT_00667584;
              puStack_de4 = DAT_00667588;
              puStack_de0 = puVar20;
              iVar8 = FUN_00445e60(local_dec);
              piVar15 = (int *)FUN_0043dac0();
              iVar9 = *(int *)(*piVar15 + -0xc);
              FUN_00408780();
              if (iVar9 == 0) break;
              if (*(int *)(iVar8 + 8) == 0) {
                FUN_0043dac0();
                FUN_00446340();
                local_e04 = DAT_00667598;
                uStack_e00 = uRam0066759c;
                uStack_dfc = uRam006675a0;
                uStack_df8 = uRam006675a4;
                iVar13 = FUN_00445e60(DAT_00667598);
                iVar9 = *(int *)(iVar8 + 4);
                iVar8 = *(int *)(iVar13 + 4);
                if ((iVar9 != 0) && (iVar8 != 0)) {
                  *(undefined1 *)(iVar8 + 0x3fa) = *(undefined1 *)(iVar9 + 0x3fa);
                  *(undefined1 *)(iVar8 + 0x3f9) = *(undefined1 *)(iVar9 + 0x3f9);
                  *(undefined1 *)(iVar8 + 0x3f8) = *(undefined1 *)(iVar9 + 0x3f8);
                  FUN_0043ed70();
                  *(undefined4 *)(iVar8 + 8) = *(undefined4 *)(iVar9 + 8);
                  iVar13 = 0xfa;
                  puVar17 = (undefined1 *)(iVar8 + 0xe);
                  puVar18 = (undefined1 *)(iVar9 + 0xd);
                  do {
                    *puVar17 = puVar17[iVar9 - iVar8];
                    puVar17[1] = puVar18[2];
                    puVar17[-1] = *puVar18;
                    puVar17[-2] = puVar18[-1];
                    iVar13 = iVar13 + -1;
                    puVar17 = puVar17 + 4;
                    puVar18 = puVar18 + 4;
                  } while (iVar13 != 0);
                }
              }
              puVar20 = puVar20 + 1;
              DAT_00667598 = iVar3;
              uRam0066759c = uVar4;
              uRam006675a0 = uVar5;
              uRam006675a4 = uVar6;
            } while ((int)puVar20 < 0x3c);
LAB_004713ed:
            puVar20 = local_dd4;
            iVar8 = local_e04;
            uVar10 = uStack_e00;
            uVar21 = uStack_dfc;
            uVar22 = uStack_df8;
            puVar7 = puStack_de8;
            puVar19 = puStack_de4;
          }
        }
        else {
          *(undefined4 *)(iVar14 + 0xc) = 1;
          if (DAT_00667580 < 1) {
            puVar19 = DAT_00667584;
            DAT_00667598 = iVar16;
            uRam0066759c = uVar23;
            uRam006675a0 = uVar24;
            uRam006675a4 = uVar25;
            if (DAT_00667580 < 0) {
              DAT_00667584 = (undefined *)0x0;
              puVar19 = DAT_00667584;
            }
            while( true ) {
              puStack_de8 = puVar19;
              puVar19 = puStack_de4;
              local_dd0 = puStack_de8;
              if (0x3b < (int)puStack_de8) break;
              local_dec = 0;
              iVar13 = FUN_00445e60(0);
              piVar15 = (int *)FUN_0043dac0();
              iVar9 = *(int *)(*piVar15 + -0xc);
              FUN_00408780();
              local_dd4 = puVar20;
              if (iVar9 == 0) goto LAB_004713ed;
              if (*(int *)(iVar13 + 8) == 0) {
                FUN_0043dac0();
                FUN_00446340();
                local_e04 = DAT_00667598;
                uStack_e00 = uRam0066759c;
                uStack_dfc = uRam006675a0;
                uStack_df8 = uRam006675a4;
                iVar8 = DAT_00667598;
                uVar10 = uRam0066759c;
                uVar21 = uRam006675a0;
                uVar22 = uRam006675a4;
                iVar16 = FUN_00445e60(DAT_00667598);
                iVar9 = *(int *)(iVar13 + 4);
                iVar13 = *(int *)(iVar16 + 4);
                if ((iVar9 != 0) && (iVar13 != 0)) {
                  *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar9 + 0x3fa);
                  *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar9 + 0x3f9);
                  *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar9 + 0x3f8);
                  FUN_0043ed70();
                  *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar9 + 8);
                  iVar8 = 0xfa;
                  puVar17 = (undefined1 *)(iVar13 + 0xe);
                  puVar18 = (undefined1 *)(iVar9 + 0xd);
                  do {
                    *puVar17 = puVar17[iVar9 - iVar13];
                    puVar17[1] = puVar18[2];
                    puVar17[-1] = *puVar18;
                    puVar17[-2] = puVar18[-1];
                    iVar8 = iVar8 + -1;
                    puVar17 = puVar17 + 4;
                    puVar18 = puVar18 + 4;
                  } while (iVar8 != 0);
                  goto LAB_00470696;
                }
              }
              else {
                if (DAT_00667598 == 0) {
                  FUN_0043dac0();
                  FUN_004464f0();
                  uVar22 = uRam006675a4;
                  uVar21 = uRam006675a0;
                  uVar10 = uRam0066759c;
                  iVar9 = DAT_00667598;
                  local_dcc = (undefined *)0x0;
                  local_e04 = DAT_00667598;
                  uStack_e00 = uRam0066759c;
                  uStack_dfc = uRam006675a0;
                  uStack_df8 = uRam006675a4;
                  do {
                    puStack_de8 = local_dd0;
                    local_dec = 1;
                    puStack_de4 = local_dcc;
                    iVar13 = FUN_00445e60(1);
                    piVar15 = (int *)FUN_0043dac0();
                    iVar8 = *(int *)(*piVar15 + -0xc);
                    FUN_00408780();
                    if (iVar8 == 0) break;
                    if (*(int *)(iVar13 + 8) == 0) {
                      DAT_00667598 = iVar9;
                      uRam0066759c = uVar10;
                      uRam006675a0 = uVar21;
                      uRam006675a4 = uVar22;
                      FUN_0043dac0();
                      FUN_00446340();
                      iVar16 = FUN_00445e60(DAT_00667598);
                      iVar8 = *(int *)(iVar13 + 4);
                      iVar13 = *(int *)(iVar16 + 4);
                      if ((iVar8 != 0) && (iVar13 != 0)) {
                        *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar8 + 0x3fa);
                        *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar8 + 0x3f9);
                        *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar8 + 0x3f8);
                        FUN_0043ed70();
                        *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar8 + 8);
                        iVar16 = 0xfa;
                        puVar17 = (undefined1 *)(iVar13 + 0xe);
                        puVar18 = (undefined1 *)(iVar8 + 0xd);
                        do {
                          *puVar17 = puVar17[iVar8 - iVar13];
                          puVar17[1] = puVar18[2];
                          puVar17[-1] = *puVar18;
                          puVar17[-2] = puVar18[-1];
                          iVar16 = iVar16 + -1;
                          puVar17 = puVar17 + 4;
                          puVar18 = puVar18 + 4;
                        } while (iVar16 != 0);
                      }
                    }
                    local_dcc = local_dcc + 1;
                  } while ((int)local_dcc < 0x3c);
                }
LAB_00470696:
                iVar8 = local_e04;
                uVar10 = uStack_e00;
                uVar21 = uStack_dfc;
                uVar22 = uStack_df8;
              }
              puVar19 = local_dd0 + 1;
              DAT_00667598 = iVar3;
              uRam0066759c = uVar4;
              uRam006675a0 = uVar5;
              uRam006675a4 = uVar6;
              puVar7 = puStack_de8;
            }
          }
          else if (DAT_00667580 == 1) {
            DAT_00667598 = iVar16;
            uRam0066759c = uVar23;
            uRam006675a0 = uVar24;
            uRam006675a4 = uVar25;
            puVar7 = DAT_00667588;
            while( true ) {
              puStack_de4 = puVar7;
              puVar7 = puStack_de8;
              local_dd0 = puStack_de4;
              if (0x3b < (int)puStack_de4) break;
              local_dec = 1;
              puStack_de8 = DAT_00667584;
              iVar13 = FUN_00445e60(1);
              piVar15 = (int *)FUN_0043dac0();
              iVar9 = *(int *)(*piVar15 + -0xc);
              FUN_00408780();
              local_dd4 = puVar20;
              if (iVar9 == 0) goto LAB_004713ed;
              if (*(int *)(iVar13 + 8) == 0) {
                FUN_0043dac0();
                FUN_00446340();
                local_e04 = DAT_00667598;
                uStack_e00 = uRam0066759c;
                uStack_dfc = uRam006675a0;
                uStack_df8 = uRam006675a4;
                iVar8 = DAT_00667598;
                uVar10 = uRam0066759c;
                uVar21 = uRam006675a0;
                uVar22 = uRam006675a4;
                iVar16 = FUN_00445e60(DAT_00667598);
                iVar9 = *(int *)(iVar13 + 4);
                iVar13 = *(int *)(iVar16 + 4);
                if ((iVar9 != 0) && (iVar13 != 0)) {
                  *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar9 + 0x3fa);
                  *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar9 + 0x3f9);
                  *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar9 + 0x3f8);
                  FUN_0043ed70();
                  *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar9 + 8);
                  iVar8 = 0xfa;
                  puVar17 = (undefined1 *)(iVar13 + 0xe);
                  puVar18 = (undefined1 *)(iVar9 + 0xd);
                  do {
                    *puVar17 = puVar17[iVar9 - iVar13];
                    puVar17[1] = puVar18[2];
                    puVar17[-1] = *puVar18;
                    puVar17[-2] = puVar18[-1];
                    iVar8 = iVar8 + -1;
                    puVar17 = puVar17 + 4;
                    puVar18 = puVar18 + 4;
                  } while (iVar8 != 0);
                  goto LAB_0047097a;
                }
              }
              else {
                if (DAT_00667598 == 0) {
                  FUN_0043dac0();
                  FUN_004464f0();
                  uVar22 = uRam006675a4;
                  uVar21 = uRam006675a0;
                  uVar10 = uRam0066759c;
                  iVar9 = DAT_00667598;
                  local_dcc = (undefined *)0x0;
                  local_e04 = DAT_00667598;
                  uStack_e00 = uRam0066759c;
                  uStack_dfc = uRam006675a0;
                  uStack_df8 = uRam006675a4;
                  local_dec = 2;
                  puStack_de4 = local_dd0;
                  do {
                    puStack_de8 = DAT_00667584;
                    puStack_de0 = local_dcc;
                    iVar13 = FUN_00445e60(local_dec);
                    piVar15 = (int *)FUN_0043dac0();
                    iVar8 = *(int *)(*piVar15 + -0xc);
                    FUN_00408780();
                    if (iVar8 == 0) break;
                    if (*(int *)(iVar13 + 8) == 0) {
                      DAT_00667598 = iVar9;
                      uRam0066759c = uVar10;
                      uRam006675a0 = uVar21;
                      uRam006675a4 = uVar22;
                      FUN_0043dac0();
                      FUN_00446340();
                      iVar16 = FUN_00445e60(DAT_00667598);
                      iVar8 = *(int *)(iVar13 + 4);
                      iVar13 = *(int *)(iVar16 + 4);
                      if ((iVar8 != 0) && (iVar13 != 0)) {
                        *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar8 + 0x3fa);
                        *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar8 + 0x3f9);
                        *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar8 + 0x3f8);
                        FUN_0043ed70();
                        *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar8 + 8);
                        iVar16 = 0xfa;
                        puVar17 = (undefined1 *)(iVar13 + 0xe);
                        puVar18 = (undefined1 *)(iVar8 + 0xd);
                        do {
                          *puVar17 = puVar17[iVar8 - iVar13];
                          puVar17[1] = puVar18[2];
                          puVar17[-1] = *puVar18;
                          puVar17[-2] = puVar18[-1];
                          iVar16 = iVar16 + -1;
                          puVar17 = puVar17 + 4;
                          puVar18 = puVar18 + 4;
                        } while (iVar16 != 0);
                      }
                    }
                    local_dcc = local_dcc + 1;
                  } while ((int)local_dcc < 0x3c);
                }
LAB_0047097a:
                iVar8 = local_e04;
                uVar10 = uStack_e00;
                uVar21 = uStack_dfc;
                uVar22 = uStack_df8;
              }
              DAT_00667598 = iVar3;
              uRam0066759c = uVar4;
              uRam006675a0 = uVar5;
              uRam006675a4 = uVar6;
              puVar7 = local_dd0 + 1;
              puVar19 = puStack_de4;
            }
          }
          else if ((DAT_00667580 == 2) && (local_dcc = DAT_0066758c, (int)DAT_0066758c < 0x3c)) {
            local_dec = 2;
            DAT_00667598 = iVar16;
            uRam0066759c = uVar23;
            uRam006675a0 = uVar24;
            uRam006675a4 = uVar25;
            do {
              puStack_de8 = DAT_00667584;
              puStack_de4 = DAT_00667588;
              puStack_de0 = local_dcc;
              iVar13 = FUN_00445e60(local_dec);
              piVar15 = (int *)FUN_0043dac0();
              iVar9 = *(int *)(*piVar15 + -0xc);
              FUN_00408780();
              local_dd4 = puVar20;
              if (iVar9 == 0) goto LAB_004713ed;
              if (*(int *)(iVar13 + 8) == 0) {
                FUN_0043dac0();
                FUN_00446340();
                local_e04 = DAT_00667598;
                uStack_e00 = uRam0066759c;
                uStack_dfc = uRam006675a0;
                uStack_df8 = uRam006675a4;
                iVar8 = DAT_00667598;
                uVar10 = uRam0066759c;
                uVar21 = uRam006675a0;
                uVar22 = uRam006675a4;
                iVar16 = FUN_00445e60(DAT_00667598);
                iVar9 = *(int *)(iVar13 + 4);
                iVar13 = *(int *)(iVar16 + 4);
                if (iVar9 != 0) {
                  if (iVar13 != 0) {
                    *(undefined1 *)(iVar13 + 0x3fa) = *(undefined1 *)(iVar9 + 0x3fa);
                    *(undefined1 *)(iVar13 + 0x3f9) = *(undefined1 *)(iVar9 + 0x3f9);
                    *(undefined1 *)(iVar13 + 0x3f8) = *(undefined1 *)(iVar9 + 0x3f8);
                    FUN_0043ed70();
                    *(undefined4 *)(iVar13 + 8) = *(undefined4 *)(iVar9 + 8);
                    iVar8 = 0xfa;
                    puVar17 = (undefined1 *)(iVar13 + 0xe);
                    puVar18 = (undefined1 *)(iVar9 + 0xd);
                    do {
                      *puVar17 = puVar17[iVar9 - iVar13];
                      puVar17[1] = puVar18[2];
                      puVar17[-1] = *puVar18;
                      puVar17[-2] = puVar18[-1];
                      iVar8 = iVar8 + -1;
                      puVar17 = puVar17 + 4;
                      puVar18 = puVar18 + 4;
                    } while (iVar8 != 0);
                    goto LAB_00470af6;
                  }
                }
              }
              else {
LAB_00470af6:
                iVar8 = local_e04;
                uVar10 = uStack_e00;
                uVar21 = uStack_dfc;
                uVar22 = uStack_df8;
              }
              local_dcc = local_dcc + 1;
              DAT_00667598 = iVar3;
              uRam0066759c = uVar4;
              uRam006675a0 = uVar5;
              uRam006675a4 = uVar6;
              puVar7 = puStack_de8;
              puVar19 = puStack_de4;
            } while ((int)local_dcc < 0x3c);
          }
        }
        puStack_de4 = puVar19;
        puStack_de8 = puVar7;
        iVar9 = local_df0;
        DAT_00667598 = iVar8;
        uRam0066759c = uVar10;
        uRam006675a0 = uVar21;
        uRam006675a4 = uVar22;
        iVar8 = FUN_004816f0();
        if (iVar8 != 0) {
          uVar10 = FUN_00445c00(DAT_00667598);
          *(undefined4 *)(iVar8 + 0x68) = uVar10;
          FUN_00485460();
        }
      }
      FUN_0046c3e0();
      FUN_0046c570();
      InvalidateRect(*(HWND *)(iVar9 + 0x20),(RECT *)0x0,1);
      FUN_004442b0();
      local_8._0_1_ = 0x18;
      LOCK();
      piVar15 = (int *)(local_dc8 + -4);
      iVar9 = *piVar15;
      *piVar15 = *piVar15 + -1;
      UNLOCK();
      if (iVar9 + -1 < 1) {
        (**(code **)(**(int **)(local_dc8 + -0x10) + 4))();
      }
      local_8._0_1_ = 0x17;
      LOCK();
      piVar15 = (int *)(local_df4 + -4);
      iVar9 = *piVar15;
      *piVar15 = *piVar15 + -1;
      UNLOCK();
      if (iVar9 + -1 < 1) {
        (**(code **)(**(int **)(local_df4 + -0x10) + 4))();
      }
    }
    local_8._0_1_ = 0x16;
    LOCK();
    piVar15 = (int *)(puVar20 + -4);
    iVar9 = *piVar15;
    *piVar15 = *piVar15 + -1;
    UNLOCK();
  }
  if (iVar9 + -1 < 1) {
    (**(code **)(**(int **)(puVar20 + -0x10) + 4))();
  }
  FUN_0049b4c9();
LAB_0047167a:
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D3 FUN_0046a820 @ 0046a820

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_0046a820(int *param_1,undefined4 param_2,int param_3)

{
  int *piVar1;
  int iVar2;
  uint uVar3;
  int local_18;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005df568;
  local_10 = ExceptionList;
  uVar3 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  if (param_3 == 2) {
    DAT_00667598 = 0xffffffff;
    FUN_0043e310();
    local_8 = 0;
    FUN_0043ee30(local_18 + -0x10);
    FUN_0046d090();
    FUN_004816f0();
    FUN_00480510();
    (**(code **)(*param_1 + 0x184))();
    local_8 = 0xffffffff;
    LOCK();
    piVar1 = (int *)(local_18 + -4);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 + -1 < 1) {
      (**(code **)(**(int **)(local_18 + -0x10) + 4))();
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(uVar3 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D3 FUN_0046abb0 @ 0046abb0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_0046abb0(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int *piVar3;
  int *piVar4;
  RECT *pRVar5;
  int local_214;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005df5f1;
  local_10 = ExceptionList;
  uVar2 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  if (param_3 == 2) {
    piVar3 = (int *)FUN_004816f0();
    if ((piVar3 == (int *)0x0) || (piVar3[0x16] == 0)) {
      CKeyboardHook::StopHook((CKeyboardHook *)(param_1 + 0x1e8));
      *(undefined4 *)(param_1 + 0x1ec) = 0;
      FUN_0046afa0();
      piVar3[8] = 0;
      FUN_0043e310();
      local_8 = 2;
      FUN_0043ee30(local_214 + -0x10);
      FUN_0046d090();
      local_8 = 0xffffffff;
      LOCK();
      piVar3 = (int *)(local_214 + -4);
      iVar1 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar1 + -1 < 1) {
        (**(code **)(**(int **)(local_214 + -0x10) + 4))();
      }
    }
    else if (*(int *)(param_1 + 0x1e4) == 0) {
      piVar3[0x16] = 0;
      pRVar5 = (RECT *)(**(code **)(*piVar3 + 0x14))();
      InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar5,1);
      FUN_0043ee30();
      local_8 = 0;
      FUN_0043ee30();
      local_8 = 0xffffffff;
      FUN_00457970();
      local_8 = 1;
      FUN_004935d9();
      FUN_00457b30();
    }
    else {
      CKeyboardHook::StartHook((CKeyboardHook *)(param_1 + 0x1e8),*(HWND__ **)(param_1 + 0x20));
      *(undefined4 *)(param_1 + 0x1ec) = 1;
      *(undefined1 *)(param_1 + 0x1f0) = 0;
      *(undefined4 *)(param_1 + 500) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x1e4) + 8) = 0;
      *(undefined1 *)(*(int *)(param_1 + 0x1e4) + 0x3fa) = 0;
      piVar4 = (int *)FUN_004816f0();
      if (piVar4 != (int *)0x0) {
        piVar4[0x1b] = -1;
        piVar4[0x1d] = 0;
        pRVar5 = (RECT *)(**(code **)(*piVar4 + 0x14))();
        InvalidateRect(*(HWND *)(param_1 + 0x20),pRVar5,1);
      }
      FUN_0046afa0();
      piVar3[8] = 0;
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(uVar2 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D3 FUN_00431010 @ 00431010

void FUN_00431010(int param_1,int param_2)

{
  wchar_t *pwVar1;
  char cVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  undefined4 *puVar6;
  long lVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  long lVar11;
  long lVar12;
  int iVar13;
  uint uVar14;
  int iVar15;
  undefined *puVar16;
  uint *puVar17;
  undefined1 local_8c [4];
  undefined1 local_88 [4];
  undefined1 local_84 [4];
  undefined1 local_80 [4];
  undefined1 local_7c [4];
  undefined1 local_78 [4];
  undefined1 local_74 [4];
  undefined1 local_70 [4];
  undefined1 local_6c [4];
  undefined1 local_68 [4];
  int local_64;
  undefined **local_60 [6];
  undefined1 local_48;
  int local_44;
  int local_40;
  undefined1 local_3a;
  undefined1 local_39;
  undefined4 *local_38;
  int local_34;
  uint local_30;
  int local_2c;
  undefined4 local_28;
  undefined4 *local_24;
  int local_20;
  wchar_t *local_1c;
  int local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined **local_8;
  
  puStack_c = &LAB_005d9a46;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_60 + 0x17);
  ExceptionList = &local_10;
  local_8 = (undefined **)0x0;
  iVar3 = FUN_0043ee30();
  iVar3 = iVar3 + 0x10;
  local_8._0_1_ = 1;
  local_40 = iVar3;
  CStdioFile::CStdioFile((CStdioFile *)local_60);
  local_60[0] = CStdioFileEx::vftable;
  local_48 = 0;
  local_8._0_1_ = 2;
  piVar4 = (int *)FUN_004965dc();
  if (piVar4 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00();
  }
  iVar5 = (**(code **)(*piVar4 + 0xc))();
  iVar5 = iVar5 + 0x10;
  local_8._0_1_ = 3;
  local_18 = iVar5;
  local_64 = FUN_00441850(iVar3,0x100002);
  if (local_64 != 0) {
    local_64 = 0;
    FUN_0043e990();
    local_8._0_1_ = 4;
    iVar5 = FUN_00441920();
    if ((iVar5 == 0) || (cVar2 = FUN_0043d2e0(&local_18), cVar2 != '\0')) {
LAB_00432739:
      iVar5 = local_18;
    }
    else {
      uVar14 = 0;
      local_28 = 0;
      iVar5 = FUN_00441920();
      if (iVar5 == 0) goto LAB_00432739;
      do {
        iVar5 = local_18;
        if (0x16 < uVar14) goto LAB_00432739;
        if (*(int *)(local_18 + -0xc) < 0) {
          iVar15 = -1;
        }
        else {
          iVar15 = FUN_005b8325(local_18);
          if (iVar15 == 0) {
            iVar15 = -1;
          }
          else {
            iVar15 = iVar15 - iVar5 >> 1;
          }
        }
        local_34 = *(int *)(iVar5 + -0xc);
        if ((iVar15 < 1) || (local_34 + -1 < iVar15)) goto LAB_0043273c;
        FUN_0043d400(&local_30);
        local_8._0_1_ = 5;
        FUN_0043ed70();
        local_8._0_1_ = 4;
        LOCK();
        piVar4 = (int *)(local_30 - 4);
        iVar5 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        if (iVar5 + -1 < 1) {
          (**(code **)(**(int **)(local_30 - 0x10) + 4))();
        }
        puVar6 = (undefined4 *)FUN_0043ee30();
        local_24 = puVar6 + 4;
        local_8._0_1_ = 6;
        local_20 = param_1 * 0x3ec + local_28 * 8;
        FUN_0043ed70();
        local_8._0_1_ = 4;
        LOCK();
        piVar4 = puVar6 + 3;
        iVar5 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        if (iVar5 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))();
        }
        FUN_0043d470(&local_2c);
        local_8._0_1_ = 7;
        FUN_0043ed70();
        local_8._0_1_ = 4;
        LOCK();
        piVar4 = (int *)(local_2c + -4);
        iVar5 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        if (iVar5 + -1 < 1) {
          (**(code **)(**(int **)(local_2c + -0x10) + 4))();
        }
        puVar6 = (undefined4 *)FUN_0043ee30();
        local_24 = puVar6 + 4;
        local_8._0_1_ = 8;
        FUN_0043ed70();
        local_8._0_1_ = 4;
        LOCK();
        piVar4 = puVar6 + 3;
        iVar5 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        if (iVar5 + -1 < 1) {
          (**(code **)(*(int *)*puVar6 + 4))();
        }
        uVar14 = local_28 + 1;
        local_28 = uVar14;
        if (uVar14 == 0x17) goto LAB_004312a9;
        iVar5 = FUN_00441920();
      } while (iVar5 != 0);
      if (uVar14 < 0x17) goto LAB_00432739;
LAB_004312a9:
      local_24 = (undefined4 *)(param_1 * 0x3ec);
      iVar5 = FUN_00441920();
      if (iVar5 == 0) goto LAB_00432739;
      iVar15 = FUN_0043d520(&DAT_00625264);
      iVar5 = local_18;
      if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
        FUN_0043ded0(&local_20,iVar15 + 1);
        local_8._0_1_ = 9;
        FUN_0043ed70();
        local_8._0_1_ = 4;
        FUN_00408780();
        lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
        *(char *)((undefined4 *)(param_1 * 0x3ec) + 0x270707) = (char)lVar7;
        uVar14 = 0;
        do {
          iVar5 = FUN_00441920();
          if (iVar5 == 0) goto LAB_00432739;
          iVar15 = FUN_0043d520(&DAT_00625264);
          iVar5 = local_18;
          if ((iVar15 < 1) || (*(int *)(local_18 + -0xc) + -1 < iVar15)) goto LAB_0043273c;
          FUN_0043ded0(&local_20,iVar15 + 1);
          local_8._0_1_ = 10;
          FUN_0043ed70();
          local_8._0_1_ = 4;
          FUN_00408780();
          lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
          uVar8 = uVar14;
          if (7 < (int)uVar14) {
            uVar8 = 0;
          }
          *(short *)(&DAT_009c1c1e + (int)local_24 + uVar8 * 2) = (short)lVar7;
          iVar5 = FUN_00441920();
          if (iVar5 == 0) goto LAB_00432739;
          iVar15 = FUN_0043d520(&DAT_00625264);
          iVar5 = local_18;
          if ((iVar15 < 1) || (*(int *)(local_18 + -0xc) + -1 < iVar15)) goto LAB_0043273c;
          FUN_0043ded0(&local_2c,iVar15 + 1);
          local_8._0_1_ = 0xb;
          FUN_0043ed70();
          local_8._0_1_ = 4;
          FUN_00408780();
          lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
          uVar8 = uVar14;
          if (7 < (int)uVar14) {
            uVar8 = 0;
          }
          uVar14 = uVar14 + 1;
          *(short *)(&DAT_009c1c2e + (int)local_24 + uVar8 * 2) = (short)lVar7;
        } while (uVar14 < 8);
        iVar5 = FUN_00441920();
        if (iVar5 == 0) goto LAB_00432739;
        iVar15 = FUN_0043d520(&DAT_00625264);
        iVar5 = local_18;
        if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
          FUN_0043ded0(&local_20,iVar15 + 1);
          local_8._0_1_ = 0xc;
          FUN_0043ed70();
          local_8._0_1_ = 4;
          FUN_00408780();
          lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
          local_28 = 0;
          *(char *)((int)local_24 + 0x9c1c3e) = (char)lVar7;
          do {
            iVar5 = FUN_00441920();
            if (iVar5 == 0) goto LAB_00432739;
            iVar15 = FUN_0043d520(&DAT_00625264);
            iVar5 = local_18;
            if ((iVar15 < 1) || (*(int *)(local_18 + -0xc) + -1 < iVar15)) goto LAB_0043273c;
            local_2c = iVar15 + 1;
            FUN_0043ded0(&local_20,local_2c);
            local_8._0_1_ = 0xd;
            FUN_0043ed70();
            local_8._0_1_ = 4;
            FUN_00408780();
            uVar8 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
            iVar5 = local_2c;
            FUN_0043ded0(&local_30,local_2c + 2);
            local_8._0_1_ = 0xe;
            FUN_0043ed70();
            local_8._0_1_ = 4;
            FUN_00408780();
            uVar9 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
            FUN_0043ded0(&local_34,iVar5 + 4);
            local_8._0_1_ = 0xf;
            FUN_0043ed70();
            local_8._0_1_ = 4;
            FUN_00408780();
            uVar10 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
            uVar14 = local_28;
            if (7 < (int)local_28) {
              uVar14 = 0;
            }
            local_28 = local_28 + 1;
            local_24[uVar14 + 0x270710] = ((uVar10 & 0xff) << 8 | uVar9 & 0xff) << 8 | uVar8 & 0xff;
          } while (local_28 < 8);
          iVar5 = FUN_00441920();
          if (iVar5 == 0) goto LAB_00432739;
          iVar15 = FUN_0043d520(&DAT_00625264);
          iVar5 = local_18;
          if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
            FUN_0043ded0(&local_20,iVar15 + 1);
            local_8._0_1_ = 0x10;
            FUN_0043ed70();
            local_8._0_1_ = 4;
            FUN_00408780();
            lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
            puVar6 = local_24;
            *(char *)(local_24 + 0x270718) = (char)lVar7;
            iVar5 = FUN_00441920();
            if (iVar5 == 0) goto LAB_00432739;
            iVar15 = FUN_0043d520(&DAT_00625264);
            iVar5 = local_18;
            if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
              FUN_0043ded0(&local_20,iVar15 + 1);
              local_8._0_1_ = 0x11;
              FUN_0043ed70();
              local_8._0_1_ = 4;
              FUN_00408780();
              lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
              *(char *)((int)puVar6 + 0x9c1c61) = (char)lVar7;
              iVar5 = FUN_00441920();
              if (iVar5 == 0) goto LAB_00432739;
              iVar15 = FUN_0043d520(&DAT_00625264);
              iVar5 = local_18;
              if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                FUN_0043d470(&local_20);
                local_8._0_1_ = 0x12;
                FUN_0043ed70();
                local_8._0_1_ = 4;
                FUN_00408780();
                FUN_0043eea0(&local_1c);
                FUN_0043daf0();
                iVar5 = FUN_00441920();
                if (iVar5 == 0) goto LAB_00432739;
                iVar15 = FUN_0043d520(&DAT_00625264);
                iVar5 = local_18;
                if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                  local_2c = iVar15 + 1;
                  FUN_0043ded0(&local_20,local_2c);
                  local_8._0_1_ = 0x13;
                  FUN_0043ed70();
                  local_8._0_1_ = 4;
                  FUN_00408780();
                  lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                  iVar5 = local_2c;
                  FUN_0043ded0(&local_20,local_2c + 2);
                  local_8._0_1_ = 0x14;
                  FUN_0043ed70();
                  local_8._0_1_ = 4;
                  FUN_00408780();
                  lVar11 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                  FUN_0043ded0(&local_20,iVar5 + 4);
                  local_8._0_1_ = 0x15;
                  FUN_0043ed70();
                  local_8._0_1_ = 4;
                  FUN_00408780();
                  lVar12 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                  *(char *)((int)local_24 + 0x9c19ea) = (char)lVar12;
                  *(char *)(local_24 + 0x27067a) = (char)lVar7;
                  *(char *)((int)local_24 + 0x9c19e9) = (char)lVar11;
                  iVar5 = FUN_00441920();
                  if (iVar5 == 0) goto LAB_00432739;
                  iVar15 = FUN_0043d520(&DAT_00625264);
                  iVar5 = local_18;
                  if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                    FUN_0043d470(&local_20);
                    local_8._0_1_ = 0x16;
                    FUN_0043ed70();
                    local_8._0_1_ = 4;
                    FUN_00408780();
                    FUN_0043eea0(&local_1c);
                    FUN_004498b0();
                    iVar5 = FUN_00441920();
                    if (iVar5 == 0) goto LAB_00432739;
                    iVar15 = FUN_0043d520(&DAT_00625264);
                    iVar5 = local_18;
                    if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                      local_2c = iVar15 + 1;
                      FUN_0043ded0(&local_20,local_2c);
                      local_8._0_1_ = 0x17;
                      FUN_0043ed70();
                      local_8._0_1_ = 4;
                      FUN_00408780();
                      lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                      iVar5 = local_2c;
                      FUN_0043ded0(&local_20,local_2c + 2);
                      local_8._0_1_ = 0x18;
                      FUN_0043ed70();
                      local_8._0_1_ = 4;
                      FUN_00408780();
                      lVar11 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                      FUN_0043ded0(&local_20,iVar5 + 4);
                      local_8._0_1_ = 0x19;
                      FUN_0043ed70();
                      local_8._0_1_ = 4;
                      FUN_00408780();
                      lVar12 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                      *(char *)((int)local_24 + 0x9c19f6) = (char)lVar12;
                      *(char *)(local_24 + 0x27067d) = (char)lVar7;
                      *(char *)((int)local_24 + 0x9c19f5) = (char)lVar11;
                      iVar5 = FUN_00441920();
                      if (iVar5 == 0) goto LAB_00432739;
                      iVar15 = FUN_0043d520(&DAT_00625264);
                      iVar5 = local_18;
                      if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                        FUN_0043ded0(&local_20,iVar15 + 1);
                        local_8._0_1_ = 0x1a;
                        FUN_0043ed70();
                        local_8._0_1_ = 4;
                        FUN_00408780();
                        lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                        *(char *)(local_24 + 0x27067b) = (char)lVar7;
                        iVar5 = FUN_00441920();
                        if (iVar5 == 0) goto LAB_00432739;
                        iVar15 = FUN_0043d520(&DAT_00625264);
                        puVar6 = local_24;
                        iVar5 = local_18;
                        if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                          iVar15 = iVar15 + 1;
                          iVar3 = 0;
                          do {
                            FUN_0043ded0(&local_20,iVar15);
                            local_8._0_1_ = 0x1b;
                            FUN_0043ed70();
                            local_8._0_1_ = 4;
                            FUN_00408780();
                            lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                            (&DAT_009c19f7 + (int)puVar6)[iVar3] = (char)lVar7;
                            iVar3 = iVar3 + 1;
                            iVar15 = iVar15 + 3;
                          } while (iVar3 < 10);
                          iVar5 = FUN_00441920();
                          iVar3 = local_40;
                          if (iVar5 == 0) goto LAB_00432739;
                          iVar15 = FUN_0043d520(&DAT_00625264);
                          puVar6 = local_24;
                          iVar5 = local_18;
                          if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                            iVar15 = iVar15 + 1;
                            iVar3 = 0;
                            do {
                              FUN_0043ded0(&local_20,iVar15);
                              local_8._0_1_ = 0x1c;
                              FUN_0043ed70();
                              local_8._0_1_ = 4;
                              FUN_00408780();
                              lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                              (&DAT_009c1a01 + (int)puVar6)[iVar3] = (char)lVar7;
                              iVar3 = iVar3 + 1;
                              iVar15 = iVar15 + 3;
                            } while (iVar3 < 10);
                            iVar5 = FUN_00441920();
                            iVar3 = local_40;
                            if (iVar5 == 0) goto LAB_00432739;
                            iVar15 = FUN_0043d520(&DAT_00625264);
                            iVar5 = local_18;
                            if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                              iVar15 = iVar15 + 1;
                              local_28 = 10;
                              puVar16 = &DAT_009c1a0b + (int)local_24;
                              do {
                                iVar3 = 0;
                                do {
                                  FUN_0043ded0(&local_20,iVar15);
                                  local_8._0_1_ = 0x1d;
                                  FUN_0043ed70();
                                  local_8._0_1_ = 4;
                                  FUN_00408780();
                                  lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                  puVar16[iVar3] = (char)lVar7;
                                  iVar3 = iVar3 + 1;
                                  iVar15 = iVar15 + 3;
                                } while (iVar3 < 10);
                                puVar16 = puVar16 + 10;
                                local_28 = local_28 - 1;
                              } while (local_28 != 0);
                              iVar5 = FUN_00441920();
                              iVar3 = local_40;
                              if (iVar5 == 0) goto LAB_00432739;
                              local_20 = FUN_0043d520(&DAT_00625264);
                              iVar5 = local_18;
                              if ((0 < local_20) && (local_20 <= *(int *)(local_18 + -0xc) + -1)) {
                                local_34 = 10;
                                iVar3 = local_20 + 1;
                                puVar17 = local_24 + 0x27069c;
                                do {
                                  local_28 = 10;
                                  do {
                                    FUN_0043ded0(&local_20,iVar3);
                                    local_8._0_1_ = 0x1e;
                                    FUN_0043ed70();
                                    local_8._0_1_ = 4;
                                    FUN_00408780();
                                    uVar14 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                    FUN_0043ded0(&local_2c,iVar3 + 2);
                                    local_8._0_1_ = 0x1f;
                                    FUN_0043ed70();
                                    local_8._0_1_ = 4;
                                    FUN_00408780();
                                    uVar8 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                    FUN_0043ded0(&local_30,iVar3 + 4);
                                    local_8._0_1_ = 0x20;
                                    FUN_0043ed70();
                                    local_8._0_1_ = 4;
                                    FUN_00408780();
                                    uVar9 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                    iVar3 = iVar3 + 7;
                                    *puVar17 = ((uVar9 & 0xff) << 8 | uVar8 & 0xff) << 8 |
                                               uVar14 & 0xff;
                                    puVar17 = puVar17 + 1;
                                    local_28 = local_28 - 1;
                                  } while (local_28 != 0);
                                  local_34 = local_34 + -1;
                                } while (local_34 != 0);
                                iVar5 = FUN_00441920();
                                iVar3 = local_40;
                                if (iVar5 == 0) goto LAB_00432739;
                                iVar15 = FUN_0043d520(&DAT_00625264);
                                puVar6 = local_24;
                                iVar5 = local_18;
                                if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                                  iVar15 = iVar15 + 1;
                                  iVar3 = 0;
                                  do {
                                    FUN_0043ded0(&local_20,iVar15);
                                    local_8._0_1_ = 0x21;
                                    FUN_0043ed70();
                                    local_8._0_1_ = 4;
                                    FUN_00408780();
                                    lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                    *(char *)((int)puVar6 + (int)(&DAT_009c1c00 + iVar3)) =
                                         (char)lVar7;
                                    iVar3 = iVar3 + 1;
                                    iVar15 = iVar15 + 3;
                                  } while (iVar3 < 10);
                                  iVar5 = FUN_00441920();
                                  iVar3 = local_40;
                                  if (iVar5 == 0) goto LAB_00432739;
                                  iVar15 = FUN_0043d520(&DAT_00625264);
                                  iVar5 = local_18;
                                  if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                                    FUN_0043d470(&local_20);
                                    local_8._0_1_ = 0x22;
                                    FUN_0043ed70();
                                    local_8._0_1_ = 4;
                                    FUN_00408780();
                                    FUN_0043eea0(&local_1c);
                                    FUN_00449b40();
                                    iVar5 = FUN_00441920();
                                    if (iVar5 == 0) goto LAB_00432739;
                                    iVar15 = FUN_0043d520(&DAT_00625264);
                                    iVar5 = local_18;
                                    if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1))
                                    {
                                      local_2c = iVar15 + 1;
                                      FUN_0043ded0(&local_20,local_2c);
                                      local_8._0_1_ = 0x23;
                                      FUN_0043ed70();
                                      local_8._0_1_ = 4;
                                      FUN_00408780();
                                      lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                      iVar5 = local_2c;
                                      FUN_0043ded0(&local_20,local_2c + 2);
                                      local_8._0_1_ = 0x24;
                                      FUN_0043ed70();
                                      local_8._0_1_ = 4;
                                      FUN_00408780();
                                      lVar11 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                      FUN_0043ded0(&local_20,iVar5 + 4);
                                      local_8._0_1_ = 0x25;
                                      FUN_0043ed70();
                                      local_8._0_1_ = 4;
                                      FUN_00408780();
                                      lVar12 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                      puVar6 = local_24;
                                      *(char *)((int)local_24 + 0x9c1c12) = (char)lVar12;
                                      *(char *)(local_24 + 0x270704) = (char)lVar7;
                                      *(char *)((int)local_24 + 0x9c1c11) = (char)lVar11;
                                      iVar5 = FUN_00441920();
                                      if (iVar5 == 0) goto LAB_00432739;
                                      iVar15 = FUN_0043d520(&DAT_00625264);
                                      iVar5 = local_18;
                                      if ((0 < iVar15) && (iVar15 <= *(int *)(local_18 + -0xc) + -1)
                                         ) {
                                        FUN_0043ded0(&local_20,iVar15 + 1);
                                        local_8._0_1_ = 0x26;
                                        FUN_0043ed70();
                                        local_8._0_1_ = 4;
                                        FUN_00408780();
                                        lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                        *(char *)((int)puVar6 + 0x9c1c0a) = (char)lVar7;
                                        iVar5 = FUN_00441920();
                                        if (iVar5 == 0) goto LAB_00432739;
                                        iVar15 = FUN_0043d520(&DAT_00625264);
                                        iVar5 = local_18;
                                        if ((0 < iVar15) &&
                                           (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                                          FUN_0043ded0(&local_20,iVar15 + 1);
                                          local_8._0_1_ = 0x27;
                                          FUN_0043ed70();
                                          local_8._0_1_ = 4;
                                          FUN_00408780();
                                          lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                          *(char *)((int)puVar6 + 0x9c1c13) = (char)lVar7;
                                          iVar5 = FUN_00441920();
                                          if (iVar5 == 0) goto LAB_00432739;
                                          iVar15 = FUN_0043d520(&DAT_00625264);
                                          iVar5 = local_18;
                                          if ((0 < iVar15) &&
                                             (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                                            FUN_0043ded0(&local_20,iVar15 + 1);
                                            local_8._0_1_ = 0x28;
                                            FUN_0043ed70();
                                            local_8._0_1_ = 4;
                                            FUN_00408780();
                                            lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                            *(char *)(puVar6 + 0x270705) = (char)lVar7;
                                            iVar5 = FUN_00441920();
                                            if (iVar5 == 0) goto LAB_00432739;
                                            iVar15 = FUN_0043d520(&DAT_00625264);
                                            iVar5 = local_18;
                                            if ((0 < iVar15) &&
                                               (iVar15 <= *(int *)(local_18 + -0xc) + -1)) {
                                              local_2c = iVar15 + 1;
                                              FUN_0043ded0(&local_20,local_2c);
                                              local_8._0_1_ = 0x29;
                                              FUN_0043ed70();
                                              local_8._0_1_ = 4;
                                              FUN_00408780();
                                              uVar14 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                              iVar5 = local_2c;
                                              FUN_0043ded0(&local_20,local_2c + 2);
                                              local_8._0_1_ = 0x2a;
                                              FUN_0043ed70();
                                              local_8._0_1_ = 4;
                                              FUN_00408780();
                                              uVar8 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                              FUN_0043ded0(&local_20,iVar5 + 4);
                                              local_8._0_1_ = 0x2b;
                                              FUN_0043ed70();
                                              local_8._0_1_ = 4;
                                              FUN_00408780();
                                              uVar9 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                              local_24[0x270706] =
                                                   ((uVar9 & 0xff) << 8 | uVar8 & 0xff) << 8 |
                                                   uVar14 & 0xff;
                                              local_38 = local_24 + 0x27061e;
                                              local_30 = 0;
                                              do {
                                                local_34 = FUN_004496c0();
                                                iVar5 = FUN_00441920();
                                                if (iVar5 == 0) goto LAB_00432739;
                                                iVar15 = FUN_0043d520(&DAT_00625264);
                                                iVar5 = local_18;
                                                if ((iVar15 < 1) ||
                                                   (*(int *)(local_18 + -0xc) + -1 < iVar15))
                                                goto LAB_0043273c;
                                                FUN_0043d470(&local_20);
                                                local_8._0_1_ = 0x2c;
                                                FUN_0043ed70();
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                FUN_0043eea0(&local_1c);
                                                FUN_0043daf0();
                                                iVar5 = FUN_00441920();
                                                if (iVar5 == 0) goto LAB_00432739;
                                                iVar15 = FUN_0043d520(&DAT_00625264);
                                                iVar5 = local_18;
                                                if ((iVar15 < 1) ||
                                                   (*(int *)(local_18 + -0xc) + -1 < iVar15))
                                                goto LAB_0043273c;
                                                FUN_0043d470(&local_2c);
                                                local_8._0_1_ = 0x2d;
                                                FUN_0043ed70();
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                FUN_0043eea0(&local_1c);
                                                FUN_004498b0();
                                                iVar5 = FUN_00441920();
                                                if (iVar5 == 0) goto LAB_00432739;
                                                iVar15 = FUN_0043d520(&DAT_00625264);
                                                iVar5 = local_18;
                                                if ((iVar15 < 1) ||
                                                   (*(int *)(local_18 + -0xc) + -1 < iVar15))
                                                goto LAB_0043273c;
                                                local_44 = iVar15 + 1;
                                                FUN_0043ded0(local_68,local_44);
                                                local_8._0_1_ = 0x2e;
                                                FUN_0043ed70();
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                                iVar5 = local_44;
                                                FUN_0043ded0(local_6c,local_44 + 2);
                                                local_8._0_1_ = 0x2f;
                                                FUN_0043ed70();
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                lVar11 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                                FUN_0043ded0(local_70,iVar5 + 4);
                                                local_8._0_1_ = 0x30;
                                                FUN_0043ed70();
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                lVar12 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                                *(char *)(local_34 + 10) = (char)lVar12;
                                                *(char *)(local_34 + 8) = (char)lVar7;
                                                *(char *)(local_34 + 9) = (char)lVar11;
                                                iVar5 = FUN_00441920();
                                                if (iVar5 == 0) goto LAB_00432739;
                                                iVar15 = FUN_0043d520(&DAT_00625264);
                                                iVar5 = local_18;
                                                if ((iVar15 < 0) ||
                                                   (*(int *)(local_18 + -0xc) + -1 <= iVar15))
                                                goto LAB_0043273c;
                                                FUN_0043d470(local_74);
                                                local_8._0_1_ = 0x31;
                                                FUN_0043ed70();
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                lVar7 = __wtol(local_1c);
                                                iVar15 = *(int *)(local_34 + 0x10);
                                                *(long *)(local_34 + 0xc) = lVar7;
                                                local_44 = iVar15;
                                                iVar5 = FUN_00441920();
                                                if (iVar5 == 0) goto LAB_00432739;
                                                iVar13 = FUN_0043d520(&DAT_00625264);
                                                iVar5 = local_18;
                                                if ((iVar13 < 0) ||
                                                   (*(int *)(local_18 + -0xc) + -1 < iVar13))
                                                goto LAB_0043273c;
                                                FUN_0043d470(local_78);
                                                local_8._0_1_ = 0x32;
                                                FUN_0043ed70();
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                FUN_0043eea0(&local_1c);
                                                FUN_0043daf0();
                                                iVar5 = FUN_00441920();
                                                if (iVar5 == 0) goto LAB_00432739;
                                                iVar13 = FUN_0043d520(&DAT_00625264);
                                                iVar5 = local_18;
                                                if ((iVar13 < 0) ||
                                                   (*(int *)(local_18 + -0xc) + -1 <= iVar13))
                                                goto LAB_0043273c;
                                                FUN_0043d470(local_7c);
                                                local_8._0_1_ = 0x33;
                                                FUN_0043ed70();
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                lVar7 = __wtol(local_1c);
                                                *(long *)(iVar15 + 8) = lVar7;
                                                iVar5 = FUN_00441920();
                                                if (iVar5 == 0) goto LAB_00432739;
                                                iVar15 = FUN_0043d520(&DAT_00625264);
                                                iVar5 = local_18;
                                                if (((iVar15 < 0) ||
                                                    (*(int *)(local_18 + -0xc) + -1 <= iVar15)) ||
                                                   (*(int *)(local_18 + -0xc) - iVar15 != 0x7d1))
                                                goto LAB_0043273c;
                                                FUN_0043d470(&local_24);
                                                local_8._0_1_ = 0x34;
                                                uVar14 = 0;
                                                do {
                                                  FUN_0043ded0(local_80,uVar14);
                                                  local_8._0_1_ = 0x35;
                                                  FUN_0043ed70();
                                                  local_8._0_1_ = 0x34;
                                                  FUN_00408780();
                                                  lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                                  local_39 = (undefined1)lVar7;
                                                  FUN_0043ded0(local_84,uVar14 + 2);
                                                  local_8._0_1_ = 0x36;
                                                  FUN_0043ed70();
                                                  local_8._0_1_ = 0x34;
                                                  FUN_00408780();
                                                  lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                                  local_3a = (undefined1)lVar7;
                                                  FUN_0043ded0(local_88,uVar14 + 4);
                                                  local_8._0_1_ = 0x37;
                                                  FUN_0043ed70();
                                                  local_8._0_1_ = 0x34;
                                                  FUN_00408780();
                                                  lVar7 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                                  FUN_0043ded0(local_8c,uVar14 + 6);
                                                  local_8._0_1_ = 0x38;
                                                  FUN_0043ed70();
                                                  local_8._0_1_ = 0x34;
                                                  FUN_00408780();
                                                  lVar11 = _wcstol(local_1c,(wchar_t **)0x0,0x10);
                                                  local_28 = CONCAT13((char)lVar11,
                                                                      CONCAT12((char)lVar7,
                                                                               CONCAT11(local_3a,
                                                  local_39)));
                                                  FUN_004436d0(uVar14 >> 3);
                                                  uVar14 = uVar14 + 8;
                                                } while ((int)uVar14 < 2000);
                                                local_8._0_1_ = 4;
                                                FUN_00408780();
                                                local_30 = local_30 + 1;
                                                iVar3 = local_40;
                                              } while (local_30 < 9);
                                              local_64 = 1;
                                              iVar5 = local_18;
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
LAB_0043273c:
    FUN_0049acc0();
    local_8._0_1_ = 3;
    LOCK();
    pwVar1 = local_1c + -2;
    iVar15 = *(int *)pwVar1;
    *(int *)pwVar1 = *(int *)pwVar1 + -1;
    UNLOCK();
    if (iVar15 + -1 < 1) {
      (**(code **)(**(int **)(local_1c + -8) + 4))();
    }
    if (local_64 != 0) goto LAB_004327d6;
  }
  FUN_004474a0();
  FUN_00447290(&local_30,param_1 + 0xc);
  local_8._0_1_ = 0x39;
  local_38 = (undefined4 *)(local_8c + -0x14);
  FUN_0043ee30(local_30 - 0x10);
  FUN_00432860(param_1);
  local_8._0_1_ = 3;
  LOCK();
  piVar4 = (int *)(local_30 - 4);
  iVar15 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar15 + -1 < 1) {
    (**(code **)(**(int **)(local_30 - 0x10) + 4))();
  }
LAB_004327d6:
  local_8._0_1_ = 2;
  LOCK();
  piVar4 = (int *)(iVar5 + -4);
  iVar15 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar15 + -1 < 1) {
    (**(code **)(**(int **)(iVar5 + -0x10) + 4))();
  }
  CStdioFile::~CStdioFile((CStdioFile *)local_60);
  local_8 = (undefined **)((uint)local_8._1_3_ << 8);
  LOCK();
  piVar4 = (int *)(iVar3 + -4);
  iVar5 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar5 + -1 < 1) {
    (**(code **)(**(int **)(iVar3 + -0x10) + 4))();
  }
  local_8 = (undefined **)0xffffffff;
  LOCK();
  piVar4 = (int *)(param_2 + -4);
  iVar3 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar3 + -1 < 1) {
    (**(code **)(**(int **)(param_2 + -0x10) + 4))();
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_60 + 0x17));
  return;
}


// ===== D3 FUN_0042f4a0 @ 0042f4a0

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0042f4a0(void)

{
  undefined4 **ppuVar1;
  undefined4 ***pppuVar2;
  undefined4 *puVar3;
  int iVar4;
  char cVar5;
  int *piVar6;
  int iVar7;
  undefined4 ****ppppuVar8;
  undefined4 ****ppppuVar9;
  int extraout_ECX;
  undefined4 ****ppppuVar10;
  undefined *puVar11;
  uint uVar12;
  undefined4 ***pppuVar13;
  undefined4 ****ppppuStack_6c;
  uint uStack_68;
  undefined **local_58 [6];
  undefined1 local_40;
  int local_3c;
  undefined1 *local_38;
  undefined4 *local_34;
  int local_30;
  uint local_2c;
  undefined4 ****local_28;
  undefined4 *local_24;
  int local_20;
  int local_1c;
  undefined4 ***local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined **local_8;
  
  local_8 = (undefined **)0xffffffff;
  puStack_c = &LAB_005d9730;
  local_10 = ExceptionList;
  uStack_68 = DAT_00659ffc ^ (uint)(local_58 + 0x15);
  ExceptionList = &local_10;
  ppppuStack_6c = (undefined4 ****)0x6247fc;
  FUN_0043e310(&local_14,&DAT_009c17ec);
  local_8 = (undefined **)0x0;
  ppppuStack_6c = (undefined4 ****)0x42f4f0;
  CStdioFile::CStdioFile((CStdioFile *)local_58);
  local_58[0] = CStdioFileEx::vftable;
  local_40 = 0;
  local_8._0_1_ = 1;
  ppppuStack_6c = (undefined4 ****)0x42f504;
  piVar6 = (int *)FUN_004965dc();
  if (piVar6 == (int *)0x0) {
    ppppuStack_6c = (undefined4 ****)0x80004005;
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00();
  }
  ppppuStack_6c = (undefined4 ****)0x42f522;
  iVar7 = (**(code **)(*piVar6 + 0xc))();
  local_18 = (undefined4 ***)(iVar7 + 0x10);
  ppppuStack_6c = (undefined4 ****)0x0;
  local_8._0_1_ = 2;
  local_1c = FUN_00441850(local_14,0x100002);
  if (local_1c != 0) {
    ppppuStack_6c = (undefined4 ****)&DAT_006253a0;
    local_1c = 0;
    FUN_0043e990();
    ppppuStack_6c = &local_18;
    local_8 = (undefined **)CONCAT31(local_8._1_3_,3);
    iVar7 = FUN_00441920();
    if (iVar7 == 0) {
LAB_0042f730:
      pppuVar13 = local_18;
    }
    else {
      ppppuStack_6c = (undefined4 ****)0x6247e0;
      cVar5 = FUN_0043d2e0(&local_18);
      if (cVar5 != '\0') goto LAB_0042f730;
      ppppuStack_6c = &local_18;
      iVar7 = FUN_00441920();
      if (iVar7 != 0) {
        uVar12 = 0;
        local_24 = &DAT_009c17f4;
        local_2c = 0;
        do {
          pppuVar13 = local_18;
          if (0x87 < uVar12) goto LAB_0042f730;
          if ((int)local_18[-3] < 0) {
            ppppuVar10 = (undefined4 ****)0xffffffff;
          }
          else {
            ppppuStack_6c = (undefined4 ****)&DAT_00625264;
            iVar7 = FUN_005b8325(local_18);
            if (iVar7 == 0) {
              ppppuVar10 = (undefined4 ****)0xffffffff;
            }
            else {
              ppppuVar10 = (undefined4 ****)(iVar7 - (int)pppuVar13 >> 1);
            }
          }
          local_34 = pppuVar13[-3];
          if (((int)ppppuVar10 < 1) || ((int)local_34 + -1 <= (int)ppppuVar10)) goto LAB_0042f73b;
          ppppuStack_6c = ppppuVar10;
          ppppuStack_6c = (undefined4 ****)FUN_0043d400(&local_30);
          local_8._0_1_ = 4;
          FUN_0043ed70();
          local_8._0_1_ = 3;
          ppppuStack_6c = (undefined4 ****)(local_30 + -0x10);
          LOCK();
          piVar6 = (int *)(local_30 + -4);
          iVar7 = *piVar6;
          *piVar6 = *piVar6 + -1;
          UNLOCK();
          if (iVar7 + -1 < 1) {
            (*(code *)(**ppppuStack_6c)[1])();
          }
          ppppuStack_6c = (undefined4 ****)(local_20 + -0x10);
          ppppuVar8 = (undefined4 ****)FUN_0043ee30();
          local_28 = ppppuVar8 + 4;
          ppppuStack_6c = &local_28;
          local_8._0_1_ = 5;
          FUN_0043ed70();
          local_8._0_1_ = 3;
          LOCK();
          ppppuVar9 = ppppuVar8 + 3;
          pppuVar13 = *ppppuVar9;
          *ppppuVar9 = (undefined4 ***)((int)*ppppuVar9 + -1);
          UNLOCK();
          if ((int)pppuVar13 + -1 < 1) {
            ppppuStack_6c = ppppuVar8;
            (*(code *)(**ppppuVar8)[1])();
          }
          ppppuStack_6c = (undefined4 ****)((int)local_34 + (-1 - (int)ppppuVar10));
          ppppuStack_6c = (undefined4 ****)FUN_0043d470(&local_38);
          local_8._0_1_ = 6;
          FUN_0043ed70();
          local_8._0_1_ = 3;
          ppppuStack_6c = (undefined4 ****)(local_38 + -0x10);
          LOCK();
          piVar6 = (int *)(local_38 + -4);
          iVar7 = *piVar6;
          *piVar6 = *piVar6 + -1;
          UNLOCK();
          if (iVar7 + -1 < 1) {
            (*(code *)(**ppppuStack_6c)[1])();
          }
          ppppuStack_6c = (undefined4 ****)(local_20 + -0x10);
          ppppuVar9 = (undefined4 ****)FUN_0043ee30();
          puVar3 = local_24;
          local_28 = ppppuVar9 + 4;
          ppppuStack_6c = &local_28;
          local_8._0_1_ = 7;
          FUN_0043ed70();
          local_8 = (undefined **)CONCAT31(local_8._1_3_,3);
          LOCK();
          ppppuVar10 = ppppuVar9 + 3;
          pppuVar13 = *ppppuVar10;
          *ppppuVar10 = (undefined4 ***)((int)*ppppuVar10 + -1);
          UNLOCK();
          if ((int)pppuVar13 + -1 < 1) {
            ppppuStack_6c = ppppuVar9;
            (*(code *)(**ppppuVar9)[1])();
          }
          ppppuStack_6c = &local_18;
          uVar12 = local_2c + 8;
          local_24 = puVar3 + 2;
          local_2c = uVar12;
          iVar7 = FUN_00441920();
        } while (iVar7 != 0);
      }
      local_1c = 1;
      pppuVar13 = local_18;
    }
LAB_0042f73b:
    iVar4 = local_1c;
    ppppuStack_6c = (undefined4 ****)0x42f743;
    FUN_0049acc0();
    local_8._0_1_ = 2;
    ppppuStack_6c = (undefined4 ****)(local_20 + -0x10);
    LOCK();
    piVar6 = (int *)(local_20 + -4);
    iVar7 = *piVar6;
    *piVar6 = *piVar6 + -1;
    UNLOCK();
    if (iVar7 + -1 < 1) {
      (*(code *)(**ppppuStack_6c)[1])();
    }
    if (iVar4 != 0) goto LAB_0042f84f;
  }
  local_38 = (undefined1 *)&ppppuStack_6c;
  iVar7 = FUN_0043ee30(DAT_009c17ec + -0x10);
  ppppuStack_6c = (undefined4 ****)(iVar7 + 0x10);
  FUN_00446640();
  ppppuStack_6c = (undefined4 ****)0x42f78f;
  FUN_0042fb40();
  ppppuStack_6c = (undefined4 ****)(DAT_009c17fc + -0x10);
  ppppuVar9 = (undefined4 ****)FUN_0043ee30();
  uVar12 = _wcstol((wchar_t *)(ppppuVar9 + 4),(wchar_t **)0x0,0x10);
  local_38 = (undefined1 *)(uVar12 & 0xffff);
  LOCK();
  ppppuVar10 = ppppuVar9 + 3;
  pppuVar13 = *ppppuVar10;
  *ppppuVar10 = (undefined4 ***)((int)*ppppuVar10 + -1);
  UNLOCK();
  if ((int)pppuVar13 + -1 < 1) {
    ppppuStack_6c = ppppuVar9;
    (*(code *)(**ppppuVar9)[1])();
  }
  ppppuVar10 = (undefined4 ****)0x0;
  _DAT_006659d8 = CONCAT22(DAT_006659d8_2,(short)local_38);
  puVar11 = &DAT_009c1878;
  do {
    ppppuStack_6c = ppppuVar10;
    FUN_004474a0();
    ppppuStack_6c = (undefined4 ****)0x1;
    FUN_00447290(&local_2c,ppppuVar10 + 3);
    local_38 = (undefined1 *)&ppppuStack_6c;
    local_8._0_1_ = 8;
    iVar7 = FUN_0043ee30(local_2c - 0x10);
    ppppuStack_6c = (undefined4 ****)(iVar7 + 0x10);
    FUN_00432860(ppppuVar10);
    local_8._0_1_ = 2;
    ppppuStack_6c = (undefined4 ****)(local_2c - 0x10);
    LOCK();
    piVar6 = (int *)(local_2c - 4);
    iVar7 = *piVar6;
    *piVar6 = *piVar6 + -1;
    UNLOCK();
    if (iVar7 + -1 < 1) {
      (*(code *)(**ppppuStack_6c)[1])();
    }
    puVar11 = puVar11 + 0x3ec;
    ppppuVar10 = (undefined4 ****)((int)ppppuVar10 + 1);
  } while ((int)puVar11 < 0x9c2c14);
  pppuVar13 = local_18;
LAB_0042f84f:
  ppppuStack_6c = (undefined4 ****)0x1;
  ppppuStack_6c = (undefined4 ****)FUN_00447290(&local_38,0xc);
  local_8._0_1_ = 9;
  FUN_0043ed70();
  local_8 = (undefined **)CONCAT31(local_8._1_3_,2);
  ppppuVar10 = (undefined4 ****)(local_38 + -0x10);
  LOCK();
  piVar6 = (int *)(local_38 + -4);
  iVar7 = *piVar6;
  *piVar6 = *piVar6 + -1;
  UNLOCK();
  if (iVar7 + -1 < 1) {
    ppppuStack_6c = ppppuVar10;
    (*(code *)(**ppppuVar10)[1])();
  }
  local_38 = (undefined1 *)&ppppuStack_6c;
  iVar7 = FUN_0043ee30(local_14 + -0x10);
  ppppuStack_6c = (undefined4 ****)(iVar7 + 0x10);
  FUN_00431010(0);
  ppppuStack_6c = (undefined4 ****)0x1;
  ppppuStack_6c = (undefined4 ****)FUN_00447290(&local_38,0xd);
  local_8._0_1_ = 10;
  FUN_0043ed70();
  local_8 = (undefined **)CONCAT31(local_8._1_3_,2);
  ppppuStack_6c = (undefined4 ****)(local_38 + -0x10);
  LOCK();
  piVar6 = (int *)(local_38 + -4);
  iVar7 = *piVar6;
  *piVar6 = *piVar6 + -1;
  UNLOCK();
  if (iVar7 + -1 < 1) {
    (*(code *)(**ppppuStack_6c)[1])();
  }
  local_38 = (undefined1 *)&ppppuStack_6c;
  iVar7 = FUN_0043ee30(local_14 + -0x10);
  ppppuStack_6c = (undefined4 ****)(iVar7 + 0x10);
  FUN_00431010(1);
  ppppuStack_6c = (undefined4 ****)0x1;
  ppppuStack_6c = (undefined4 ****)FUN_00447290(&local_38,0xe);
  local_8._0_1_ = 0xb;
  FUN_0043ed70();
  local_8 = (undefined **)CONCAT31(local_8._1_3_,2);
  ppppuStack_6c = (undefined4 ****)(local_38 + -0x10);
  LOCK();
  piVar6 = (int *)(local_38 + -4);
  iVar7 = *piVar6;
  *piVar6 = *piVar6 + -1;
  UNLOCK();
  if (iVar7 + -1 < 1) {
    (*(code *)(**ppppuStack_6c)[1])();
  }
  local_38 = (undefined1 *)&ppppuStack_6c;
  iVar7 = FUN_0043ee30(local_14 + -0x10);
  ppppuStack_6c = (undefined4 ****)(iVar7 + 0x10);
  FUN_00431010(2);
  ppppuStack_6c = (undefined4 ****)0x1;
  ppppuStack_6c = (undefined4 ****)FUN_00447290(&local_38,0xf);
  local_8._0_1_ = 0xc;
  FUN_0043ed70();
  local_8 = (undefined **)CONCAT31(local_8._1_3_,2);
  ppppuStack_6c = (undefined4 ****)(local_38 + -0x10);
  LOCK();
  piVar6 = (int *)(local_38 + -4);
  iVar7 = *piVar6;
  *piVar6 = *piVar6 + -1;
  UNLOCK();
  if (iVar7 + -1 < 1) {
    (*(code *)(**ppppuStack_6c)[1])();
  }
  local_38 = (undefined1 *)&ppppuStack_6c;
  iVar7 = FUN_0043ee30(local_14 + -0x10);
  ppppuStack_6c = (undefined4 ****)(iVar7 + 0x10);
  FUN_00431010(3);
  ppppuStack_6c = (undefined4 ****)0x1;
  ppppuStack_6c = (undefined4 ****)FUN_00447290(&local_38,0x10);
  local_8._0_1_ = 0xd;
  FUN_0043ed70();
  local_8 = (undefined **)CONCAT31(local_8._1_3_,2);
  ppppuStack_6c = (undefined4 ****)(local_38 + -0x10);
  LOCK();
  piVar6 = (int *)(local_38 + -4);
  iVar7 = *piVar6;
  *piVar6 = *piVar6 + -1;
  UNLOCK();
  if (iVar7 + -1 < 1) {
    (*(code *)(**ppppuStack_6c)[1])();
  }
  local_34 = &ppppuStack_6c;
  iVar7 = FUN_0043ee30(local_14 + -0x10);
  ppppuStack_6c = (undefined4 ****)(iVar7 + 0x10);
  FUN_00431010(4);
  ppppuStack_6c = (undefined4 ****)(DAT_009c17fc + -0x10);
  ppppuVar9 = (undefined4 ****)FUN_0043ee30();
  uVar12 = _wcstol((wchar_t *)(ppppuVar9 + 4),(wchar_t **)0x0,0x10);
  local_34 = (undefined4 *)(uVar12 & 0xffff);
  LOCK();
  ppppuVar10 = ppppuVar9 + 3;
  pppuVar2 = *ppppuVar10;
  *ppppuVar10 = (undefined4 ***)((int)*ppppuVar10 + -1);
  UNLOCK();
  if ((int)pppuVar2 + -1 < 1) {
    ppppuStack_6c = ppppuVar9;
    (*(code *)(**ppppuVar9)[1])();
  }
  _DAT_006659d8 = CONCAT22(DAT_006659d8_2,(short)local_34);
  ppppuStack_6c = (undefined4 ****)(DAT_009c1804 + -0x10);
  ppppuVar9 = (undefined4 ****)FUN_0043ee30();
  uVar12 = _wcstol((wchar_t *)(ppppuVar9 + 4),(wchar_t **)0x0,0x10);
  local_34 = (undefined4 *)(uVar12 & 0xffff);
  LOCK();
  ppppuVar10 = ppppuVar9 + 3;
  pppuVar2 = *ppppuVar10;
  *ppppuVar10 = (undefined4 ***)((int)*ppppuVar10 + -1);
  UNLOCK();
  if ((int)pppuVar2 + -1 < 1) {
    ppppuStack_6c = ppppuVar9;
    (*(code *)(**ppppuVar9)[1])();
  }
  *(ushort *)(local_3c + 0xe177c) = ~(ushort)local_34;
  if ((ushort)~(ushort)local_34 != DAT_006659d8) {
    ppppuStack_6c = (undefined4 ****)(~_DAT_006659d8 & 0xffff);
    *(short *)(local_3c + 0xe177c) = (short)~_DAT_006659d8;
    FUN_00446aa0();
    ppppuStack_6c = (undefined4 ****)0x42fac2;
    FUN_0042fd20();
    do {
      ppppuStack_6c = (undefined4 ****)0x42facc;
      FUN_004486c0();
    } while (extraout_ECX + 0x3ec < 0x9c2c14);
    ppppuStack_6c = (undefined4 ****)0x42fadf;
    FUN_00433340();
  }
  local_8 = (undefined **)CONCAT31(local_8._1_3_,1);
  ppppuStack_6c = (undefined4 ****)(pppuVar13 + -4);
  LOCK();
  ppuVar1 = pppuVar13 + -1;
  puVar3 = *ppuVar1;
  *ppuVar1 = (undefined4 *)((int)*ppuVar1 + -1);
  UNLOCK();
  if ((int)puVar3 + -1 < 1) {
    (*(code *)(**ppppuStack_6c)[1])();
  }
  ppppuStack_6c = (undefined4 ****)0x42fb02;
  CStdioFile::~CStdioFile((CStdioFile *)local_58);
  local_8 = (undefined **)0xffffffff;
  ppppuStack_6c = (undefined4 ****)(local_14 + -0x10);
  LOCK();
  piVar6 = (int *)(local_14 + -4);
  iVar7 = *piVar6;
  *piVar6 = *piVar6 + -1;
  UNLOCK();
  if (iVar7 + -1 < 1) {
    (*(code *)(**ppppuStack_6c)[1])();
  }
  ExceptionList = local_10;
  return local_1c;
}


// ===== D3 FUN_00433340 @ 00433340

void FUN_00433340(void)

{
  int *piVar1;
  int iVar2;
  undefined4 *local_30;
  uint uStack_2c;
  undefined1 *local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d9b38;
  local_10 = ExceptionList;
  uStack_2c = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  local_30 = (undefined4 *)0x1;
  FUN_00447290(&local_14,0xc);
  local_18 = (undefined1 *)&local_30;
  local_8 = 0;
  iVar2 = FUN_0043ee30(local_14 + -0x10);
  local_30 = (undefined4 *)(iVar2 + 0x10);
  FUN_00432860(0);
  local_30 = (undefined4 *)0x1;
  local_30 = (undefined4 *)FUN_00447290(&local_18,0xd);
  local_8._0_1_ = 1;
  FUN_0043ed70();
  local_8 = (uint)local_8._1_3_ << 8;
  local_30 = (undefined4 *)(local_18 + -0x10);
  LOCK();
  piVar1 = (int *)(local_18 + -4);
  iVar2 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar2 + -1 < 1) {
    (**(code **)(*(int *)*local_30 + 4))();
  }
  local_18 = (undefined1 *)&local_30;
  iVar2 = FUN_0043ee30(local_14 + -0x10);
  local_30 = (undefined4 *)(iVar2 + 0x10);
  FUN_00432860(1);
  local_30 = (undefined4 *)0x1;
  local_30 = (undefined4 *)FUN_00447290(&local_18,0xe);
  local_8._0_1_ = 2;
  FUN_0043ed70();
  local_8 = (uint)local_8._1_3_ << 8;
  local_30 = (undefined4 *)(local_18 + -0x10);
  LOCK();
  piVar1 = (int *)(local_18 + -4);
  iVar2 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar2 + -1 < 1) {
    (**(code **)(*(int *)*local_30 + 4))();
  }
  local_18 = (undefined1 *)&local_30;
  iVar2 = FUN_0043ee30(local_14 + -0x10);
  local_30 = (undefined4 *)(iVar2 + 0x10);
  FUN_00432860(2);
  local_30 = (undefined4 *)0x1;
  local_30 = (undefined4 *)FUN_00447290(&local_18,0xf);
  local_8._0_1_ = 3;
  FUN_0043ed70();
  local_8 = (uint)local_8._1_3_ << 8;
  local_30 = (undefined4 *)(local_18 + -0x10);
  LOCK();
  piVar1 = (int *)(local_18 + -4);
  iVar2 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar2 + -1 < 1) {
    (**(code **)(*(int *)*local_30 + 4))();
  }
  local_18 = (undefined1 *)&local_30;
  iVar2 = FUN_0043ee30(local_14 + -0x10);
  local_30 = (undefined4 *)(iVar2 + 0x10);
  FUN_00432860(3);
  local_30 = (undefined4 *)0x1;
  local_30 = (undefined4 *)FUN_00447290(&local_18,0x10);
  local_8._0_1_ = 4;
  FUN_0043ed70();
  local_8 = (uint)local_8._1_3_ << 8;
  local_30 = (undefined4 *)(local_18 + -0x10);
  LOCK();
  piVar1 = (int *)(local_18 + -4);
  iVar2 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar2 + -1 < 1) {
    (**(code **)(*(int *)*local_30 + 4))();
  }
  iVar2 = FUN_0043ee30(local_14 + -0x10);
  local_30 = (undefined4 *)(iVar2 + 0x10);
  FUN_00432860(4);
  local_8 = 0xffffffff;
  local_30 = (undefined4 *)(local_14 + -0x10);
  LOCK();
  piVar1 = (int *)(local_14 + -4);
  iVar2 = *piVar1;
  *piVar1 = *piVar1 + -1;
  UNLOCK();
  if (iVar2 + -1 < 1) {
    (**(code **)(*(int *)*local_30 + 4))();
  }
  ExceptionList = local_10;
  return;
}


// ===== D3 FUN_004229f0 @ 004229f0

void __thiscall FUN_004229f0(int param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  long lVar7;
  int local_504;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = -1;
  puStack_c = &LAB_005d8d71;
  local_10 = ExceptionList;
  uVar2 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  if (param_3 == 2) {
    FUN_0049b1fd(0,&DAT_00624570,L".psf",0x1801,L"psf file(*.psf)|*.psf||",0,0);
    local_8 = 0;
    piVar3 = (int *)FUN_004965dc();
    if (piVar3 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00();
    }
    puVar4 = (undefined4 *)(**(code **)(*piVar3 + 0xc))();
    local_8._0_1_ = 1;
    if ((int)(puVar4[2] - 0x104 | 1 - puVar4[3]) < 0) {
      FUN_0043eb70();
    }
    GetCurrentDirectoryW(0x104,(LPWSTR)(puVar4 + 4));
    iVar5 = FUN_0049be64();
    *(undefined4 **)(iVar5 + 0x2c) = puVar4 + 4;
    iVar5 = FUN_0049be64();
    *(undefined4 *)(iVar5 + 0x18) = 1;
    iVar5 = FUN_0049be64();
    *(undefined4 *)(iVar5 + 4) = *(undefined4 *)(param_1 + 0x20);
    puVar6 = (undefined4 *)FUN_0049be64();
    *puVar6 = 0x58;
    uVar1 = DAT_009c2e54;
    iVar5 = FUN_0049be64();
    *(undefined4 *)(iVar5 + 0x30) = uVar1;
    iVar5 = FUN_0049be64();
    *(undefined4 *)(iVar5 + 0x20) = 0x104;
    iVar5 = FUN_0049bbc2();
    if (iVar5 == 1) {
      puVar6 = (undefined4 *)FUN_0043ee30();
      lVar7 = _wcstol((wchar_t *)(puVar6 + 4),(wchar_t **)0x0,10);
      LOCK();
      piVar3 = puVar6 + 3;
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 + -1 < 1) {
        (**(code **)(*(int *)*puVar6 + 4))();
      }
      FUN_0049be6b();
      local_8._0_1_ = 2;
      FUN_0043ee30(local_504 + -0x10);
      FUN_00432860(lVar7);
      local_8._0_1_ = 1;
      LOCK();
      piVar3 = (int *)(local_504 + -4);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 + -1 < 1) {
        (**(code **)(**(int **)(local_504 + -0x10) + 4))();
      }
    }
    local_8 = (uint)local_8._1_3_ << 8;
    LOCK();
    piVar3 = puVar4 + 3;
    iVar5 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))();
    }
    FUN_0049b4c9();
  }
  ExceptionList = local_10;
  __security_check_cookie(uVar2 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D3 FUN_0042fd20 @ 0042fd20

void FUN_0042fd20(void)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined4 *puVar4;
  CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_> *this;
  undefined4 *puVar5;
  undefined4 *local_18;
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d97b0;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  piVar3 = (int *)FUN_004965dc(DAT_00659ffc ^ (int)register0x00000010 - 4U);
  if (piVar3 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00(0x80004005);
  }
  local_14 = (**(code **)(*piVar3 + 0xc))();
  local_14 = local_14 + 0x10;
  local_8 = 0;
  ATL::CStringT<char,StrTraitMFC<char,ATL::ChTraitsCRT<char>_>_>::Format
            (this,(char *)&local_14,&DAT_00625390,DAT_006675a8);
  iVar2 = local_14;
  puVar5 = (undefined4 *)(local_14 + -0x10);
  puVar4 = (undefined4 *)FUN_0043ee30(puVar5);
  local_18 = puVar4 + 4;
  local_8._0_1_ = 1;
  FUN_0043ed70(&local_18);
  local_8 = (uint)local_8._1_3_ << 8;
  LOCK();
  piVar3 = puVar4 + 3;
  iVar1 = *piVar3;
  *piVar3 = *piVar3 + -1;
  UNLOCK();
  if (iVar1 + -1 < 1) {
    (**(code **)(*(int *)*puVar4 + 4))(puVar4);
  }
  FUN_0042fb40();
  local_8 = 0xffffffff;
  LOCK();
  piVar3 = (int *)(iVar2 + -4);
  iVar1 = *piVar3;
  *piVar3 = *piVar3 + -1;
  UNLOCK();
  if (iVar1 + -1 < 1) {
    (**(code **)(*(int *)*puVar5 + 4))(puVar5);
  }
  ExceptionList = local_10;
  return;
}


// ===== D3 FUN_0042e5f0 @ 0042e5f0

void FUN_0042e5f0(void)

{
  wchar_t *pwVar1;
  uint uVar2;
  char cVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  long lVar7;
  long lVar8;
  int iVar9;
  long lVar10;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 *puVar15;
  undefined1 local_98 [4];
  undefined1 local_94 [4];
  undefined1 local_90 [4];
  undefined1 local_8c [4];
  undefined1 local_88 [4];
  undefined1 local_84 [4];
  undefined1 local_80 [4];
  undefined1 local_7c [4];
  undefined1 local_78 [4];
  undefined1 local_74 [4];
  undefined1 local_70 [4];
  undefined1 local_6c [4];
  undefined **local_68 [6];
  undefined1 local_50;
  undefined1 local_4c [4];
  int local_48;
  undefined4 local_44;
  int local_40;
  int local_3c;
  undefined1 local_35;
  uint local_34;
  wchar_t *local_30;
  undefined4 local_2c;
  int local_28;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d95d4;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_4c + 0x48);
  ExceptionList = &local_10;
  FUN_0043e310(&local_48,&DAT_009c17ec,L"config\\MacroLibraryFile.mlf",local_14);
  local_8 = 0;
  CStdioFile::CStdioFile((CStdioFile *)local_68);
  local_68[0] = CStdioFileEx::vftable;
  local_50 = 0;
  local_8._0_1_ = 1;
  piVar4 = (int *)FUN_004965dc();
  if (piVar4 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00(0x80004005);
  }
  local_28 = (**(code **)(*piVar4 + 0xc))();
  local_28 = local_28 + 0x10;
  local_8._0_1_ = 2;
  iVar5 = FUN_00441850(local_48,0x100002,0);
  if (iVar5 != 0) {
    FUN_004442b0();
    local_2c = 0;
    FUN_0043e990(&DAT_006253a0);
    local_8._0_1_ = 3;
    FUN_0043e990(&DAT_006253a0);
    local_8._0_1_ = 4;
    FUN_0043e990(&DAT_006253a0);
    local_8._0_1_ = 5;
    iVar5 = FUN_00441920(&local_28);
    if ((iVar5 != 0) && (cVar3 = FUN_0043d2e0(&local_28,L"[MacroLibrary]"), cVar3 == '\0')) {
      FUN_00441920(&local_28);
      iVar5 = FUN_0043d520(&DAT_00625264,0);
      if ((-1 < iVar5) && (iVar5 < *(int *)(local_28 + -0xc) + -1)) {
        uVar6 = FUN_0043d470(&local_34,(*(int *)(local_28 + -0xc) - iVar5) + -1);
        local_8._0_1_ = 6;
        FUN_0043ed70(uVar6);
        local_8._0_1_ = 5;
        FUN_00408780();
        DAT_009c17e8 = __wtol(local_30);
        FUN_00441920(&local_28);
        puVar15 = &local_24;
        uVar6 = extraout_ECX;
        FUN_0043eea0(&local_28);
        iVar5 = FUN_0042e310(uVar6,puVar15);
        if (iVar5 == 0) {
          iVar5 = FUN_00441920(&local_28);
          while (iVar5 != 0) {
            iVar5 = FUN_0043d520(&DAT_00625264,0);
            if ((iVar5 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar5)) break;
            uVar6 = FUN_0043d470(local_6c,(*(int *)(local_28 + -0xc) - iVar5) + -1);
            local_8._0_1_ = 7;
            FUN_0043ed70(uVar6);
            local_8._0_1_ = 5;
            FUN_00408780();
            FUN_00441920(&local_28);
            puVar15 = &local_24;
            uVar6 = extraout_ECX_00;
            FUN_0043eea0(&local_28);
            iVar5 = FUN_0042e310(uVar6,puVar15);
            if (iVar5 != 0) break;
            FUN_00441920(&local_28);
            iVar5 = FUN_0043d520(&DAT_00625264,0);
            if ((iVar5 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar5)) break;
            uVar6 = FUN_0043d470(local_70,(*(int *)(local_28 + -0xc) - iVar5) + -1);
            local_8._0_1_ = 8;
            FUN_0043ed70(uVar6);
            local_8._0_1_ = 5;
            FUN_00408780();
            lVar7 = __wtol(local_30);
            FUN_00441920(&local_28);
            iVar5 = FUN_0043d520(&DAT_00625264,0);
            if ((iVar5 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar5)) break;
            uVar6 = FUN_0043d470(local_74,(*(int *)(local_28 + -0xc) - iVar5) + -1);
            local_8._0_1_ = 9;
            FUN_0043ed70(uVar6);
            local_8._0_1_ = 5;
            FUN_00408780();
            lVar8 = __wtol(local_30);
            if (lVar7 == 0) {
              iVar5 = FUN_00489915(0x3fc);
              local_8._0_1_ = 10;
              if (iVar5 == 0) {
                iVar5 = 0;
              }
              else {
                uVar6 = extraout_ECX_02;
                FUN_0043eea0(&local_40);
                iVar5 = FUN_00443560(uVar6);
              }
              local_8._0_1_ = 5;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_78,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xb;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(long *)(iVar5 + 4) = lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_7c,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xc;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(char *)(iVar5 + 0x3f8) = (char)lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_80,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xd;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(char *)(iVar5 + 0x3f9) = (char)lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_84,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xe;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(long *)(iVar5 + 8) = lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_88,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xf;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(char *)(iVar5 + 0x3fa) = (char)lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if (((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) ||
                 (*(int *)(local_28 + -0xc) - iVar9 != 0x7d1)) break;
              uVar6 = FUN_0043d470(local_8c,2000);
              local_8._0_1_ = 0x10;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              local_34 = 0;
              do {
                uVar2 = local_34;
                uVar6 = FUN_0043ded0(local_90,local_34,2);
                local_8._0_1_ = 0x11;
                FUN_0043ed70(uVar6);
                local_8._0_1_ = 5;
                FUN_00408780();
                lVar7 = _wcstol(local_30,(wchar_t **)0x0,0x10);
                local_35 = (undefined1)lVar7;
                uVar6 = FUN_0043ded0(local_94,uVar2 + 2,2);
                local_8._0_1_ = 0x12;
                FUN_0043ed70(uVar6);
                local_8._0_1_ = 5;
                FUN_00408780();
                lVar7 = _wcstol(local_30,(wchar_t **)0x0,0x10);
                uVar6 = FUN_0043ded0(local_98,uVar2 + 4,2);
                local_8._0_1_ = 0x13;
                FUN_0043ed70(uVar6);
                local_8._0_1_ = 5;
                FUN_00408780();
                lVar8 = _wcstol(local_30,(wchar_t **)0x0,0x10);
                uVar6 = FUN_0043ded0(local_4c,uVar2 + 6,2);
                local_8._0_1_ = 0x14;
                FUN_0043ed70(uVar6);
                local_8._0_1_ = 5;
                FUN_00408780();
                lVar10 = _wcstol(local_30,(wchar_t **)0x0,0x10);
                uVar2 = local_34;
                local_44._3_1_ = (undefined1)lVar10;
                local_44 = CONCAT31(CONCAT12(local_44._3_1_,CONCAT11((char)lVar8,(char)lVar7)),
                                    local_35);
                FUN_004436d0(local_34 >> 3,local_44);
                local_34 = uVar2 + 8;
              } while ((int)local_34 < 2000);
              uVar6 = extraout_ECX_03;
              uVar11 = local_24;
              uVar12 = uStack_20;
              uVar13 = uStack_1c;
              uVar14 = uStack_18;
              FUN_0043eea0(&local_40);
              FUN_00445ed0(uVar6,uVar11,uVar12,uVar13,uVar14,iVar5);
            }
            else {
              uVar6 = extraout_ECX_01;
              uVar11 = local_24;
              uVar12 = uStack_20;
              uVar13 = uStack_1c;
              uVar14 = uStack_18;
              FUN_0043eea0(&local_40);
              FUN_00446130(uVar6,uVar11,uVar12,uVar13,uVar14,lVar8);
            }
            iVar5 = FUN_00441920(&local_28);
          }
        }
      }
    }
    FUN_0049acc0();
    local_8._0_1_ = 4;
    LOCK();
    piVar4 = (int *)(local_3c + -4);
    iVar5 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(**(int **)(local_3c + -0x10) + 4))((undefined4 *)(local_3c + -0x10));
    }
    local_8._0_1_ = 3;
    LOCK();
    piVar4 = (int *)(local_40 + -4);
    iVar5 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(**(int **)(local_40 + -0x10) + 4))((undefined4 *)(local_40 + -0x10));
    }
    local_8._0_1_ = 2;
    LOCK();
    pwVar1 = local_30 + -2;
    iVar5 = *(int *)pwVar1;
    *(int *)pwVar1 = *(int *)pwVar1 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(**(int **)(local_30 + -8) + 4))(local_30 + -8);
    }
  }
  local_8 = CONCAT31(local_8._1_3_,1);
  LOCK();
  piVar4 = (int *)(local_28 + -4);
  iVar5 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar5 + -1 < 1) {
    (**(code **)(**(int **)(local_28 + -0x10) + 4))((undefined4 *)(local_28 + -0x10));
  }
  CStdioFile::~CStdioFile((CStdioFile *)local_68);
  local_8 = 0xffffffff;
  LOCK();
  piVar4 = (int *)(local_48 + -4);
  iVar5 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar5 + -1 < 1) {
    (**(code **)(**(int **)(local_48 + -0x10) + 4))((undefined4 *)(local_48 + -0x10));
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_4c + 0x48));
  return;
}


// ===== D3 FUN_0046c810 @ 0046c810

void FUN_0046c810(int param_1,int param_2)

{
  wchar_t *pwVar1;
  char cVar2;
  uint uVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  long lVar7;
  long lVar8;
  int iVar9;
  long lVar10;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 *puVar15;
  undefined1 local_94 [4];
  undefined1 local_90 [4];
  undefined1 local_8c [4];
  undefined1 local_88 [4];
  undefined1 local_84 [4];
  undefined1 local_80 [4];
  undefined1 local_7c [4];
  undefined1 local_78 [4];
  undefined1 local_74 [4];
  undefined1 local_70 [4];
  undefined1 local_6c [4];
  undefined1 local_68 [4];
  undefined **local_64 [6];
  undefined1 local_4c;
  undefined1 local_48 [4];
  undefined4 local_44;
  int local_40;
  int local_3c;
  undefined1 local_35;
  uint local_34;
  wchar_t *local_30;
  undefined4 local_2c;
  int local_28;
  undefined4 local_24;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_005df8c1;
  local_10 = ExceptionList;
  uVar3 = DAT_00659ffc ^ (uint)(local_48 + 0x44);
  ExceptionList = &local_10;
  local_8 = 0;
  local_14 = uVar3;
  CStdioFile::CStdioFile((CStdioFile *)local_64);
  local_64[0] = CStdioFileEx::vftable;
  local_4c = 0;
  local_8._0_1_ = 1;
  piVar4 = (int *)FUN_004965dc(uVar3);
  if (piVar4 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00(0x80004005);
  }
  local_28 = (**(code **)(*piVar4 + 0xc))();
  local_28 = local_28 + 0x10;
  local_8._0_1_ = 2;
  iVar5 = FUN_00441850(param_1,0x100002,0);
  if (iVar5 != 0) {
    FUN_004442b0();
    local_2c = 0;
    FUN_0043e990(&DAT_006253a0);
    local_8._0_1_ = 3;
    FUN_0043e990(&DAT_006253a0);
    local_8._0_1_ = 4;
    FUN_0043e990(&DAT_006253a0);
    local_8._0_1_ = 5;
    iVar5 = FUN_00441920(&local_28);
    if ((iVar5 != 0) && (cVar2 = FUN_0043d2e0(&local_28,L"[MacroLibrary]"), cVar2 == '\0')) {
      FUN_00441920(&local_28);
      iVar5 = FUN_0043d520(&DAT_00625264,0);
      if ((-1 < iVar5) && (iVar5 < *(int *)(local_28 + -0xc) + -1)) {
        uVar6 = FUN_0043d470(&local_34,(*(int *)(local_28 + -0xc) - iVar5) + -1);
        local_8._0_1_ = 6;
        FUN_0043ed70(uVar6);
        local_8._0_1_ = 5;
        FUN_00408780();
        lVar7 = __wtol(local_30);
        *(long *)(param_2 + 0x35a0c0) = lVar7;
        FUN_00441920(&local_28);
        puVar15 = &DAT_00667580;
        uVar6 = extraout_ECX;
        FUN_0043eea0(&local_28);
        iVar5 = FUN_0042e310(uVar6,puVar15);
        if (iVar5 == 0) {
          iVar5 = FUN_00441920(&local_28);
          while (iVar5 != 0) {
            iVar5 = FUN_0043d520(&DAT_00625264,0);
            if ((iVar5 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar5)) break;
            uVar6 = FUN_0043d470(local_68,(*(int *)(local_28 + -0xc) - iVar5) + -1);
            local_8._0_1_ = 7;
            FUN_0043ed70(uVar6);
            local_8._0_1_ = 5;
            FUN_00408780();
            FUN_00441920(&local_28);
            puVar15 = &local_24;
            uVar6 = extraout_ECX_00;
            FUN_0043eea0(&local_28);
            iVar5 = FUN_0042e310(uVar6,puVar15);
            if (iVar5 != 0) break;
            FUN_00441920(&local_28);
            iVar5 = FUN_0043d520(&DAT_00625264,0);
            if ((iVar5 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar5)) break;
            uVar6 = FUN_0043d470(local_6c,(*(int *)(local_28 + -0xc) - iVar5) + -1);
            local_8._0_1_ = 8;
            FUN_0043ed70(uVar6);
            local_8._0_1_ = 5;
            FUN_00408780();
            lVar7 = __wtol(local_30);
            FUN_00441920(&local_28);
            iVar5 = FUN_0043d520(&DAT_00625264,0);
            if ((iVar5 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar5)) break;
            uVar6 = FUN_0043d470(local_70,(*(int *)(local_28 + -0xc) - iVar5) + -1);
            local_8._0_1_ = 9;
            FUN_0043ed70(uVar6);
            local_8._0_1_ = 5;
            FUN_00408780();
            lVar8 = __wtol(local_30);
            if (lVar7 == 0) {
              iVar5 = FUN_00489915(0x3fc);
              local_8._0_1_ = 10;
              if (iVar5 == 0) {
                iVar5 = 0;
              }
              else {
                uVar6 = extraout_ECX_02;
                FUN_0043eea0(&local_40);
                iVar5 = FUN_00443560(uVar6);
              }
              local_8._0_1_ = 5;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_74,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xb;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(long *)(iVar5 + 4) = lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_78,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xc;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(char *)(iVar5 + 0x3f8) = (char)lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_7c,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xd;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(char *)(iVar5 + 0x3f9) = (char)lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_80,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xe;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(long *)(iVar5 + 8) = lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if ((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) break;
              uVar6 = FUN_0043d470(local_84,(*(int *)(local_28 + -0xc) - iVar9) + -1);
              local_8._0_1_ = 0xf;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              lVar7 = __wtol(local_30);
              *(char *)(iVar5 + 0x3fa) = (char)lVar7;
              iVar9 = FUN_00441920(&local_28);
              if (iVar9 == 0) break;
              iVar9 = FUN_0043d520(&DAT_00625264,0);
              if (((iVar9 < 0) || (*(int *)(local_28 + -0xc) + -1 <= iVar9)) ||
                 (*(int *)(local_28 + -0xc) - iVar9 != 0x7d1)) break;
              uVar6 = FUN_0043d470(local_88,2000);
              local_8._0_1_ = 0x10;
              FUN_0043ed70(uVar6);
              local_8._0_1_ = 5;
              FUN_00408780();
              local_34 = 0;
              do {
                uVar3 = local_34;
                uVar6 = FUN_0043ded0(local_8c,local_34,2);
                local_8._0_1_ = 0x11;
                FUN_0043ed70(uVar6);
                local_8._0_1_ = 5;
                FUN_00408780();
                lVar7 = _wcstol(local_30,(wchar_t **)0x0,0x10);
                local_35 = (undefined1)lVar7;
                uVar6 = FUN_0043ded0(local_90,uVar3 + 2,2);
                local_8._0_1_ = 0x12;
                FUN_0043ed70(uVar6);
                local_8._0_1_ = 5;
                FUN_00408780();
                lVar7 = _wcstol(local_30,(wchar_t **)0x0,0x10);
                uVar6 = FUN_0043ded0(local_94,uVar3 + 4,2);
                local_8._0_1_ = 0x13;
                FUN_0043ed70(uVar6);
                local_8._0_1_ = 5;
                FUN_00408780();
                lVar8 = _wcstol(local_30,(wchar_t **)0x0,0x10);
                uVar6 = FUN_0043ded0(local_48,uVar3 + 6,2);
                local_8._0_1_ = 0x14;
                FUN_0043ed70(uVar6);
                local_8._0_1_ = 5;
                FUN_00408780();
                lVar10 = _wcstol(local_30,(wchar_t **)0x0,0x10);
                uVar3 = local_34;
                local_44._3_1_ = (undefined1)lVar10;
                local_44 = CONCAT31(CONCAT12(local_44._3_1_,CONCAT11((char)lVar8,(char)lVar7)),
                                    local_35);
                FUN_004436d0(local_34 >> 3,local_44);
                local_34 = uVar3 + 8;
              } while ((int)local_34 < 2000);
              uVar6 = extraout_ECX_03;
              uVar11 = local_24;
              uVar12 = uStack_20;
              uVar13 = uStack_1c;
              uVar14 = uStack_18;
              FUN_0043eea0(&local_40);
              FUN_00445ed0(uVar6,uVar11,uVar12,uVar13,uVar14,iVar5);
            }
            else {
              uVar6 = extraout_ECX_01;
              uVar11 = local_24;
              uVar12 = uStack_20;
              uVar13 = uStack_1c;
              uVar14 = uStack_18;
              FUN_0043eea0(&local_40);
              FUN_00446130(uVar6,uVar11,uVar12,uVar13,uVar14,lVar8);
            }
            iVar5 = FUN_00441920(&local_28);
          }
        }
      }
    }
    FUN_0049acc0();
    local_8._0_1_ = 4;
    LOCK();
    piVar4 = (int *)(local_3c + -4);
    iVar5 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(**(int **)(local_3c + -0x10) + 4))((undefined4 *)(local_3c + -0x10));
    }
    local_8._0_1_ = 3;
    LOCK();
    piVar4 = (int *)(local_40 + -4);
    iVar5 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(**(int **)(local_40 + -0x10) + 4))((undefined4 *)(local_40 + -0x10));
    }
    local_8._0_1_ = 2;
    LOCK();
    pwVar1 = local_30 + -2;
    iVar5 = *(int *)pwVar1;
    *(int *)pwVar1 = *(int *)pwVar1 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(**(int **)(local_30 + -8) + 4))(local_30 + -8);
    }
  }
  local_8 = CONCAT31(local_8._1_3_,1);
  LOCK();
  piVar4 = (int *)(local_28 + -4);
  iVar5 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar5 + -1 < 1) {
    (**(code **)(**(int **)(local_28 + -0x10) + 4))((undefined4 *)(local_28 + -0x10));
  }
  CStdioFile::~CStdioFile((CStdioFile *)local_64);
  local_8 = 0xffffffff;
  LOCK();
  piVar4 = (int *)(param_1 + -4);
  iVar5 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar5 + -1 < 1) {
    (**(code **)(**(int **)(param_1 + -0x10) + 4))((undefined4 *)(param_1 + -0x10));
  }
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_48 + 0x44));
  return;
}


// ===== D3 FUN_0042ef90 @ 0042ef90

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_0042ef90(void)

{
  wchar_t *pwVar1;
  ushort uVar2;
  char cVar3;
  int *piVar4;
  int iVar5;
  undefined4 uVar6;
  ushort *puVar7;
  uint uVar8;
  int iVar9;
  ushort *puVar10;
  wchar_t *pwVar11;
  ushort *puVar12;
  bool bVar13;
  undefined **local_58 [6];
  undefined1 local_40;
  long local_3c;
  int local_38;
  int local_34;
  int local_30;
  wchar_t *local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  ushort *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined **local_8;
  
  local_8 = (undefined **)0xffffffff;
  puStack_c = &LAB_005d96a0;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0043e310(&local_1c,&DAT_009c17ec,L"config\\LanSetting.ini",
               DAT_00659ffc ^ (uint)(local_58 + 0x15));
  local_8 = (undefined **)0x0;
  CStdioFile::CStdioFile((CStdioFile *)local_58);
  local_58[0] = CStdioFileEx::vftable;
  local_40 = 0;
  local_8._0_1_ = 1;
  piVar4 = (int *)FUN_004965dc();
  if (piVar4 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00(0x80004005);
  }
  iVar5 = (**(code **)(*piVar4 + 0xc))();
  puVar12 = (ushort *)(iVar5 + 0x10);
  local_8._0_1_ = 2;
  local_14 = puVar12;
  iVar5 = FUN_00441850(local_1c,0x100002,0);
  if (iVar5 != 0) {
    FUN_0043e990(&DAT_006253a0);
    local_8._0_1_ = 3;
    iVar5 = FUN_00441920(&local_14);
    if (((iVar5 != 0) && (cVar3 = FUN_0043d2e0(&local_14,L"[ChangeLanguage]"), cVar3 == '\0')) &&
       (iVar5 = FUN_00441920(&local_14), iVar5 != 0)) {
      iVar5 = FUN_0043d520(&DAT_00625264,0);
      if ((0 < iVar5) && (iVar5 < *(int *)(local_14 + -6) + -1)) {
        uVar6 = FUN_0043d470(&local_2c,(*(int *)(local_14 + -6) - iVar5) + -1);
        local_8._0_1_ = 4;
        FUN_0043ed70(uVar6);
        local_8._0_1_ = 3;
        FUN_00408780();
      }
    }
    puVar12 = local_14;
    FUN_0049acc0();
    local_8._0_1_ = 2;
    LOCK();
    piVar4 = (int *)(local_28 + -4);
    iVar5 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(**(int **)(local_28 + -0x10) + 4))((undefined4 *)(local_28 + -0x10));
    }
  }
  puVar10 = &DAT_00624794;
  puVar7 = puVar12;
  do {
    uVar2 = *puVar7;
    bVar13 = uVar2 < *puVar10;
    if (uVar2 != *puVar10) {
LAB_0042f11c:
      uVar8 = -(uint)bVar13 | 1;
      goto LAB_0042f121;
    }
    if (uVar2 == 0) break;
    uVar2 = puVar7[1];
    bVar13 = uVar2 < puVar10[1];
    if (uVar2 != puVar10[1]) goto LAB_0042f11c;
    puVar7 = puVar7 + 2;
    puVar10 = puVar10 + 2;
  } while (uVar2 != 0);
  uVar8 = 0;
LAB_0042f121:
  if (uVar8 == 0) {
    uVar6 = FUN_0043e310(&local_2c,&DAT_009c17ec,L"config\\Lan_EN.txt");
    local_8._0_1_ = 5;
  }
  else {
    uVar6 = FUN_0043e310(&local_2c,&DAT_009c17ec,L"config\\Lan.txt");
    local_8._0_1_ = 6;
  }
  FUN_0043ed70(uVar6);
  local_8._0_1_ = 2;
  LOCK();
  pwVar11 = local_2c + -2;
  iVar5 = *(int *)pwVar11;
  *(int *)pwVar11 = *(int *)pwVar11 + -1;
  UNLOCK();
  if (iVar5 + -1 < 1) {
    (**(code **)(**(int **)(local_2c + -8) + 4))(local_2c + -8);
  }
  piVar4 = (int *)FUN_004965dc();
  if (piVar4 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0043ee00(0x80004005);
  }
  iVar5 = (**(code **)(*piVar4 + 0xc))();
  iVar5 = iVar5 + 0x10;
  local_8._0_1_ = 7;
  local_18 = iVar5;
  local_28 = FUN_00441850(local_1c,0x100002,0);
  if (local_28 != 0) {
    local_28 = 0;
    piVar4 = (int *)FUN_004965dc();
    if (piVar4 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00(0x80004005);
    }
    iVar5 = (**(code **)(*piVar4 + 0xc))();
    pwVar11 = (wchar_t *)(iVar5 + 0x10);
    local_8._0_1_ = 8;
    local_2c = pwVar11;
    piVar4 = (int *)FUN_004965dc();
    if (piVar4 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00(0x80004005);
    }
    local_24 = (**(code **)(*piVar4 + 0xc))();
    local_24 = local_24 + 0x10;
    local_8 = (undefined **)CONCAT31(local_8._1_3_,9);
    iVar5 = FUN_00441920(&local_18);
    if ((iVar5 != 0) && (cVar3 = FUN_0043d2e0(&local_18,L"[Setting]"), cVar3 == '\0')) {
      iVar9 = FUN_00441920(&local_18);
      iVar5 = local_18;
      while (local_18 = iVar5, iVar9 != 0) {
        if (*(int *)(iVar5 + -0xc) < 0) {
          local_20 = -1;
        }
        else {
          iVar9 = FUN_005b8325(iVar5,&DAT_00625264);
          if (iVar9 == 0) {
            local_20 = -1;
          }
          else {
            local_20 = iVar9 - iVar5 >> 1;
          }
        }
        local_34 = *(int *)(iVar5 + -0xc);
        if ((local_20 < 1) || (local_34 + -1 <= local_20)) goto LAB_0042f3e3;
        uVar6 = FUN_0043d400(&local_30,local_20);
        local_8._0_1_ = 10;
        FUN_0043ed70(uVar6);
        local_8._0_1_ = 9;
        LOCK();
        piVar4 = (int *)(local_30 + -4);
        iVar5 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        if (iVar5 + -1 < 1) {
          (**(code **)(**(int **)(local_30 + -0x10) + 4))((undefined4 *)(local_30 + -0x10));
        }
        pwVar11 = local_2c;
        local_3c = _wcstol(local_2c,(wchar_t **)0x0,10);
        uVar6 = FUN_0043d470(&local_38,(local_34 - local_20) + -1);
        local_8._0_1_ = 0xb;
        FUN_0043ed70(uVar6);
        local_8 = (undefined **)CONCAT31(local_8._1_3_,9);
        LOCK();
        piVar4 = (int *)(local_38 + -4);
        iVar5 = *piVar4;
        *piVar4 = *piVar4 + -1;
        UNLOCK();
        if (iVar5 + -1 < 1) {
          (**(code **)(**(int **)(local_38 + -0x10) + 4))((undefined4 *)(local_38 + -0x10));
        }
        FUN_0043ed70(&local_24);
        iVar9 = FUN_00441920(&local_18);
        iVar5 = local_18;
      }
      cVar3 = FUN_0043dbb0(&DAT_009c2c18,&DAT_006247f4);
      if (cVar3 == '\0') {
        DAT_0065a99c = (int)(DAT_0065a994 * _DAT_0062fea0);
        FUN_0043e940(L"Tahoma");
        _DAT_0065a998 = 1;
      }
      else {
        DAT_0065a99c = (int)(DAT_0065a994 * _DAT_0062fe90);
        FUN_0043e940(&DAT_006229f4);
        _DAT_0065a998 = 0x86;
      }
      local_28 = 1;
    }
    iVar5 = local_18;
LAB_0042f3e3:
    FUN_0049acc0();
    local_8._0_1_ = 8;
    LOCK();
    piVar4 = (int *)(local_24 + -4);
    iVar9 = *piVar4;
    *piVar4 = *piVar4 + -1;
    UNLOCK();
    if (iVar9 + -1 < 1) {
      (**(code **)(**(int **)(local_24 + -0x10) + 4))((undefined4 *)(local_24 + -0x10));
    }
    local_8._0_1_ = 7;
    LOCK();
    pwVar1 = pwVar11 + -2;
    iVar9 = *(int *)pwVar1;
    *(int *)pwVar1 = *(int *)pwVar1 + -1;
    UNLOCK();
    if (iVar9 + -1 < 1) {
      (**(code **)(**(int **)(pwVar11 + -8) + 4))(pwVar11 + -8);
    }
  }
  local_8._0_1_ = 2;
  LOCK();
  piVar4 = (int *)(iVar5 + -4);
  iVar9 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar9 + -1 < 1) {
    (**(code **)(**(int **)(iVar5 + -0x10) + 4))((undefined4 *)(iVar5 + -0x10));
  }
  local_8 = (undefined **)CONCAT31(local_8._1_3_,1);
  LOCK();
  puVar7 = puVar12 + -2;
  iVar5 = *(int *)puVar7;
  *(int *)puVar7 = *(int *)puVar7 + -1;
  UNLOCK();
  if (iVar5 + -1 < 1) {
    (**(code **)(**(int **)(puVar12 + -8) + 4))(puVar12 + -8);
  }
  CStdioFile::~CStdioFile((CStdioFile *)local_58);
  local_8 = (undefined **)0xffffffff;
  LOCK();
  piVar4 = (int *)(local_1c + -4);
  iVar5 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar5 + -1 < 1) {
    (**(code **)(**(int **)(local_1c + -0x10) + 4))((undefined4 *)(local_1c + -0x10));
  }
  ExceptionList = local_10;
  return local_28;
}


// ===== D3 FUN_005ce8ab @ 005ce8ab

void FUN_005ce8ab(void)

{
  common_refill_and_read_nolock<char>();
  return;
}


// ===== D3 FUN_005ce8b6 @ 005ce8b6

void FUN_005ce8b6(void)

{
  common_refill_and_read_nolock<wchar_t>();
  return;
}


// ===== D3 _fread @ 005c020c

/* Library Function - Single Match
    _fread
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release */

size_t __cdecl _fread(void *_DstBuf,size_t _ElementSize,size_t _Count,FILE *_File)

{
  size_t sVar1;
  
  sVar1 = _fread_s(_DstBuf,0xffffffff,_ElementSize,_Count,_File);
  return sVar1;
}


// ===== D3 common_ftell<long> @ 005c0612

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    long __cdecl common_ftell<long>(class __crt_stdio_stream)
   
   Library: Visual Studio 2015 Release */

long __cdecl common_ftell<long>(FILE *param_1)

{
  int *piVar1;
  long lVar2;
  
  if (param_1 == (FILE *)0x0) {
    piVar1 = __errno();
    *piVar1 = 0x16;
    FUN_005bb872();
    lVar2 = -1;
  }
  else {
    __lock_file(param_1);
    lVar2 = common_ftell_nolock<long>(param_1);
    FUN_005c0675();
  }
  return lVar2;
}


// ===== D4 common_fseek @ 005c03be

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    int __cdecl common_fseek(class __crt_stdio_stream,__int64,int)
   
   Library: Visual Studio 2015 Release */

int __cdecl common_fseek(FILE *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  
  if ((param_1 == (FILE *)0x0) || (((param_4 != 0 && (param_4 != 1)) && (param_4 != 2)))) {
    piVar1 = __errno();
    *piVar1 = 0x16;
    FUN_005bb872();
    iVar2 = -1;
  }
  else {
    __lock_file(param_1);
    iVar2 = common_fseek_nolock(param_1,param_2,param_3,param_4);
    FUN_005c043b();
  }
  return iVar2;
}


// ===== D4 _fclose @ 005bf98b

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _fclose
   
   Library: Visual Studio 2015 Release */

int __cdecl _fclose(FILE *_File)

{
  int *piVar1;
  int iVar2;
  
  if (_File == (FILE *)0x0) {
    piVar1 = __errno();
    *piVar1 = 0x16;
    FUN_005bb872();
  }
  else {
    if (((uint)_File->_flag >> 0xc & 1) == 0) {
      __lock_file(_File);
      iVar2 = __fclose_nolock(_File);
      FUN_005bfa01();
      return iVar2;
    }
    __acrt_stdio_free_stream();
  }
  return -1;
}


// ===== D4 common_flush_all @ 005bfee9

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _common_flush_all
   
   Library: Visual Studio 2015 Release */

int __cdecl common_flush_all(int param_1)

{
  undefined4 *puVar1;
  FILE *_File;
  int iVar2;
  undefined4 *puVar3;
  int local_28;
  int local_20;
  
  local_20 = 0;
  local_28 = 0;
  ___acrt_lock(8);
  puVar1 = DAT_006653ec + DAT_006653e8;
  for (puVar3 = DAT_006653ec; puVar3 != puVar1; puVar3 = puVar3 + 1) {
    _File = (FILE *)*puVar3;
    if (_File != (FILE *)0x0) {
      __lock_file(_File);
      if (((uint)_File->_flag >> 0xd & 1) != 0) {
        if (param_1 == 1) {
          iVar2 = __fflush_nolock(_File);
          if (iVar2 != -1) {
            local_20 = local_20 + 1;
          }
        }
        else if ((param_1 == 0) && (((uint)_File->_flag >> 1 & 1) != 0)) {
          iVar2 = __fflush_nolock(_File);
          if (iVar2 == -1) {
            local_28 = -1;
          }
        }
      }
      FUN_005bff8e();
    }
  }
  FUN_005bffb8();
  if (param_1 != 1) {
    local_20 = local_28;
  }
  return local_20;
}


// ===== D4 _fflush @ 005bffc1

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    _fflush
   
   Library: Visual Studio 2015 Release */

int __cdecl _fflush(FILE *_File)

{
  int iVar1;
  
  if (_File == (FILE *)0x0) {
    iVar1 = common_flush_all(0);
  }
  else {
    __lock_file(_File);
    iVar1 = __fflush_nolock(_File);
    FUN_005c0012();
  }
  return iVar1;
}


// ===== D4 operator()<<lambda_b0cac3301889906f8da68b04e3d9a7f4>,<lambda_9a20e10065b92b5193c3597a66cba9d4>&,<lambda_24b35df97fd4c1fecac72a72d95cc146>_> @ 005be93a

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    public: int __thiscall __crt_seh_guarded_call<int>::operator()<class
   <lambda_b0cac3301889906f8da68b04e3d9a7f4>,class <lambda_9a20e10065b92b5193c3597a66cba9d4> &,class
   <lambda_24b35df97fd4c1fecac72a72d95cc146> >(class <lambda_b0cac3301889906f8da68b04e3d9a7f4>
   &&,class <lambda_9a20e10065b92b5193c3597a66cba9d4> &,class
   <lambda_24b35df97fd4c1fecac72a72d95cc146> &&)
   
   Library: Visual Studio 2015 Release */

int __thiscall
__crt_seh_guarded_call<int>::
operator()<<lambda_b0cac3301889906f8da68b04e3d9a7f4>,<lambda_9a20e10065b92b5193c3597a66cba9d4>&,<lambda_24b35df97fd4c1fecac72a72d95cc146>_>
          (__crt_seh_guarded_call<int> *this,<lambda_b0cac3301889906f8da68b04e3d9a7f4> *param_1,
          <lambda_9a20e10065b92b5193c3597a66cba9d4> *param_2,
          <lambda_24b35df97fd4c1fecac72a72d95cc146> *param_3)

{
  int iVar1;
  
  __lock_file(*(FILE **)param_1);
  iVar1 = <lambda_9a20e10065b92b5193c3597a66cba9d4>::operator()(param_2);
  FUN_005be97f();
  return iVar1;
}


// ===== D4 operator()<<lambda_11b4f7b0d3157825a5656a18eba1ae27>,<lambda_b51c0495177f500e782686251704ae76>&,<lambda_cf89b47920b5017557bfe891e78aca36>_> @ 005c0b74

/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */
/* WARNING: Function: __SEH_epilog4 replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    public: unsigned int __thiscall __crt_seh_guarded_call<unsigned int>::operator()<class
   <lambda_11b4f7b0d3157825a5656a18eba1ae27>,class <lambda_b51c0495177f500e782686251704ae76> &,class
   <lambda_cf89b47920b5017557bfe891e78aca36> >(class <lambda_11b4f7b0d3157825a5656a18eba1ae27>
   &&,class <lambda_b51c0495177f500e782686251704ae76> &,class
   <lambda_cf89b47920b5017557bfe891e78aca36> &&)
   
   Library: Visual Studio 2015 Release */

uint __thiscall
__crt_seh_guarded_call<unsigned_int>::
operator()<<lambda_11b4f7b0d3157825a5656a18eba1ae27>,<lambda_b51c0495177f500e782686251704ae76>&,<lambda_cf89b47920b5017557bfe891e78aca36>_>
          (__crt_seh_guarded_call<unsigned_int> *this,
          <lambda_11b4f7b0d3157825a5656a18eba1ae27> *param_1,
          <lambda_b51c0495177f500e782686251704ae76> *param_2,
          <lambda_cf89b47920b5017557bfe891e78aca36> *param_3)

{
  uint uVar1;
  
  __lock_file(*(FILE **)param_1);
  uVar1 = <lambda_b51c0495177f500e782686251704ae76>::operator()(param_2);
  FUN_005c0bb9();
  return uVar1;
}


// ===== D4 FUN_005cee40 @ 005cee40

void FUN_005cee40(void)

{
  common_flush_and_write_nolock<char>();
  return;
}


// ===== D4 FUN_005cee4b @ 005cee4b

void FUN_005cee4b(void)

{
  common_flush_and_write_nolock<wchar_t>();
  return;
}


// ===== D4 FUN_0046a450 @ 0046a450

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __thiscall FUN_0046a450(int *param_1,CDC *param_2,int *param_3)

{
  CDC *pCVar1;
  HDC pHVar2;
  void *pvVar3;
  LPARAM lParam;
  WPARAM wParam;
  int *piVar4;
  RECT *pRVar5;
  int iVar6;
  int cy;
  undefined1 auStack_66 [2];
  CDC local_58 [16];
  CDC local_48 [4];
  HDC__ *local_44;
  int local_38;
  undefined **local_34;
  void *local_30;
  CGdiObject *local_2c;
  CDC *local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005df530;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(local_48 + 0x44);
  ExceptionList = &local_10;
  local_28 = param_2;
  CDC::CDC(local_58);
  local_8 = 0;
  if (param_2 == (CDC *)0x0) {
    pHVar2 = (HDC)0x0;
  }
  else {
    pHVar2 = *(HDC *)(param_2 + 4);
  }
  CreateCompatibleDC(pHVar2);
  FUN_00497038();
  FUN_00497932();
  CDC::FillSolidRect(param_2,0,0,param_3[2] - *param_3,param_3[3] - param_3[1],param_1[0x2e]);
  iVar6 = param_3[2] - *param_3;
  if (param_1[0x34] < param_3[2] - *param_3) {
    iVar6 = param_1[0x34];
  }
  cy = param_3[3] - param_3[1];
  if (param_1[0x35] < param_3[3] - param_3[1]) {
    cy = param_1[0x35];
  }
  pHVar2 = (HDC)0x0;
  if (param_1 != (int *)0xffffff28) {
    pHVar2 = (HDC)param_1[0x37];
  }
  BitBlt(*(HDC *)(param_2 + 4),0,0,iVar6,cy,pHVar2,0,0,0xcc0020);
  FUN_0043e310(&local_38,&DAT_00667724);
  local_30 = (void *)0x0;
  local_34 = CBitmap::vftable;
  local_8._0_1_ = 2;
  local_2c = (CGdiObject *)(auStack_66 + -6);
  FUN_0043ee30(local_38 + -0x10);
  FUN_00443120();
  CDC::CDC(local_48);
  pCVar1 = local_28;
  local_8 = CONCAT31(local_8._1_3_,3);
  CreateCompatibleDC(*(HDC *)(local_28 + 4));
  FUN_00497038();
  local_2c = CDC::SelectGdiObject(local_44,local_30);
  StretchBlt(*(HDC *)(pCVar1 + 4),0,0,(int)(DAT_0065a994 * _DAT_006300a0),
             (int)(DAT_0065a994 * _DAT_00630084),local_44,0,0,0x210,0x16d,0xcc0020);
  local_18 = (int)(DAT_0065a994 * _DAT_00630078);
  local_1c = (int)(DAT_0065a994 * _DAT_0062ffe0);
  local_24 = (int)(DAT_0065a994 * _DAT_0062feb8);
  local_20 = (int)(DAT_0065a994 * _DAT_0062ff10);
  FUN_0049d019(&local_24);
  pCVar1 = local_28;
  local_18 = (int)(DAT_0065a994 * _DAT_00630078);
  local_1c = (int)(DAT_0065a994 * _DAT_0063007c);
  local_24 = (int)(DAT_0065a994 * _DAT_0062fff8);
  local_20 = (int)(DAT_0065a994 * _DAT_0062ff10);
  FUN_0049d019(&local_24);
  pvVar3 = (void *)0x0;
  if (local_2c != (CGdiObject *)0x0) {
    pvVar3 = *(void **)(local_2c + 4);
  }
  CDC::SelectGdiObject(local_44,pvVar3);
  DeleteObject(local_30);
  CDC::DeleteDC(local_48);
  (**(code **)(*param_1 + 400))(pCVar1);
  CDC::DeleteDC(local_58);
  if (param_1[0x7f] == 0) {
    param_1[0x7f] = 1;
    lParam = FUN_004982f8();
    wParam = FUN_004982f8();
    SendMessageW(*(HWND *)(param_1[0x7e] + 0x20),0xb1,wParam,lParam);
  }
  if (param_1[0x80] != 0) {
    param_1[0x80] = 0;
    FUN_0046e720();
    piVar4 = (int *)FUN_004816f0(0x7da);
    if (piVar4 != (int *)0x0) {
      pRVar5 = (RECT *)(**(code **)(*piVar4 + 0x14))(&local_24);
      InvalidateRect((HWND)param_1[8],pRVar5,1);
    }
    piVar4 = (int *)FUN_004816f0(0x7db);
    if (piVar4 != (int *)0x0) {
      pRVar5 = (RECT *)(**(code **)(*piVar4 + 0x14))(&local_24);
      InvalidateRect((HWND)param_1[8],pRVar5,1);
    }
  }
  if (param_1[0x82] != 0) {
    param_1[0x82] = 0;
    FUN_0046f5e0();
  }
  if (param_1[0x83] != 0) {
    param_1[0x83] = 0;
    FUN_0046c220();
  }
  CDC::~CDC(local_48);
  local_34 = CBitmap::vftable;
  FUN_0043dc90();
  local_8 = local_8 & 0xffffff00;
  LOCK();
  piVar4 = (int *)(local_38 + -4);
  iVar6 = *piVar4;
  *piVar4 = *piVar4 + -1;
  UNLOCK();
  if (iVar6 + -1 < 1) {
    (**(code **)(**(int **)(local_38 + -0x10) + 4))((undefined4 *)(local_38 + -0x10));
  }
  CDC::~CDC(local_58);
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(local_48 + 0x44));
  return;
}


// ===== D4 FUN_00435700 @ 00435700

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_00435700(int param_1)

{
  int *piVar1;
  int iVar2;
  HGDIOBJ ho;
  undefined4 *puVar3;
  undefined1 auStack_2e [2];
  int local_1c;
  undefined1 *local_18;
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d9d10;
  local_10 = ExceptionList;
  local_14 = DAT_00659ffc ^ (uint)(auStack_2e + 0x2a);
  ExceptionList = &local_10;
  FUN_0048da4c();
  if (DAT_0066597c != 0) {
    timeKillEvent(DAT_0066597c);
    timeEndPeriod(*(UINT *)(param_1 + 0xe17c4));
    DAT_0066597c = 0;
  }
  Sleep(0x32);
  ho = DAT_0065a9ac;
  if (DAT_0065a9ac != (HGDIOBJ)0x0) {
    _DAT_0065a9c0 = 0;
    DAT_0065a9ac = (HGDIOBJ)0x0;
    uRam0065a9b0 = 0;
    uRam0065a9b4 = 0;
    uRam0065a9b8 = 0;
    _DAT_0065a9bc = 0;
    _DAT_0065a9c8 = 0xffffffff;
    _DAT_0065a9cc = 0xffffffff;
    _DAT_0065a9c4 = 0;
    DeleteObject(ho);
  }
  if (*(int *)(param_1 + 0xe1770) != 0) {
    KillTimer(*(HWND *)(param_1 + 0x20),0x46);
    *(undefined4 *)(param_1 + 0xe1770) = 0;
    FUN_0042fd20();
    FUN_00433340();
  }
  if (DAT_00665958 != (HANDLE)0x0) {
    CloseHandle(DAT_00665958);
    DAT_00665958 = (HANDLE)0x0;
  }
  if (*(HANDLE *)(param_1 + 0x240) != (HANDLE)0x0) {
    CloseHandle(*(HANDLE *)(param_1 + 0x240));
    *(undefined4 *)(param_1 + 0x240) = 0;
  }
  if (*(int *)(param_1 + 0x268) != 0) {
    puVar3 = (undefined4 *)FUN_0043ee30();
    local_18 = (undefined1 *)_wcstol((wchar_t *)(puVar3 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar3 + 3;
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 + -1 < 1) {
      (**(code **)(*(int *)*puVar3 + 4))();
    }
    FUN_00447290(&local_1c,(int)local_18 + 0xc);
    local_8 = 0;
    local_18 = auStack_2e + -6;
    FUN_0043ee30(local_1c + -0x10);
    local_8 = CONCAT31(local_8._1_3_,1);
    puVar3 = (undefined4 *)FUN_0043ee30(DAT_009c181c + -0x10);
    local_18 = (undefined1 *)_wcstol((wchar_t *)(puVar3 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar3 + 3;
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 + -1 < 1) {
      (**(code **)(*(int *)*puVar3 + 4))(puVar3);
    }
    local_8 = local_8 & 0xffffff00;
    FUN_00431010(local_18);
    local_8 = 0xffffffff;
    LOCK();
    piVar1 = (int *)(local_1c + -4);
    iVar2 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar2 + -1 < 1) {
      (**(code **)(**(int **)(local_1c + -0x10) + 4))();
    }
  }
  Shell_NotifyIconW(2,(PNOTIFYICONDATAW)(param_1 + 0x2d4));
  ExceptionList = local_10;
  __security_check_cookie(local_14 ^ (uint)(auStack_2e + 0x2a));
  return;
}


// ===== D4 FUN_00422c20 @ 00422c20

void __thiscall FUN_00422c20(int param_1,undefined4 param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  int *piVar3;
  undefined4 *puVar4;
  int iVar5;
  undefined4 *puVar6;
  long lVar7;
  int local_508;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = -1;
  puStack_c = &LAB_005d8dc1;
  local_10 = ExceptionList;
  uVar2 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  if (param_3 == 2) {
    FUN_0049b1fd(1,&DAT_00624570,L".psf",0x1801,L"psf file(*.psf)|*.psf||",0,0);
    local_8 = 0;
    piVar3 = (int *)FUN_004965dc();
    if (piVar3 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
      FUN_0043ee00();
    }
    puVar4 = (undefined4 *)(**(code **)(*piVar3 + 0xc))();
    local_8._0_1_ = 1;
    if ((int)(puVar4[2] - 0x104 | 1 - puVar4[3]) < 0) {
      FUN_0043eb70();
    }
    GetCurrentDirectoryW(0x104,(LPWSTR)(puVar4 + 4));
    iVar5 = FUN_0049be64();
    *(undefined4 **)(iVar5 + 0x2c) = puVar4 + 4;
    iVar5 = FUN_0049be64();
    *(undefined4 *)(iVar5 + 0x18) = 1;
    uVar1 = *(undefined4 *)(param_1 + 0x20);
    iVar5 = FUN_0049be64();
    *(undefined4 *)(iVar5 + 4) = uVar1;
    puVar6 = (undefined4 *)FUN_0049be64();
    *puVar6 = 0x58;
    uVar1 = DAT_009c2e50;
    iVar5 = FUN_0049be64();
    *(undefined4 *)(iVar5 + 0x30) = uVar1;
    iVar5 = FUN_0049be64();
    *(undefined4 *)(iVar5 + 0x20) = 0x104;
    iVar5 = FUN_0049bbc2();
    if (iVar5 == 1) {
      puVar6 = (undefined4 *)FUN_0043ee30();
      lVar7 = _wcstol((wchar_t *)(puVar6 + 4),(wchar_t **)0x0,10);
      LOCK();
      piVar3 = puVar6 + 3;
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 + -1 < 1) {
        (**(code **)(*(int *)*puVar6 + 4))();
      }
      FUN_0049be6b();
      local_8._0_1_ = 2;
      FUN_0043ee30(local_508 + -0x10);
      FUN_00431010(lVar7);
      FUN_0042fd20();
      FUN_00433340();
      FUN_0042fe10();
      local_8._0_1_ = 1;
      *(undefined4 *)(param_1 + 0x280 + lVar7 * 4) = 1;
      *(undefined4 *)(param_1 + 0x294 + lVar7 * 4) = 1;
      *(undefined4 *)(param_1 + 0x2a8 + lVar7 * 4) = 1;
      *(undefined4 *)(param_1 + 700 + lVar7 * 4) = 1;
      LOCK();
      piVar3 = (int *)(local_508 + -4);
      iVar5 = *piVar3;
      *piVar3 = *piVar3 + -1;
      UNLOCK();
      if (iVar5 + -1 < 1) {
        (**(code **)(**(int **)(local_508 + -0x10) + 4))();
      }
    }
    local_8 = (uint)local_8._1_3_ << 8;
    LOCK();
    piVar3 = puVar4 + 3;
    iVar5 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar5 + -1 < 1) {
      (**(code **)(*(int *)*puVar4 + 4))();
    }
    FUN_0049b4c9();
  }
  ExceptionList = local_10;
  __security_check_cookie(uVar2 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D4 FUN_004225e0 @ 004225e0

void __thiscall FUN_004225e0(int param_1,undefined4 param_2,int param_3)

{
  uint uVar1;
  undefined4 *puVar2;
  long lVar3;
  int iVar4;
  int *piVar5;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d8cdc;
  local_10 = ExceptionList;
  uVar1 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  if (param_3 == 2) {
    puVar2 = (undefined4 *)FUN_0043ee30();
    lVar3 = _wcstol((wchar_t *)(puVar2 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar5 = puVar2 + 3;
    iVar4 = *piVar5;
    *piVar5 = *piVar5 + -1;
    UNLOCK();
    if (iVar4 + -1 < 1) {
      (**(code **)(*(int *)*puVar2 + 4))();
    }
    *(long *)(param_1 + 0xe1750) = lVar3;
    if (lVar3 < 5) {
      puVar2 = (undefined4 *)FUN_0043ee30();
      lVar3 = _wcstol((wchar_t *)(puVar2 + 4),(wchar_t **)0x0,10);
      LOCK();
      piVar5 = puVar2 + 3;
      iVar4 = *piVar5;
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (iVar4 + -1 < 1) {
        (**(code **)(*(int *)*puVar2 + 4))();
      }
      *(long *)(param_1 + 0xe1754) = lVar3;
      puVar2 = (undefined4 *)FUN_0043ee30();
      lVar3 = _wcstol((wchar_t *)(puVar2 + 4),(wchar_t **)0x0,10);
      LOCK();
      piVar5 = puVar2 + 3;
      iVar4 = *piVar5;
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (iVar4 + -1 < 1) {
        (**(code **)(*(int *)*puVar2 + 4))();
      }
      *(long *)(param_1 + 0xe1758) = lVar3;
      puVar2 = (undefined4 *)FUN_0043ee30();
      lVar3 = _wcstol((wchar_t *)(puVar2 + 4),(wchar_t **)0x0,10);
      LOCK();
      piVar5 = puVar2 + 3;
      iVar4 = *piVar5;
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (iVar4 + -1 < 1) {
        (**(code **)(*(int *)*puVar2 + 4))();
      }
      *(long *)(param_1 + 0xe175c) = lVar3;
      puVar2 = (undefined4 *)FUN_0043ee30();
      lVar3 = _wcstol((wchar_t *)(puVar2 + 4),(wchar_t **)0x0,10);
      LOCK();
      piVar5 = puVar2 + 3;
      iVar4 = *piVar5;
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (iVar4 + -1 < 1) {
        (**(code **)(*(int *)*puVar2 + 4))();
      }
      *(long *)(param_1 + 0xe1760) = lVar3;
      puVar2 = (undefined4 *)FUN_0043ee30();
      lVar3 = _wcstol((wchar_t *)(puVar2 + 4),(wchar_t **)0x0,10);
      LOCK();
      piVar5 = puVar2 + 3;
      iVar4 = *piVar5;
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (iVar4 + -1 < 1) {
        (**(code **)(*(int *)*puVar2 + 4))();
      }
      *(long *)(param_1 + 0xe1764) = lVar3;
      FUN_00456a10();
      local_8 = 0;
      iVar4 = FUN_004935d9();
      if (iVar4 == 1) {
        FUN_0042fd20();
        FUN_00433340();
        FUN_0042fe10();
      }
      FUN_00456b50();
    }
    else {
      piVar5 = (int *)FUN_004965dc();
      if (piVar5 == (int *)0x0) {
                    /* WARNING: Subroutine does not return */
        FUN_0043ee00();
      }
      puVar2 = (undefined4 *)(**(code **)(*piVar5 + 0xc))();
      local_8 = 1;
      FUN_0043ee30();
      local_8._0_1_ = 2;
      FUN_0043ee30(DAT_009c2e70 + -0x10);
      local_8._0_1_ = 1;
      FUN_00457970();
      local_8 = CONCAT31(local_8._1_3_,3);
      FUN_004935d9();
      FUN_00457b30();
      local_8 = 0xffffffff;
      LOCK();
      piVar5 = puVar2 + 3;
      iVar4 = *piVar5;
      *piVar5 = *piVar5 + -1;
      UNLOCK();
      if (iVar4 + -1 < 1) {
        (**(code **)(*(int *)*puVar2 + 4))();
      }
    }
  }
  ExceptionList = local_10;
  __security_check_cookie(uVar1 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D4 FUN_00422910 @ 00422910

void FUN_00422910(undefined4 param_1,int param_2)

{
  int *piVar1;
  uint uVar2;
  undefined4 *puVar3;
  long lVar4;
  int iVar5;
  int extraout_ECX;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_005d8d1b;
  local_10 = ExceptionList;
  uVar2 = DAT_00659ffc ^ (int)register0x00000010 - 4U;
  ExceptionList = &local_10;
  if (param_2 == 2) {
    puVar3 = (undefined4 *)FUN_0043ee30(DAT_009c181c + -0x10,uVar2);
    lVar4 = _wcstol((wchar_t *)(puVar3 + 4),(wchar_t **)0x0,10);
    LOCK();
    piVar1 = puVar3 + 3;
    iVar5 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    iVar5 = iVar5 + -1;
    if (iVar5 < 1) {
      (**(code **)(*(int *)*puVar3 + 4))(puVar3);
      iVar5 = extraout_ECX;
    }
    FUN_004631d0(&DAT_009c1878 + lVar4 * 0x3ec,iVar5);
    local_8 = 0;
    iVar5 = FUN_004935d9();
    if (iVar5 == 1) {
      FUN_0042fd20();
      FUN_00433340();
      FUN_0042fe10();
    }
    FUN_00463300();
  }
  ExceptionList = local_10;
  __security_check_cookie(uVar2 ^ (int)register0x00000010 - 4U);
  return;
}


// ===== D4 __fgetc_nolock @ 005cc148

/* Library Function - Single Match
    __fgetc_nolock
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

uint __fgetc_nolock(undefined4 *param_1)

{
  byte bVar1;
  int *piVar2;
  uint uVar3;
  
  if (param_1 == (undefined4 *)0x0) {
    piVar2 = __errno();
    *piVar2 = 0x16;
    FUN_005bb872();
    return 0xffffffff;
  }
  piVar2 = param_1 + 2;
  *piVar2 = *piVar2 + -1;
  if (*piVar2 < 0) {
    uVar3 = FUN_005ce8ab(param_1);
    return uVar3;
  }
  bVar1 = *(byte *)*param_1;
  *param_1 = (byte *)*param_1 + 1;
  return (uint)bVar1;
}


// ===== D4 __fgetwc_nolock @ 005cbfcb

/* Library Function - Single Match
    __fgetwc_nolock
   
   Library: Visual Studio 2015 Release */

wint_t __cdecl __fgetwc_nolock(FILE *_File)

{
  wint_t wVar1;
  int iVar2;
  uint uVar3;
  undefined *puVar4;
  ushort *puVar5;
  int *piVar6;
  undefined *puVar7;
  wint_t *pwVar8;
  size_t _SrcSizeInBytes;
  byte local_10;
  undefined1 local_f;
  wchar_t local_c [2];
  wint_t local_8;
  wint_t local_6;
  
  puVar7 = &DAT_0065a208;
  if (((uint)_File->_flag >> 0xc & 1) == 0) {
    iVar2 = __fileno(_File);
    if ((iVar2 == -1) || (iVar2 = __fileno(_File), iVar2 == -2)) {
      puVar4 = &DAT_0065a208;
    }
    else {
      iVar2 = __fileno(_File);
      uVar3 = __fileno(_File);
      puVar4 = (undefined *)((uVar3 & 0x3f) * 0x30 + (&DAT_00665408)[iVar2 >> 6]);
    }
    if (puVar4[0x29] != '\0') {
      pwVar8 = &local_8;
      do {
        iVar2 = FUN_005cc184(_File);
        if (iVar2 == -1) {
          return 0xffff;
        }
        *(char *)pwVar8 = (char)iVar2;
        pwVar8 = (wint_t *)((int)pwVar8 + 1);
      } while (pwVar8 != &local_6);
      return local_8;
    }
  }
  if (((uint)_File->_flag >> 0xc & 1) == 0) {
    iVar2 = __fileno(_File);
    if ((iVar2 != -1) && (iVar2 = __fileno(_File), iVar2 != -2)) {
      iVar2 = __fileno(_File);
      uVar3 = __fileno(_File);
      puVar7 = (undefined *)((uVar3 & 0x3f) * 0x30 + (&DAT_00665408)[iVar2 >> 6]);
    }
    if ((puVar7[0x28] & 0x80) != 0) {
      _SrcSizeInBytes = 1;
      iVar2 = FUN_005cc184(_File);
      if (iVar2 != -1) {
        local_10 = (byte)iVar2;
        puVar5 = ___pctype_func();
        if ((puVar5[local_10] & 0x8000) != 0) {
          iVar2 = FUN_005cc184(_File);
          if (iVar2 == -1) {
            _ungetc((int)(char)local_10,_File);
            return 0xffff;
          }
          local_f = (undefined1)iVar2;
          _SrcSizeInBytes = 2;
        }
        iVar2 = _mbtowc(local_c,(char *)&local_10,_SrcSizeInBytes);
        if (iVar2 != -1) {
          return local_c[0];
        }
        piVar6 = __errno();
        *piVar6 = 0x2a;
      }
      return 0xffff;
    }
  }
  if ((int)_File->_base < 2) {
    wVar1 = FUN_005ce8b6(_File);
    return wVar1;
  }
  _File->_base = _File->_base + -2;
  wVar1 = *(wint_t *)_File->_ptr;
  _File->_ptr = (char *)((int)_File->_ptr + 2);
  return wVar1;
}


// ===== D4 FUN_0049af5a @ 0049af5a

size_t __thiscall FUN_0049af5a(int param_1,void *param_2,size_t param_3)

{
  undefined4 uVar1;
  size_t sVar2;
  int iVar3;
  errno_t eVar4;
  ulong *puVar5;
  
  if (param_3 == 0) {
    sVar2 = 0;
LAB_0049afb9:
    return sVar2;
  }
  if (param_2 == (void *)0x0) {
                    /* WARNING: Subroutine does not return */
    FUN_0049608a();
  }
  sVar2 = _fread(param_2,1,param_3,*(FILE **)(param_1 + 0x14));
  if ((sVar2 != 0) || (iVar3 = _feof(*(FILE **)(param_1 + 0x14)), iVar3 != 0)) {
    iVar3 = _ferror(*(FILE **)(param_1 + 0x14));
    if (iVar3 == 0) goto LAB_0049afb9;
    eVar4 = _clearerr_s(*(FILE **)(param_1 + 0x14));
    FUN_0043e730(eVar4);
  }
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  puVar5 = ___doserrno();
                    /* WARNING: Subroutine does not return */
  FUN_0049daba(1,*puVar5,uVar1);
}


// ===== D4 FUN_005c0b69 @ 005c0b69

void FUN_005c0b69(void)

{
  common_ftell<long>();
  return;
}


