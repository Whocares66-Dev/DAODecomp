#include "CCObject.h"


struct SheathCommand {
    int unk0;
    CDataArrays* arr;
};


class Commands {
public:
    char pad0[0x50];
    int unk50;
    int SheathingStart(void* command, void* object);
};

// FUNCTION: 0x007429F0
int Commands::SheathingStart(void* command, void* object)
{
    CDataArrays* a = new CDataArrays();
    int v = ((SheathCommand*)command)->arr->GetInteger(1);
    a->SetInteger(0, v);
    ((CCObject*)object)->AddSubAction(0x24, (int)a, 0, 0, 0);
    CDataArrays* b = new CDataArrays(*(CDataArrays*)(command = ((SheathCommand*)command)->arr));
    ((CCObject*)object)->AddSubAction(0x30, (int)b, 0, 1, 0);
    return 1;
}
