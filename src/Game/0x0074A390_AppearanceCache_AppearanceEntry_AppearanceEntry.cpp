namespace std {
struct wstring {
    int unk0; int unk4; int unk8; int unkC; int unk10; int unk14; int unk18;
    ~wstring();
};
}

namespace TwoDimArrayCache {
class Entry {
public:
    virtual ~Entry() {}
    virtual void Load() = 0;
    unsigned key;
    unsigned referenceCount;
};
}

namespace AppearanceCache {
class __declspec(novtable) AppearanceEntry : public TwoDimArrayCache::Entry {
public:
    virtual ~AppearanceEntry();
    virtual void Load() {}
    std::wstring s0C;
    std::wstring s28;
    std::wstring s44;
    std::wstring s60;
    std::wstring s7C;
};
}

// FUNCTION: 0x0074A390
AppearanceCache::AppearanceEntry::~AppearanceEntry() {
}
