namespace std {
struct wstring {
    int unk0; int unk4; int unk8; int unkC; int unk10; int unk14; int unk18;
    wstring();
    ~wstring();
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual unsigned FindRow(unsigned key);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void GetStringByRowIndex(unsigned rowIndex, unsigned hash, void* out);
    virtual void GetFloatByRowIndex(unsigned rowIndex, unsigned hash, void* out);
    virtual void GetIntByRowIndex(unsigned rowIndex, unsigned hash, void* out);
    virtual void GetBoolByRowIndex(unsigned rowIndex, unsigned hash, void* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

namespace TwoDimArrayCache {
class Entry {
public:
    Entry() { }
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
    virtual void Load();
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

// FUNCTION: 0x00748370
void AppearanceCache::AppearanceEntry::Load() {
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    if (table != 0) {
        unsigned k = key;
        unsigned rowIndex = table->FindRow(k);
        table->GetStringByRowIndex(rowIndex, 0x500976ec, &s0C);
        table->GetStringByRowIndex(rowIndex, 0xde80b418, &s28);
        table->GetStringByRowIndex(rowIndex, 0x4375dac6, &s44);
        table->GetStringByRowIndex(rowIndex, 0xd56e6e09, &s60);
        table->GetStringByRowIndex(rowIndex, 0x367842f0, &s7C);
        table->GetBoolByRowIndex(rowIndex, 0xb0eac96b, &flag98);
        table->GetIntByRowIndex(rowIndex, 0x9274062d, &i9C);
        table->GetIntByRowIndex(rowIndex, 0x88d2a3e7, &iA0);
        table->GetIntByRowIndex(rowIndex, 0x744dfb70, &iA4);
        table->GetFloatByRowIndex(rowIndex, 0xd11fce15, &fA8);
        table->GetFloatByRowIndex(rowIndex, 0x9b8a2cbe, &fA8.y);
        table->GetIntByRowIndex(rowIndex, 0xb6d228cd, &iB0);
    }
}
