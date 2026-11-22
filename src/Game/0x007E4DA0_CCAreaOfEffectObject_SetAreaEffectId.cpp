#include "CRules.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"
#include "ECBase/ECString.h"

// Game string constructors with no corresponding public overload in ECString.h.
class AreaEffectText {
    void FUN_004C0D90();
    void FUN_004C4140(const char*);
public:
    char storage[sizeof(ECBase::ECString)];
    ECBase::ECString& value() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline AreaEffectText() { FUN_004C0D90(); }
    __forceinline AreaEffectText(const char* s) { FUN_004C4140(s); }
    ~AreaEffectText();
    AreaEffectText FUN_004C3BC0();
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

class CCObject : public CGameObject {
public:
    void SetTag(const std::wstring& tagWstring);
};

class CCAreaOfEffectObject : public CCObject {
public:
    char pad0[0xb8 - sizeof(CCObject)];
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
    AreaEffectText rowName;
    table->GetStringByRowId(this->areaEffectId, 0x4de70e62, &rowName);
    bool isS;
    {
        AreaEffectText c("C");
        isS = ((ECBase::ECString*)&rowName)->operator==(*(ECBase::ECString*)&c);
    }
    if (isS) {
        float v;
        table->GetFloatByRowId(this->areaEffectId, 0xae283c02, &v);
        this->SetShape('S', v, 0.0f);
    } else {
        bool isR;
        { AreaEffectText r("R");
        isR = ((ECBase::ECString*)&rowName)->operator==(*(ECBase::ECString*)&r); }
        if (isR) {
            float fa;
            float fb;
            table->GetFloatByRowId(this->areaEffectId, 0xe2a7d62f, &fa);
            table->GetFloatByRowId(this->areaEffectId, 0xf8aa73dd, &fb);
            this->SetShape('R', fa, fb);
        }
    }
    AreaEffectText tagStr;
    table->GetStringByRowId(this->areaEffectId, 0xb49ca166, &tagStr);
    this->SetTag(tagStr.FUN_004C3BC0().value());
    typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectIdAttribute;
    ObjectIdAttribute* attr = (ObjectIdAttribute*)((char*)this + 4);
    int b = attr->Get();
    std::wstring* tagTextPtr = &this->tagText;
    g_clientExoApp->GetModule()->SetNamedSlot(tagTextPtr, b);
    AreaEffectText text;
    const wchar_t* p = (tagTextPtr->_Myres >= 8) ? *(wchar_t**)tagTextPtr->buffer : tagTextPtr->buffer;
    ECBase::ECString::Format(&text, (unsigned short*)L"(%u)%ls", attr->Get(), p);
    const wchar_t* q = (text.value()._Myres >= 8) ? *(wchar_t**)text.value().buffer : text.value().buffer;
    typedef void (__thiscall *SetText)(CGameObject*, const wchar_t*);
    ((SetText)(*(void***)this)[0x70 / 4])(this, q);
    this->vf64();
}
