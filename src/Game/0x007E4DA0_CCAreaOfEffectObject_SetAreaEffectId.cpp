namespace std {
class wstring {
public:
    int pad0;
    wchar_t buf[8];
    int size;
    unsigned int cap;
    wstring();
    wstring(const char* text);
    ~wstring();
    wstring FUN_004C3BC0();
};
}

namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    static void Format(std::wstring* dest, unsigned short* format, ...);
};
}

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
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
    virtual void vf1C();
    virtual void GetStringByRowId(int rowId, unsigned int hash, std::wstring* out);
    virtual void GetFloatByRowId(int rowId, unsigned int hash, float* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int pad0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

class CCModule {
public:
    void SetNamedSlot(void* a, int b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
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
    virtual void* GetItemContainer();
    virtual void vf38();
    virtual void* AsEffectsHolder();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SaveToStruct(void* saveBlock);
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual bool ReadFields(void* a1, void* a2, void* a3);
    virtual void GetDebugString(void* outString);
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70(const wchar_t* text);
};

class CCObject : public CGameObject {
public:
    void SetTag(const std::wstring& tagWstring);
};

class CCAreaOfEffectObject : public CCObject {
public:
    char pad0[0xb8 - 4];
    std::wstring tagText;
    char pad1[0x4cc - 0xd4];
    int areaEffectId;
    void SetShape(char shape, float a, float b);
    void SetAreaEffectId(int areaEffectId);
};

// FUNCTION: 0x007E4DA0
void CCAreaOfEffectObject::SetAreaEffectId(int areaEffectId)
{
    this->vf68();
    this->areaEffectId = areaEffectId;
    C2DASource* table = g_rules->gdaStore->FindTable(0x60);
    std::wstring rowName;
    table->GetStringByRowId(this->areaEffectId, 0x4de70e62, &rowName);
    bool isS;
    {
        std::wstring c("C");
        isS = ((ECBase::ECString*)&rowName)->operator==(*(ECBase::ECString*)&c);
    }
    if (isS) {
        float v;
        table->GetFloatByRowId(this->areaEffectId, 0xae283c02, &v);
        this->SetShape('S', v, 0.0f);
    } else {
        bool isR;
        { std::wstring r("R");
        isR = ((ECBase::ECString*)&rowName)->operator==(*(ECBase::ECString*)&r); }
        if (isR) {
            float fa;
            float fb;
            table->GetFloatByRowId(this->areaEffectId, 0xe2a7d62f, &fa);
            table->GetFloatByRowId(this->areaEffectId, 0xf8aa73dd, &fb);
            this->SetShape('R', fa, fb);
        }
    }
    std::wstring tagStr;
    table->GetStringByRowId(this->areaEffectId, 0xb49ca166, &tagStr);
    this->SetTag(tagStr.FUN_004C3BC0());
    SmartData::Attribute* attr = (SmartData::Attribute*)((char*)this + 4);
    int b = attr->Get();
    std::wstring* tagTextPtr = &this->tagText;
    g_clientExoApp->GetModule()->SetNamedSlot(tagTextPtr, b);
    std::wstring text;
    const wchar_t* p = (tagTextPtr->cap >= 8) ? *(wchar_t**)tagTextPtr->buf : tagTextPtr->buf;
    ECBase::ECString::Format(&text, (unsigned short*)L"(%u)%ls", attr->Get(), p);
    const wchar_t* q = (text.cap >= 8) ? *(wchar_t**)text.buf : text.buf;
    this->vf70(q);
    this->vf64();
}
