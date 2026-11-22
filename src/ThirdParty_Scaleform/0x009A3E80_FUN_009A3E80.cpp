// Candidate for 0x009A3E80 FUN_009A3E80. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GMemory { public: static void __stdcall Free(void*); };
struct State;
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
void __fastcall FUN_00980BF0(State* state);

// Scaleform: GFxTextParagraphFormat, base at offset 0 of the GAS prototype.
class GFxTextParagraphFormat {
public:
    virtual ~GFxTextParagraphFormat();
    int pad[3];
};

class GASTextFormatObject : public GFxTextParagraphFormat, public GASObjectInterface {
public:
    virtual ~GASTextFormatObject() throw();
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
    char unk18[0x70];
};


// Buffer at +0xA0: data pointer at +0, one method (ret 4).
struct GASBuffer {
    void* data;
    void FUN_00924580(int);
};

template<class A, class B> class GASPrototype : public A {
public:
    virtual ~GASPrototype() throw();
    char unk88[0xc];
    char unk94[0xc];
    GASBuffer* unkA0;
};

// FUNCTION: 0x009A3E80 GASPrototype<GASTextFormatObject,GASEnvironment>::~GASPrototype
template<class A, class B> GASPrototype<A,B>::~GASPrototype() throw() {
    GASBuffer* buf = this->unkA0;
    if (buf != 0) {
        buf->FUN_00924580(0);
        if (buf->data != 0) {
            GMemory::Free(buf->data);
        }
        GMemory::Free(buf);
    }
    FUN_00980BF0((State*)this->unk94);
    FUN_00980BF0((State*)this->unk88);
}

template GASPrototype<GASTextFormatObject,GASEnvironment>::~GASPrototype();
