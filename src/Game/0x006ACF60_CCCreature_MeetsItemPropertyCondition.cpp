// Candidate for 0x006ACF60 CCCreature::MeetsItemPropertyCondition.

namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t buf[8]; wchar_t* ptr; } bx;
    unsigned int size;
    unsigned int res;
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    const wchar_t* c_str() const { return res >= 8 ? bx.ptr : bx.buf; }
};
}



namespace ECBase {
// ECString carries a std::wstring at offset zero; leave its storage opaque here.
class ECString {
public:
    int storage[7];
    __forceinline ECString(const wchar_t* s) { ((std::wstring*)this)->std::wstring::wstring(s); }
    __forceinline ~ECString() { ((std::wstring*)this)->std::wstring::~wstring(); }
    __forceinline operator const std::wstring&() const { return *(const std::wstring*)this; }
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
    virtual void GetString(int row, unsigned int column, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};
extern CRules* g_rules;

namespace SmartData {
class Attribute {
public:
    char pad0[0x10];
    int Get();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    SmartData::Attribute* GetAt(unsigned int index);
};
}

class AttrHolder680 {
public:
    ECBase::ECDynArray<SmartData::Attribute>* GetAddress_0xC();
};

class CDataArrays {
public:
    virtual ~CDataArrays();
    int unk4[7];
    void SetObject(unsigned int index, unsigned int value);
    void SetInteger(unsigned int index, int value);
};
class CScriptEvent : public CDataArrays {
public:
    CScriptEvent();
    int type;
    unsigned int creator;
    unsigned int target;
    int pad2C[9];
};
class CCObject {
public:
    int unk0;
    SmartData::Attribute field4;
    void DeliverEventScript(CScriptEvent** ev, const std::wstring& name);
};
class CCItem : public CCObject {
public:
    char pad14[0x680-0x14];
    AttrHolder680 attrs680;
};
class CCCreature : public CCObject {
public:
    char pad14[0xC70-0x14];
    int itemConditionResult;
    bool MeetsItemPropertyCondition(CCItem* item, volatile unsigned int propertyIndex);
};

// FUNCTION: 0x006ACF60
bool CCCreature::MeetsItemPropertyCondition(CCItem* item, volatile unsigned int propertyIndex)
{
    CCItem* obj = item;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6b);
    if (table != 0)
    {
        ECBase::ECDynArray<SmartData::Attribute>* arr = obj->attrs680.GetAddress_0xC();
        if (arr->first) {
        unsigned int count = (unsigned int)(arr->last - arr->first);
        unsigned int index = propertyIndex;
        if (index < count)
        {
            itemConditionResult = 0;
            std::wstring name;
            table->GetString(arr->GetAt(index)->Get(), 0x75784cde, &name);
            int ctl = field4.Get();
            CScriptEvent* ev = new CScriptEvent();
            ev->type = 0x46;
            ev->creator = ctl;
            ev->SetObject(0, obj->field4.Get());
            ev->SetObject(1, ctl);
            ev->SetInteger(0, arr->GetAt(index)->Get());
            { const ECBase::ECString script(name.c_str()); DeliverEventScript(&ev, script); }
            return itemConditionResult == 1;
        }
    }
    }
    return false;
}
