// Candidate for 0x009A3E80 FUN_009A3E80. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct State;
namespace GMemory { void __stdcall Free(void* ptr); }
void __fastcall FUN_00980BF0(State* state);

// Scaleform: GFxTextParagraphFormat, base at offset 0 of the GAS prototype.
class GFxTextParagraphFormat {
public:
    virtual ~GFxTextParagraphFormat();
    int pad[3];
};

class GASTextFormatObject : public GFxTextParagraphFormat {
};

class GASEnvironment {
public:
    virtual void vf1();
};

// Buffer at +0xA0: data pointer at +0, one method (ret 4).
struct GASBuffer {
    void* data;
    void FUN_00924580(int);
};

template<class A, class B> class GASPrototype : public A, public B {
public:
    virtual ~GASPrototype() throw();
    char unk14[0x74];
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
