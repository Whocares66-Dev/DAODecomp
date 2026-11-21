#pragma once

namespace std {
struct wstring {
    int unk0; int unk4; int unk8; int unkC; int unk10; int unk14; int unk18;
    wstring();
    ~wstring();

};
}

namespace AppearanceCache {
struct Byte0 { unsigned char v; Byte0() : v(0) {} };
}

namespace AppearanceCache {
struct Int0 { int v; Int0() : v(0) {} };
}

namespace AppearanceCache {
struct Int100 { int v; Int100() : v(100) {} };
}

namespace AppearanceCache {
struct Flt2 { float x; float y; Flt2() : x(0.0f), y(0.0f) {} };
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
class AppearanceEntry : public TwoDimArrayCache::Entry {
public:
    virtual ~AppearanceEntry();  // slot 0, 0x0074A420
    virtual void Load();
    AppearanceEntry();
    std::wstring s0C;  // +0xC own, 3 files
    std::wstring s28;  // +0x28 own, 3 files
    std::wstring s44;  // +0x44 own, 3 files
    std::wstring s60;  // +0x60 own, 3 files
    std::wstring s7C;  // +0x7C own, 3 files
    Byte0 flag98;  // +0x98 own, 2 files [width from tsv]
    Int0 i9C;  // +0x9C own, 2 files [width from tsv]
    Int0 iA0;  // +0xA0 own, 2 files [width from tsv]
    Int100 iA4;  // +0xA4 own, 2 files [width from tsv]
    Flt2 fA8;  // +0xA8 own, 2 files [width from tsv]
    Int0 iB0;  // +0xB0 own, 2 files [width from tsv]
};
}



