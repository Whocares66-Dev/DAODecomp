#include <new.h>
#include <intrin.h>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Input;
struct GASObject;
struct RefTarget
{
    void(__thiscall *addref)(GASObject *);
    void(__fastcall *release)(GASObject *, int);
};
struct GASObject
{
    int unk0;
    int unk4;
    RefTarget *unk8;
    int unkC;
};

struct GASValueEx : GASValue
{
    void FUN_00984200(GASObject *);
};
struct GASStyleSheetObject : GASObject
{
    char pad10[0x24];
    GASStyleSheetObject(Input *) throw();
};
struct Args
{
    int unk0;
    GASValueEx *value;
    GASObjectInterface *object;
    int pad[3];
    Input *input;
};
// Assigns an existing stylesheet object or creates one for the value.
// FUNCTION: 0x009AE1D0
void FUN_009AE1D0(Args *args)
{
    GASObject *object;
    if (args->object && ((int(__thiscall *)(GASObjectInterface *))(*(void ***)args->object)[2])(args->object) == 0x1f &&
        !((bool(__thiscall *)(GASObjectInterface *))(*(void ***)args->object)[18])(args->object))
    {
        if (args->object)
        {
            object = (GASObject *)((char *)args->object - 0x10);
            if (object)
                object->unk8->addref(object);
        }
        else
        {
            object = 0;
            _ReadWriteBarrier();
        }
    }
    else
    {
        void *p = GMemory::Alloc(0x34);
        GASStyleSheetObject *sheet;
        if (p)
        {
            ((GASObject *)p)->unk4 = 0x56471e89;
            ((GASObject *)p)->unk8 = (RefTarget *)0x9fe1234a;
            sheet = new (p) GASStyleSheetObject(args->input);
        }
        else
        {
            sheet = 0;
        }
        _ReadWriteBarrier();
        object = sheet;
    }
    args->value->FUN_00984200(object);
    if (object)
        object->unk8->release(object, 0);
}
