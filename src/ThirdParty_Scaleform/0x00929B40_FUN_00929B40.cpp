#include <new>
struct GASTextFieldObject {
    int pad0;
    unsigned int unk4;
    unsigned int unk8;
    GASTextFieldObject(int) throw();
};
struct GASTextFieldCtorFunction {
    GASTextFieldObject* vfunction13(int);
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
// FUNCTION: 0x00929B40
GASTextFieldObject* GASTextFieldCtorFunction::vfunction13(int arg) {
    GASTextFieldObject* p = (GASTextFieldObject*)GMemory::Alloc(0x3c);
    if (p) {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASTextFieldObject(arg);
    }
    return 0;
}

