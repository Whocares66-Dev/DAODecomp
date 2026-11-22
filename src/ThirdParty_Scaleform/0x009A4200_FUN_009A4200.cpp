#include <new>
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)
namespace GMemory { void* __stdcall Alloc(unsigned); }

struct GASStringContext { GASGlobalContext* global; };
struct Object;
struct RefOps { void* add; void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; RefOps* unk8; };
struct GASArrayObject : Object { GASArrayObject(GASStringContext*) throw(); };
struct GASValue {
    unsigned int type; int data[3];
    GASValue* FUN_00982B90(Object*);
    void FUN_00983360();
};
struct Interface {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(GASStringContext*, void*, GASValue*, bool*);
};
// Creates an array and passes it to the supplied interface.
// FUNCTION: 0x009A4200
bool FUN_009A4200(GASStringContext* context, Interface* target) {
    if (!target) return false;
    void* mem = GMemory::Alloc(0x48);
    GASArrayObject* array;
    if (mem) {
        array = (GASArrayObject*)mem;
        array->unk4 = 0x56471e89;
        array->unk8 = (RefOps*)0x9fe1234a;
        array = new (array) GASArrayObject(context);
    } else array = 0;
    bool flag = true;
    void* global = (char*)context->global + 0x12c;
    GASValue value;
    target->f30(context, global, value.FUN_00982B90(array), &flag);
    if ((unsigned char)value.type >= 5) value.FUN_00983360();
    if (array) array->unk8->release(array, 0);
    return true;
}






