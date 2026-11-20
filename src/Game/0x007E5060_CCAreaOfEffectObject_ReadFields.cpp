// Candidate for 0x007E5060 CCAreaOfEffectObject::ReadFields. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    int size;
    int cap;
    wstring();
    ~wstring();
    wstring FUN_004C3BC0();
};
}

namespace ECBase {
namespace ECString {
void Format(void* dest, unsigned short* format, ...);
}
};

class CResGFF {
public:
    int ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue);
    unsigned char ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue);
    float ReadFieldFLOAT(unsigned int* structHandle, char* label, int* success, float defaultValue);
    unsigned int ReadFieldDWORD(void* structRef, char* label, int* success, unsigned int defaultValue);
};

namespace Gff4 {
class BlockRef {
public:
    unsigned int GetRawDword(unsigned int fieldId, unsigned int* defaultValue);
    unsigned char GetUInt8(unsigned int fieldId, unsigned char* defaultValue);
    float GetFloat(unsigned int fieldId, float* defaultValue);
    bool HasField(unsigned int id);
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
    virtual void GetStringByRowId(int rowId, unsigned int column, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct CRules {
    int pad0;
    GdaStore* gdaStore;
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

namespace SmartData {
class Attribute {
public:
    int Get();
    char pad[0x74];
};
}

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
    virtual int ReadFields(void* a1, void* a2, void* a3);
    virtual void GetDebugString(void* outString);
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70(void* s);
};

class CCObject : public CGameObject {
public:
    SmartData::Attribute attr4;
    char pad0[0xb8 - 0x78];
    std::wstring tagText;
    char pad1[0x118 - 0xd4];
    unsigned int attachedToId;
    char pad2[0x440 - 0x11c];
    int ReadFields(CResGFF* gff, unsigned int* structHandle, unsigned int flags);
    int LoadFromStruct(void* gff4Struct);
    void SetTag(const std::wstring& tagWstring);
};

class CCAreaOfEffectObject : public CCObject {
public:
    char pad0[0x468 - 0x440];
    float radius;
    float width;
    float length;
    char pad1[0x483 - 0x474];
    unsigned char shape;
    char pad2[0x4a4 - 0x484];
    int stationary;
    char pad3[0x4ac - 0x4a8];
    unsigned int creatorId;
    unsigned int lastEntered;
    unsigned int lastLeft;
    unsigned int durationMs;
    unsigned char durationType;
    char pad5[0x4c0 - 0x4bd];
    int spellLevel;
    int placeAtOwnerPending;
    char pad6[0x4cc - 0x4c8];
    int areaEffectId;
    char pad7[0x4d4 - 0x4d0];
    int abilityId;
    bool heartbeatPending;
    char pad8[0x4dc - 0x4d9];
    unsigned int flags;
    void SetAreaEffectId(int areaEffectId);
    void SetShape(char shape, float a, float b);
    int ReadFields(void* gff3Struct, void* resGff, void* gff4Struct);
};

// FUNCTION: 0x007E5060
int CCAreaOfEffectObject::ReadFields(void* gff3Struct, void* resGff, void* gff4Struct)
{
    int local_74 = 0;
    unsigned char local_75;
    bool local_6d = false;
    float local_6c;
    float local_68;

    if (gff3Struct != 0) {
        CCObject::ReadFields((CResGFF*)gff3Struct, (unsigned int*)resGff, 2);
        CResGFF* gff = (CResGFF*)gff3Struct;
        unsigned int* h = (unsigned int*)resGff;
        int iVar6 = gff->ReadFieldINT(h, "AreaEffectId", &local_74, 0);
        this->areaEffectId = iVar6;
        this->SetAreaEffectId(iVar6);
        local_6d = true;
        local_75 = gff->ReadFieldBYTE(h, "Shape", &local_74, 0);
        iVar6 = gff->ReadFieldINT(h, "SpellLeve", &local_74, 0);
        this->spellLevel = iVar6;
        if (local_75 == 'S') {
            local_68 = gff->ReadFieldFLOAT(h, "Radius", &local_74, 0.0f);
            this->SetShape('S', local_68, 0.0f);
        }
        else if (local_75 == 'R') {
            local_68 = gff->ReadFieldFLOAT(h, "Length", &local_74, 0.0f);
            local_6c = gff->ReadFieldFLOAT(h, "Width", &local_74, 0.0f);
            this->SetShape('R', local_6c, local_68);
        }
        this->attachedToId = gff->ReadFieldDWORD(resGff, "LinkedToObject", &local_74, 0);
        this->creatorId = gff->ReadFieldDWORD(resGff, "CreatorId", &local_74, 0);
        this->lastEntered = gff->ReadFieldDWORD(resGff, "LastEntered", &local_74, 0);
        this->lastLeft = gff->ReadFieldDWORD(resGff, "LastLeft", &local_74, 0);
        this->durationMs = gff->ReadFieldDWORD(resGff, "Duration", &local_74, 0);
        this->durationType = gff->ReadFieldBYTE(h, "DurationType", &local_74, 0);
    }
    if (*(int*)gff4Struct != 0) {
        Gff4::BlockRef* g4 = (Gff4::BlockRef*)gff4Struct;
        local_74 = this->LoadFromStruct(gff4Struct);
        this->areaEffectId = g4->GetRawDword(0x40db, (unsigned int*)&this->areaEffectId);
        local_75 = this->shape;
        this->shape = g4->GetUInt8(0x40dc, &local_75);
        this->radius = g4->GetFloat(0x40dd, &this->radius);
        this->width = g4->GetFloat(0x40de, &this->width);
        this->length = g4->GetFloat(0x40df, &this->length);
        *(unsigned int*)&local_6c = this->creatorId;
        this->creatorId = g4->GetRawDword(0x40e0, (unsigned int*)&local_6c);
        *(unsigned int*)&local_6c = this->durationMs;
        this->durationMs = g4->GetRawDword(0x40e1, (unsigned int*)&local_6c);
        this->durationType = g4->GetUInt8(0x40e2, &this->durationType);
        local_75 = (unsigned char)this->placeAtOwnerPending;
        this->placeAtOwnerPending = g4->GetUInt8(0x40e3, &local_75);
        this->abilityId = g4->GetRawDword(0x416e, (unsigned int*)&this->abilityId);
        this->flags = g4->GetRawDword(0x416f, (unsigned int*)&this->abilityId);
        if (g4->HasField(0x4170)) {
            local_75 = (unsigned char)this->stationary;
            this->stationary = g4->GetUInt8(0x4170, &local_75);
        }
        switch ((char)this->shape) {
        case 'R':
            this->SetShape('R', this->width, this->length);
            break;
        case 'S':
            this->SetShape('S', this->radius, 0.0f);
            break;
        }
        this->heartbeatPending = false;
    }
    C2DASource* table = g_rules->gdaStore->FindTable(0x60);
    if (!local_6d && table != 0) {
        ((CGameObject*)this)->vf68();
        std::wstring a;
        table->GetStringByRowId(this->areaEffectId, 0xb49ca166, &a);
        this->SetTag(a.FUN_004C3BC0());
        SmartData::Attribute* attr = &this->attr4;
        int v = attr->Get();
        std::wstring* tag = &this->tagText;
        g_clientExoApp->GetModule()->SetNamedSlot(tag, v);
        std::wstring s;
        const wchar_t* p = ((unsigned int)tag->cap >= 8) ? tag->u.ptr : tag->u.buf;
        ECBase::ECString::Format(&s, (unsigned short*)L"(%u)%ls", attr->Get(), p);
        const wchar_t* q = ((unsigned int)s.cap >= 8) ? s.u.ptr : s.u.buf;
        ((CGameObject*)this)->vf70((void*)q);
        ((CGameObject*)this)->vf64();
    }
    return local_74;
}
