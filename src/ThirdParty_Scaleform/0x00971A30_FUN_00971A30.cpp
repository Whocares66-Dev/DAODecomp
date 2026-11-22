#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxLogBase.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
namespace GMemory { void __stdcall Free(void*); }


class GFxCharacter : public GRefCountBaseImpl, public GFxLogBase<GFxCharacter> { public: int pad[22]; virtual ~GFxCharacter() throw(); };
class GFxASCharacter : public GFxCharacter, public GASObjectInterface { public: int pad[10]; virtual ~GFxASCharacter() throw(); };
class GFxButtonCharacter : public GFxASCharacter {
public:
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
    void* unk9C;
    void* unkA0;
    int padA4[5];
    int* unkB8;
    void FUN_00951840(int);
   
    virtual ~GFxButtonCharacter() throw();
};
// Releases the button character's allocated data and associated objects.
// FUNCTION: 0x00971A30
GFxButtonCharacter::~GFxButtonCharacter() throw() {
    GMemory::Free(unk9C);
    if (unkB8) {
        int* q = unkB8;
        ((void (__fastcall *)(int*, int))(*(void***)(q + 2))[1])(q, 0);
    }
    GFxButtonCharacter* a = (GFxButtonCharacter*)&unkA0;
    a->FUN_00951840(0);
    if (unkA0) GMemory::Free(unkA0);
}
