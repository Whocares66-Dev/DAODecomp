namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class LocString {
public:
    int unk0;
    unsigned stringId;
    LocString* AssignText(const std::wstring& text);
};

class Stub {
public:
    void* GetAddress_0xC();
};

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
    virtual void vf24();
    virtual bool GetIntByRowId(int rowId, unsigned int key, int* out);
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

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class TlkString;
template <class T, class Lookup = NoMemberLookup, class Storage = InternalStorage, class Notification = ObserverNotification>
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
    virtual void Set(T value);
    __forceinline void SetValue(T v) { Set(v); }
    int unk[3];
};

template<>
class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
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
    int unk[(0x34 - 4) / 4];
};
}

class CCCreatureStats {
public:
    char pad0[0xb0];
    SmartData::Attribute<int> race;
    SmartData::Attribute<SmartData::TlkString> raceName;
    void SetRacialType(int race);
};

// FUNCTION: 0x00719EB0
void CCCreatureStats::SetRacialType(int race)
{
    this->race.Set(race);
    C2DASource* table = g_rules->gdaStore->FindTable(5);
    if (table != 0)
    {
        int nameId;
        if (table->GetIntByRowId(race, 0xb22d0123, &nameId))
        {
            LocString* p = (LocString*)((Stub*)&raceName)->GetAddress_0xC();
            p->stringId = nameId;
            raceName.NotifyObservers();
        }
        else
        {
            {
            std::wstring s(L"Failed race name lookup!");
            ((LocString*)((Stub*)&raceName)->GetAddress_0xC())->AssignText(s);
            }
            raceName.NotifyObservers();
        }

    }
}
