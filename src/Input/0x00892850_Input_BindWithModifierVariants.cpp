// Candidate for 0x00892850 Input::BindWithModifierVariants. Check: python tools/daocheck.py <this file>

typedef unsigned int uint;

class InputWord {
public:
    uint GetCode();
    uint* MakeKeyboard(uint* code, uint* mods);
    uint* MakeMouse(uint* code, uint* mods);
    uint unk0;
};

class Stub {
public:
    void* CopyDword(const uint* src);
    uint unk0;
};

class Input {
public:
    static Input* Get();
    int AppendBinding(int* key, int input);
    static void __stdcall BindWithModifierVariants(uint* param_1, int param_2, char param_3);
};

// The function's stack frame: its locals in the order the original laid them out (offsets from the frame base).
struct BindFrame {
    uint local_100;
    Stub local_fc;
    uint local_f8[4];
    Stub local_e8;
    Stub local_e4;
    uint local_e0[4];
    Stub local_d0;
    Stub local_cc;
    uint local_c8[4];
    Stub local_b8;
    Stub local_b4;
    uint local_b0[4];
    Stub local_a0;
    Stub local_9c;
    uint local_98[4];
    Stub local_88;
    Stub local_84;
    uint local_80[3];
    Stub local_74;
    Stub local_70;
    uint local_6c[4];
    Stub local_5c;
    uint local_58;
    uint local_54[3];
    Stub local_48;
    Stub local_44;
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

// FUNCTION: 0x00892850
void __stdcall Input::BindWithModifierVariants(uint *param_1, int param_2, char param_3)
{
    BindFrame f;
    uint uVar1;
    uint *puVar2;

    if (param_3 != '\0') {
        uVar1 = *param_1 & 0xf0000000;
        if ((int)uVar1 <= 0x30000000) {
            if (uVar1 == 0x30000000) goto LAB_common;
            if (uVar1 != 0x10000000) {
                if (uVar1 != 0x20000000) return;
                f.local_80[0] = 0;
                f.local_f8[0] = ((InputWord*)param_1)->GetCode();
                puVar2 = f.local_40.MakeMouse(f.local_f8, f.local_80);
                f.local_44.CopyDword(puVar2);
                Input::Get()->AppendBinding((int*)&f.local_44, param_2);
                f.local_f8[2] = 0x100000;
                f.local_80[2] = ((InputWord*)param_1)->GetCode();
                puVar2 = f.local_38.MakeMouse(f.local_80 + 2, f.local_f8 + 2);
                f.local_e8.CopyDword(puVar2);
                Input::Get()->AppendBinding((int*)&f.local_e8, param_2);
                f.local_54[1] = 0x400000;
                f.local_e0[0] = ((InputWord*)param_1)->GetCode();
                puVar2 = f.local_10.MakeMouse(f.local_e0, f.local_54 + 1);
                f.local_70.CopyDword(puVar2);
                Input::Get()->AppendBinding((int*)&f.local_70, param_2);
                f.local_e0[2] = 0x200000;
                f.local_58 = ((InputWord*)param_1)->GetCode();
                puVar2 = f.local_30.MakeMouse(&f.local_58, f.local_e0 + 2);
                f.local_d0.CopyDword(puVar2);
                Input::Get()->AppendBinding((int*)&f.local_d0, param_2);
                f.local_6c[1] = 0x500000;
                f.local_c8[0] = ((InputWord*)param_1)->GetCode();
                puVar2 = f.local_18.MakeMouse(f.local_c8, f.local_6c + 1);
                f.local_48.CopyDword(puVar2);
                Input::Get()->AppendBinding((int*)&f.local_48, param_2);
                f.local_c8[2] = 0x600000;
                f.local_6c[3] = ((InputWord*)param_1)->GetCode();
                puVar2 = f.local_28.MakeMouse(f.local_6c + 3, f.local_c8 + 2);
                f.local_b8.CopyDword(puVar2);
                Input::Get()->AppendBinding((int*)&f.local_b8, param_2);
                f.local_80[1] = 0x300000;
                f.local_b0[0] = ((InputWord*)param_1)->GetCode();
                puVar2 = f.local_8.MakeMouse(f.local_b0, f.local_80 + 1);
                f.local_74.CopyDword(puVar2);
                Input::Get()->AppendBinding((int*)&f.local_74, param_2);
                f.local_b0[2] = 0x700000;
                f.local_6c[0] = ((InputWord*)param_1)->GetCode();
                puVar2 = f.local_20.MakeMouse(f.local_6c, f.local_b0 + 2);
                f.local_a0.CopyDword(puVar2);
                Input::Get()->AppendBinding((int*)&f.local_a0, param_2);
                return;
            }
            f.local_6c[2] = 0;
            f.local_98[0] = ((InputWord*)param_1)->GetCode();
            puVar2 = f.local_3c.MakeKeyboard(f.local_98, f.local_6c + 2);
            f.local_5c.CopyDword(puVar2);
            Input::Get()->AppendBinding((int*)&f.local_5c, param_2);
            f.local_98[2] = 0x100000;
            f.local_54[0] = ((InputWord*)param_1)->GetCode();
            puVar2 = f.local_34.MakeKeyboard(f.local_54, f.local_98 + 2);
            f.local_88.CopyDword(puVar2);
            Input::Get()->AppendBinding((int*)&f.local_88, param_2);
            f.local_54[2] = 0x400000;
            f.local_100 = ((InputWord*)param_1)->GetCode();
            puVar2 = f.local_2c.MakeKeyboard(&f.local_100, f.local_54 + 2);
            f.local_fc.CopyDword(puVar2);
            Input::Get()->AppendBinding((int*)&f.local_fc, param_2);
            f.local_f8[1] = 0x200000;
            f.local_f8[3] = ((InputWord*)param_1)->GetCode();
            puVar2 = f.local_24.MakeKeyboard(f.local_f8 + 3, f.local_f8 + 1);
            f.local_e4.CopyDword(puVar2);
            Input::Get()->AppendBinding((int*)&f.local_e4, param_2);
            f.local_e0[1] = 0x500000;
            f.local_e0[3] = ((InputWord*)param_1)->GetCode();
            puVar2 = f.local_1c.MakeKeyboard(f.local_e0 + 3, f.local_e0 + 1);
            f.local_cc.CopyDword(puVar2);
            Input::Get()->AppendBinding((int*)&f.local_cc, param_2);
            f.local_c8[1] = 0x600000;
            f.local_c8[3] = ((InputWord*)param_1)->GetCode();
            puVar2 = f.local_14.MakeKeyboard(f.local_c8 + 3, f.local_c8 + 1);
            f.local_b4.CopyDword(puVar2);
            Input::Get()->AppendBinding((int*)&f.local_b4, param_2);
            f.local_b0[1] = 0x300000;
            f.local_b0[3] = ((InputWord*)param_1)->GetCode();
            puVar2 = f.local_c.MakeKeyboard(f.local_b0 + 3, f.local_b0 + 1);
            f.local_9c.CopyDword(puVar2);
            Input::Get()->AppendBinding((int*)&f.local_9c, param_2);
            f.local_98[1] = 0x700000;
            f.local_98[3] = ((InputWord*)param_1)->GetCode();
            puVar2 = f.local_4.MakeKeyboard(f.local_98 + 3, f.local_98 + 1);
            f.local_84.CopyDword(puVar2);
            Input::Get()->AppendBinding((int*)&f.local_84, param_2);
            return;
        }
        if (uVar1 != 0x40000000) return;
LAB_common:
        Input::Get()->AppendBinding((int*)param_1, param_2);
        return;
    }
    Input::Get()->AppendBinding((int*)param_1, param_2);
    return;
}
