namespace std {
struct wstring {
    int unk0; int unk4; int unk8; int unkC; int unk10; int unk14; int unk18;
    wstring();
    ~wstring();
};
}

struct Stub {
    void ZeroDwords_4_8();
};

namespace TwoDimArrayCache {
class Entry {
public:
    Entry() { reinterpret_cast<Stub*>(this)->ZeroDwords_4_8(); }
    virtual ~Entry() {}
    virtual void Load() = 0;
    unsigned key;
    unsigned referenceCount;
};
}

namespace AppearanceCache {
struct Byte0 { unsigned char v; Byte0() : v(0) {} };
struct Int0 { int v; Int0() : v(0) {} };
struct Int100 { int v; Int100() : v(100) {} };
struct Flt2 { float x; float y; Flt2() : x(0.0f), y(0.0f) {} };

class AppearanceEntry : public TwoDimArrayCache::Entry {
public:
    AppearanceEntry();
    virtual ~AppearanceEntry();
    virtual void Load() {}
    std::wstring s0C;
    std::wstring s28;
    std::wstring s44;
    std::wstring s60;
    std::wstring s7C;
    Byte0 flag98;
    Int0 i9C;
    Int0 iA0;
    Int100 iA4;
    Flt2 fA8;
    Int0 iB0;
};
}

// FUNCTION: 0x0074A260
AppearanceCache::AppearanceEntry::AppearanceEntry() {
}
