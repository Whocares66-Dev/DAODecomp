// Candidate for 0x007528D0 CCPlaceable::FinishLoad. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad0;
    wchar_t buf[8];
    int size;
    unsigned int capacity;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
    int Size() const { return size; }
    const wchar_t* c_str() const { const wchar_t* p = *(const wchar_t**)&buf; if (capacity < 8) p = buf; return p; }
};
}

namespace ECBase { class ECString { public: std::wstring text; ECString(const wchar_t* s) : text(s) {} }; }
class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void GetFloatByRowId(unsigned int row, unsigned int col, float* out);
};

class C2DASource;
class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
};
extern CRules* g_rules;

class CCModule {
public:
    int SetNamedSlot(void* a, int b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    void AddInteractiveEffect();
    void RemoveInteractiveEffect();
};

namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
    void* Get();
    void* GetAddress_0xC();
    int unk[0xc];
};
}

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual unsigned char IsActive();
};

class CCPlaceable {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60();
    virtual void NoOp();                       // slot 25 (0x64)
    virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual void vf74();
    virtual void vf78(); virtual void vf7C(); virtual void vf80(); virtual void vf84();
    virtual void vf88(); virtual void vf8C(); virtual void vf90();
    virtual bool ShouldShowInteractiveEffect(); // slot 37 (0x94)
    virtual void vf98(); virtual void vf9C(); virtual void vfA0(); virtual void vfA4();
    virtual void vfA8(); virtual void vfAC(); virtual void vfB0(); virtual void vfB4();
    virtual void vfB8(); virtual void vfBC(); virtual void vfC0(); virtual void vfC4();
    virtual void vfC8(); virtual void vfCC(); virtual void vfD0(); virtual void vfD4();
    virtual void vfD8(); virtual void vfDC(); virtual void vfE0(); virtual void vfE4();
    virtual void vfE8(); virtual void vfEC(); virtual void vfF0(); virtual void vfF4();
    virtual void vfF8(); virtual void vfFC(); virtual void vf100(); virtual void vf104();
    virtual void vf108(); virtual void vf10C(); virtual void vf110(); virtual void vf114();
    virtual void vf118(); virtual void vf11C(); virtual void vf120(); virtual void vf124();
    virtual void vf128(); virtual void vf12C(); virtual void vf130(); virtual void vf134();
    virtual void vf138(); virtual void vf13C();
    virtual void SetActive(unsigned char active);       // slot 80 (0x140)

    SmartData::Attribute attr4;
    char pad1[0x70 - 0x38];
    SEffectsHolder effects;
    char pad2[0xb8 - 0x74];
    int slotB8[7];
    SmartData::Attribute field0D4;
    char pad3[0x454 - 0x108];
    SmartData::Attribute placeableName;
    char pad4[0x4f0 - 0x488];
    unsigned short appearance;
    char pad5[0x600 - 0x4f2];
    int isBodyBag;
    char pad6[0x658 - 0x604];
    unsigned short state;
    char pad7[0x664 - 0x65a];
    unsigned int lootableObjectId;
    char pad8[0x674 - 0x668];
    float occlusionFactor;
    char pad9[0x6c8 - 0x678];
    float height;
    char pad10[0x6d4 - 0x6cc];
    unsigned char loadFinished;

    unsigned int GetLootableObjectId() const { return lootableObjectId; }
    unsigned short GetAppearance() const { return appearance; }
    void RefreshActionLabels(bool enabled);
    void GetBodyBagModelName(void* out, void* creature);
    int LoadModel(const ECBase::ECString& name, unsigned int param_2);
    void ForScript_SetPlaceableState(unsigned int state, int flag);
    float GetModelTopHeight();
    void FinishLoad(unsigned int param_1);
};

// FUNCTION: 0x007528D0
void CCPlaceable::FinishLoad(unsigned int param_1)
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x5d);
    if (table != 0) {
        table->GetFloatByRowId(GetAppearance(), 0x913e3094, &occlusionFactor);
    }
    unsigned char* src = (unsigned char*)field0D4.GetAddress_0xC();
    unsigned char* dst = (unsigned char*)placeableName.GetAddress_0xC();
    dst[0] = src[0];
    *(int*)(dst + 4) = *(int*)(src + 4);
    *(std::wstring*)(dst + 8) = *(std::wstring*)(src + 8);
    dst[0x24] = src[0x24];
    dst[0x25] = src[0x25];
    dst[0x26] = src[0x26];
    placeableName.NotifyObservers();
    RefreshActionLabels(true);
    int v = (int)attr4.Get();
    g_clientExoApp->GetModule()->SetNamedSlot(&slotB8, v);
    bool cStack49 = false;
    if (isBodyBag == 0) {
        std::wstring s34;
        if (GetLootableObjectId() != 0xffffffff) {
            GetBodyBagModelName(&s34, 0);
        } else {
            g_rules->GetString(0x5d, GetAppearance(), 0xfd8403d5, &s34);
        }
        if (s34.Size() != 0) {
            if (LoadModel(ECBase::ECString(s34.c_str()), param_1) == 0) {} else cStack49 = true;
        }
    }
    if (!cStack49) {
        ForScript_SetPlaceableState(state, 1);
        SetActive(effects.IsActive());
        height = GetModelTopHeight();
        loadFinished = 1;
    }
    if (ShouldShowInteractiveEffect()) {
        ((CCObject*)this)->AddInteractiveEffect();
    } else {
        ((CCObject*)this)->RemoveInteractiveEffect();
    }
    NoOp();
}






