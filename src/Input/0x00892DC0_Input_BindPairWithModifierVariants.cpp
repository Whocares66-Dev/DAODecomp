#include "InputWord.h"
typedef unsigned int uint;
class Stub { public: void* CopyDword(const uint*); uint value; };
class Input { public: static Input* Get(); int AppendBindingPair(int*,int*,int); static void __stdcall BindPairWithModifierVariants(uint*,int*,int,char); };
struct BindFrame {
  uint local_200;

  Stub local_1fc;

  uint local_1f8;

  Stub local_1f4;

  uint local_1f0[2];

  Stub local_1e8;

  uint local_1e4;

  uint local_1e0[3];

  uint local_1d4;

  Stub local_1d0;

  Stub local_1cc;

  uint local_1c8;

  Stub local_1c4;

  uint local_1c0[2];

  Stub local_1b8;

  uint local_1b4;

  uint local_1b0[3];

  uint local_1a4;

  Stub local_1a0;

  Stub local_19c;

  uint local_198;

  Stub local_194;

  uint local_190[2];

  Stub local_188;

  uint local_184;

  uint local_180[3];

  uint local_174;

  Stub local_170;

  Stub local_16c;

  uint local_168;

  Stub local_164;

  uint local_160[2];

  Stub local_158;

  uint local_154;

  uint local_150[3];

  uint local_144;

  Stub local_140;

  Stub local_13c;

  uint local_138;

  Stub local_134;

  uint local_130[2];

  Stub local_128;

  uint local_124;

  uint local_120[3];

  uint local_114;

  Stub local_110;

  Stub local_10c;

  uint local_108;

  Stub local_104;

  uint local_100;

  Stub local_fc;

  Stub local_f8;

  uint local_f4[4];

  Stub local_e4;

  Stub local_e0;

  uint local_dc[4];

  Stub local_cc;

  Stub local_c8;

  uint local_c4[3];

  Stub local_b8;

  Stub local_b4;

  uint local_b0[5];

  Stub local_9c;

  Stub local_98;

  uint local_94[5];

  InputWord local_80;

  InputWord local_7c;

  InputWord local_78;

  InputWord local_74;

  InputWord local_70;

  InputWord local_6c;

  InputWord local_68;

  InputWord local_64;

  InputWord local_60;

  InputWord local_5c;

  InputWord local_58;

  InputWord local_54;

  InputWord local_50;

  InputWord local_4c;

  InputWord local_48;

  InputWord local_44;

  InputWord local_40;

  InputWord local_3c;

  InputWord local_38;

  InputWord local_34;

  InputWord local_30;

  InputWord local_2c;

  InputWord local_28;

  InputWord local_24;

  InputWord local_20;

  InputWord local_1c;

  InputWord local_18;

  InputWord local_14;

  InputWord local_10;

  InputWord local_c;

  InputWord local_8;

