// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslAlloc.h"

namespace FESL {
void __cdecl Free(void* p, unsigned int size);
}

namespace Fesl {

class FeslUnknown_00431810 {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual ~FeslUnknown_00431810();
    virtual void vf33() = 0;
    virtual void vf34();
    virtual void vf35();
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();

    static void operator delete(void* p, unsigned int size) {
        FESL::Free(p, size);
    }

    char pad04[0xA4];
};

class FeslUnknown_00431F10 : public FeslUnknown_00431810 {
public:
    FeslUnknown_00431F10();
    virtual ~FeslUnknown_00431F10() {}
    virtual void vf33();
    virtual void vf36();
    virtual void vf37();
    virtual void vf42();
    virtual void vf43();
};

// Scalar deleting destructor of FeslUnknown_00431F10 (vftable 0x00AE53F0, slot 32, size 0xA8).
// FUNCTION: 0x00434D60 Fesl::FeslUnknown_00431F10::`scalar deleting destructor'
FeslUnknown_00431F10::FeslUnknown_00431F10() {}

}
