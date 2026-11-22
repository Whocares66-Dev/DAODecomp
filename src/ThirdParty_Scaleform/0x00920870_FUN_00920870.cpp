#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
// The view header carries a layout-only definition of the reference-count base.
#define GRefCountBaseImpl GFxTextDocViewRefCountBaseImpl
#include "GFxTextDocView.h"  // verified class header (tools/adopt.py)
#undef GRefCountBaseImpl

class DocumentListener : public GRefCountBaseImpl {
public:
    DocumentListener() throw() : unk10(14) {}
    unsigned char unk10;
};
class GFxEditTextCharacter {
public:
    class TextDocumentListener : public DocumentListener {
    public:
        TextDocumentListener() throw();
        virtual ~TextDocumentListener() throw();
    };
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
    virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
    virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15();
    virtual void* f16();
};
// Initializes the listener and copies a flag from the enclosing character's resource.
// FUNCTION: 0x00920870
GFxEditTextCharacter::TextDocumentListener::TextDocumentListener() throw() {

    GFxEditTextCharacter* owner = (GFxEditTextCharacter*)((char*)this - 0xd4);
    char* p = (char*)owner->f16() + 0x10;
    void* obj = (*(void* (__thiscall **)(void*, int))(*(int*)p + 0xc))(p, 3);
    if (obj) {
        unsigned flags = (*(unsigned (__thiscall **)(void*))(*(int*)obj + 4))(obj);
        unsigned char bit = (unsigned char)((flags >> 3) & 1);
        if (bit) unk10 |= 1;
        (*(void (__fastcall **)(void*, int))(*(int*)((char*)obj + 8) + 4))(obj, 0);
    }
}