  InputWord local_4;

  

};
// FUNCTION: 0x00892DC0
void __stdcall Input::BindPairWithModifierVariants(uint* param_1,int* param_2,int param_3,char param_4)
{
BindFrame f; uint uVar1; uint* puVar2; Input* pIVar3; Stub *pSVar4, *pSVar5; int iVar6;
  if (param_4 != 0) {
    uVar1 = *param_1 & 0xf0000000;
    if ((int)uVar1 <= 0x30000000) {
      if (uVar1 == 0x30000000) goto common;
      if (uVar1 != 0x10000000) {
        if (uVar1 != 0x20000000) return;
      f.local_100 = 0;

      f.local_1f8 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_80.MakeMouse(&f.local_1f8,&f.local_100);

      f.local_f8.CopyDword(puVar2);

      f.local_94[4] = 0;

      f.local_1f0[0] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_78.MakeMouse(f.local_1f0,f.local_94 + 4);

      f.local_1e8.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_1e8, (int*)&f.local_f8, param_3);

      f.local_b0[4] = 0x100000;

      f.local_1e0[0] = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_20.MakeMouse(f.local_1e0,f.local_b0 + 4);

      f.local_b8.CopyDword(puVar2);

      f.local_f4[1] = 0x100000;

      f.local_1e0[2] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_70.MakeMouse(f.local_1e0 + 2,f.local_f4 + 1);

      f.local_1d0.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_1d0, (int*)&f.local_b8, param_3);

      f.local_f4[3] = 0x400000;

      f.local_1c8 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_38.MakeMouse(&f.local_1c8,f.local_f4 + 3);

      f.local_e0.CopyDword(puVar2);

      f.local_94[1] = 0x400000;

      f.local_1c0[0] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_68.MakeMouse(f.local_1c0,f.local_94 + 1);

      f.local_1b8.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_1b8, (int*)&f.local_e0, param_3);

      f.local_b0[0] = 0x200000;

      f.local_1b0[0] = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_10.MakeMouse(f.local_1b0,f.local_b0);

      f.local_98.CopyDword(puVar2);

      f.local_dc[1] = 0x200000;

      f.local_1b0[2] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_60.MakeMouse(f.local_1b0 + 2,f.local_dc + 1);

      f.local_1a0.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_1a0, (int*)&f.local_98, param_3);

      f.local_dc[3] = 0x500000;

      f.local_198 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_30.MakeMouse(&f.local_198,f.local_dc + 3);

      f.local_c8.CopyDword(puVar2);

      f.local_b0[2] = 0x500000;

      f.local_190[0] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_58.MakeMouse(f.local_190,f.local_b0 + 2);

      f.local_188.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_188, (int*)&f.local_c8, param_3);

      f.local_94[3] = 0x600000;

      f.local_180[0] = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_18.MakeMouse(f.local_180,f.local_94 + 3);

      f.local_fc.CopyDword(puVar2);

      f.local_c4[1] = 0x600000;

      f.local_180[2] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_50.MakeMouse(f.local_180 + 2,f.local_c4 + 1);

      f.local_170.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_170, (int*)&f.local_fc, param_3);

      f.local_f4[0] = 0x300000;

      f.local_168 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_28.MakeMouse(&f.local_168,f.local_f4);

      f.local_e4.CopyDword(puVar2);

      f.local_f4[2] = 0x300000;

      f.local_160[0] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_48.MakeMouse(f.local_160,f.local_f4 + 2);

      f.local_158.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_158, (int*)&f.local_e4, param_3);

      f.local_dc[0] = 0x700000;

      f.local_150[0] = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_8.MakeMouse(f.local_150,f.local_dc);

      f.local_cc.CopyDword(puVar2);

      f.local_dc[2] = 0x700000;

      f.local_150[2] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_40.MakeMouse(f.local_150 + 2,f.local_dc + 2);

      f.local_140.CopyDword(puVar2);

      Input::Get()->AppendBindingPair((int*)&f.local_140, (int*)&f.local_cc, param_3);
      return;
      }
      f.local_c4[0] = 0;

      f.local_138 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_7c.MakeKeyboard(&f.local_138,f.local_c4);

      f.local_b4.CopyDword(puVar2);

      f.local_c4[2] = 0;

      f.local_130[0] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_74.MakeKeyboard(f.local_130,f.local_c4 + 2);

      f.local_128.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_128, (int*)&f.local_b4, param_3);

      f.local_b0[1] = 0x100000;

      f.local_120[0] = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_6c.MakeKeyboard(f.local_120,f.local_b0 + 1);

      f.local_9c.CopyDword(puVar2);

      f.local_b0[3] = 0x100000;

      f.local_120[2] = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_64.MakeKeyboard(f.local_120 + 2,f.local_b0 + 3);

      f.local_110.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_110, (int*)&f.local_9c, param_3);

      f.local_94[0] = 0x400000;

      f.local_108 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_5c.MakeKeyboard(&f.local_108,f.local_94);

      f.local_1fc.CopyDword(puVar2);

      f.local_94[2] = 0x400000;

      f.local_200 = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_54.MakeKeyboard(&f.local_200,f.local_94 + 2);

      f.local_1f4.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_1f4, (int*)&f.local_1fc, param_3);

      f.local_1f0[1] = 0x200000;

      f.local_1e4 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_4c.MakeKeyboard(&f.local_1e4,f.local_1f0 + 1);

      f.local_1cc.CopyDword(puVar2);

      f.local_1e0[1] = 0x200000;

      f.local_1d4 = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_44.MakeKeyboard(&f.local_1d4,f.local_1e0 + 1);

      f.local_1c4.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_1c4, (int*)&f.local_1cc, param_3);

      f.local_1c0[1] = 0x500000;

      f.local_1b4 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_3c.MakeKeyboard(&f.local_1b4,f.local_1c0 + 1);

      f.local_19c.CopyDword(puVar2);

      f.local_1b0[1] = 0x500000;

      f.local_1a4 = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_34.MakeKeyboard(&f.local_1a4,f.local_1b0 + 1);

      f.local_194.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_194, (int*)&f.local_19c, param_3);

      f.local_190[1] = 0x600000;

      f.local_184 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_2c.MakeKeyboard(&f.local_184,f.local_190 + 1);

      f.local_16c.CopyDword(puVar2);

      f.local_180[1] = 0x600000;

      f.local_174 = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_24.MakeKeyboard(&f.local_174,f.local_180 + 1);

      f.local_164.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_164, (int*)&f.local_16c, param_3);

      f.local_160[1] = 0x300000;

      f.local_154 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_1c.MakeKeyboard(&f.local_154,f.local_160 + 1);

      f.local_13c.CopyDword(puVar2);

      f.local_150[1] = 0x300000;

      f.local_144 = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_14.MakeKeyboard(&f.local_144,f.local_150 + 1);

      f.local_134.CopyDword(puVar2);
      Input::Get()->AppendBindingPair((int*)&f.local_134, (int*)&f.local_13c, param_3);

      f.local_130[1] = 0x700000;

      f.local_124 = ((InputWord*)param_2)->GetCode();

      puVar2 = f.local_c.MakeKeyboard(&f.local_124,f.local_130 + 1);

      f.local_10c.CopyDword(puVar2);

      f.local_120[1] = 0x700000;

      f.local_114 = ((InputWord*)param_1)->GetCode();

      puVar2 = f.local_4.MakeKeyboard(&f.local_114,f.local_120 + 1);

      f.local_104.CopyDword(puVar2);

      Input::Get()->AppendBindingPair((int*)&f.local_104, (int*)&f.local_10c, param_3);
      return;
    }
    if (uVar1 != 0x40000000) return;
common:
    Input::Get()->AppendBindingPair((int*)param_1,param_2,param_3);
    return;
  }
  Input::Get()->AppendBindingPair((int*)param_1,param_2,param_3);
}
