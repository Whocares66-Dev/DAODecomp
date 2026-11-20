#include <new>
struct GASAsBroadcaster { int pad0; unsigned int unk4; unsigned int unk8; GASAsBroadcaster(int arg) throw(); };
struct GASAsBroadcasterCtorFunction {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30();
    virtual GASAsBroadcaster* vfunction13(int arg);
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
// FUNCTION: 0x009A4CD0
GASAsBroadcaster* GASAsBroadcasterCtorFunction::vfunction13(int arg) {
    GASAsBroadcaster* p = (GASAsBroadcaster*)GMemory::Alloc(0x3c);
    if (p != 0) {
        p->unk4 = 0x56471e89;
        p->unk8 = 0x9fe1234a;
        return new (p) GASAsBroadcaster(arg);
    }
    return 0;
}
