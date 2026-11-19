#include <windows.h>

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    int GetInteger(unsigned int index);
    void SetInteger(unsigned int index, int value);
};

class CCCombatData {
public:
    unsigned char WeaponsDrawn();
};

class CCObject {
public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual CCObject* unk10();
    char pad0[0xc60 - 4];
    CCCombatData* combat;   // +0xC60
    void AddSubAction(int a, int b, int front, unsigned char c, int d);
};

class Commands {
public:
    static int __stdcall SwitchWeaponSetsStart(int param_1, CCObject* param_2);
};

// FUNCTION: 0x00743570
int __stdcall Commands::SwitchWeaponSetsStart(int param_1, CCObject* param_2)
{
    CCObject* obj = param_2->unk10();
    if (obj != 0) {
        CDataArrays* arr = new CDataArrays();
        int v = ((CDataArrays*)*(int*)((char*)param_1 + 4))->GetInteger(0);
        arr->SetInteger(0, v);
        param_2->AddSubAction(0x16, (int)arr, 0, 1, 0);
        if (obj->combat->WeaponsDrawn() == 1) {
            CDataArrays* arr2 = new CDataArrays();
            arr2->SetInteger(0, 1);
            obj->AddSubAction(0x30, (int)arr2, 0, 1, 0);
        }
        return 1;
    }
    return 0;
}
