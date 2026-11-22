// Parses a text/CSS style string with a TextStyleParserHandler and returns the parser's result.
#include "CSSHandler.h"  // verified class header (tools/adopt.py)
namespace GMemory { void __stdcall Free(void* ptr) throw(); }
template<class T> struct GArrayDataBase {
    T* Data;
    int Size;
    int Policy;
    void Clear() throw();
    ~GArrayDataBase() throw() { Clear(); }
};

template<class C> struct TextStyleParserHandler : CSSHandler<C> {
    void* owner;
    TextStyleParserHandler(void* o) : owner(o) {}
    virtual ~TextStyleParserHandler() throw() {}
    virtual void OnSelector(Token*, GArrayDataBase<GFxTextFormat*>*);
    virtual void OnEndRule(GArrayDataBase<GFxTextFormat*>*);
    virtual void OnDeclaration(Token*, GArrayDataBase<Token>*, GArrayDataBase<GFxTextFormat*>*);
};

struct GArrayBuf {
    void* ptr;
    int a;
    int b;
    GArrayBuf() : ptr(0), a(0), b(0) {}
    ~GArrayBuf() throw() {
        FUN_009A9BA0(0);
        if (ptr)
            GMemory::Free(ptr);
    }
    void FUN_009A9BA0(int x) throw();
};

struct StyleParser {
    int unk0, unk4, unk8, unkC, unk10, unk14;
    GArrayBuf buf;
    bool f0, f1;
    int spare0, spare1;
    StyleParser() : unk0(11), unk4(0), unk8(0), unkC(11), unk10(0), unk14(0), f0(false), f1(false) {}
    char FUN_009AAFA0(int a, int b, CSSHandler<char>* h, GArrayDataBase<GFxTextFormat*>* arr) throw();
};

namespace GMemory { void __stdcall Free(void* ptr) throw(); }

// FUNCTION: 0x009ABEF0
struct Owner { char FUN_009ABEF0(int a, int b); };
char Owner::FUN_009ABEF0(int a, int b)
{
    void* self = this;
    StyleParser p;
    GArrayDataBase<GFxTextFormat*> arr;
    arr.Data = 0; arr.Size = 0; arr.Policy = 0;
    TextStyleParserHandler<char> handler(self);
    char r = p.FUN_009AAFA0(a, b, &handler, &arr);
    return r;
}





