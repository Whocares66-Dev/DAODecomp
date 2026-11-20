// Parses a style string with a TextStyleParserHandler; returns the parse result.
struct GArrayDataBase { int a, b, c; GArrayDataBase() : a(0), b(0), c(0) {} void Clear() throw(); };

struct CSSHandler {
    virtual ~CSSHandler() { arr.Clear(); }
    virtual void OnRule(int) = 0;
    void* owner;
    GArrayDataBase arr;
};
struct TextStyleParserHandler : CSSHandler {
    virtual void OnRule(int) {}
};

struct BufHolder {
    void* p;
    BufHolder() : p(0) {}
    void FUN_009A9BA0(int n) throw();
};

struct StyleParseState {
    int a, b, c, d, e, f;
    BufHolder buf;
    int g, h;
    bool i, j;
    int pad[2];
    StyleParseState() : a(0xb), b(0), c(0), d(0xb), e(0), f(0), g(0), h(0), i(false), j(false) {}
    bool FUN_009AB2F0(int p1, int p2, CSSHandler* h, GArrayDataBase* arr) throw();
};

namespace GMemory { void __stdcall Free(void* ptr) throw(); }

struct Holder { bool Run(int p1, int p2); };

// FUNCTION: 0x009ABFA0
bool Holder::Run(int p1, int p2)
{
    StyleParseState st;
    bool r;
    {
        TextStyleParserHandler h;
        h.owner = this;
        r = st.FUN_009AB2F0(p1, p2, &h, &h.arr);
    }
    st.buf.FUN_009A9BA0(0);
    if (st.buf.p) GMemory::Free(st.buf.p);
    return r;
}
