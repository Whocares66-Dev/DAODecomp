#include "CCObject.h"
#include "CDataArrays.h"


class CCCreature;


struct EffectArg {
    int unk0;
    CDataArrays* data;
};

class Commands {
public:
    static int __stdcall ExecuteEffectStart(int param_1, CCObject* object);
};

__forceinline CDataArrays* EffectDataOf(int p)
{
    return ((EffectArg*)p)->data;
}

// FUNCTION: 0x00742B70
int __stdcall Commands::ExecuteEffectStart(int param_1, CCObject* object)
{
    if (object->GetCreature() != 0 && param_1 != 0) {
        CDataArrays* q = new CDataArrays(*EffectDataOf(param_1));
        q->SetInteger(0, 0);
        object->AddSubAction(0x33, (int)q, 0, 0, 0);
        return 1;
    }
    return 0;
}
