class LocString;
#include <windows.h>

namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AttrString;
namespace std {
struct wstring {
    wstring();
    __forceinline wstring(AttrString& attr, const wchar_t* rhs, wstring*& result);
    __forceinline wstring(const wstring& lhs, const LocString& rhs, wstring*& result);
    wstring(const wstring& source);
    wstring(const wchar_t* s);
    ~wstring();
    int hdr[3]; wchar_t buf[8];
};
wstring operator+(const wstring& left, const wchar_t* right);
wstring operator+(const wstring& left, const wstring& right);
}



namespace ECBase {
class ECString {
public:
    bool operator==(const ECString& other);
    bool operator==(const wchar_t* other);
    int pad[7];
    __forceinline ~ECString() { ((std::wstring*)this)->~wstring(); }
};
}

class LocString {
public:
    LocString(unsigned int stringId);
    void* GetText();
    int hdr[2]; ECBase::ECString text; int flags;
};



namespace SmartData {
template<class T,class L,class S,class N> class Attribute {
public:
    virtual void* FindMember(unsigned);
    virtual ~Attribute();
    virtual int HasMember(unsigned);
    virtual void AddMember(unsigned,void*);
    virtual void RemoveMember(unsigned);
    virtual unsigned char SetMemberName(void*,unsigned);
    virtual unsigned GetMemberId(void*);
    virtual void* GetMemberName(unsigned);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void SetValue(void* text);
    std::wstring* Get();
};
}

// Preserve the executable's calling convention for the free operators.
__forceinline std::wstring::wstring(AttrString& attr, const wchar_t* rhs, wstring*& result) {
    typedef wstring* (__thiscall *Proc)(const wstring&, wstring*, const wchar_t*);
    result = ((Proc)(wstring (*)(const wstring&, const wchar_t*))&std::operator+)(*(wstring*)attr.Get(), this, rhs);
}
__forceinline std::wstring::wstring(const wstring& lhs, const LocString& rhs, wstring*& result) {
    typedef wstring* (__thiscall *Proc)(const wstring&, wstring*, const wstring&);
    result = ((Proc)(wstring (*)(const wstring&, const wstring&))&std::operator+)(lhs, this, *(wstring*)((LocString&)rhs).GetText());
}
__forceinline const std::wstring& ConcatValue(const std::wstring&, std::wstring* const& result) { return *result; }

namespace Eclipse {
class GroupedInputMappings {
public:
    class GroupedInputs {
    public:
        bool IsKeyValid(unsigned int* id);
        void SetKey(unsigned int* id, int value);
        char pad[0x78]; AttrString field78;
    };
    std::wstring TakeKey(int* id);
    GroupedInputMappings::GroupedInputs* GetAction(std::wstring key);
    bool SetKey(const std::wstring& key, unsigned int* id, int value, bool flag);
    char pad0[0x94];
    AttrString attrString;
};
}

// FUNCTION: 0x00894CC0
bool Eclipse::GroupedInputMappings::SetKey(const std::wstring& key, unsigned int* id, int value, bool flag)
{
    const std::wstring* savedKey = &key;
    GroupedInputs* g = GetAction(key);
    if (g->IsKeyValid(id)) {
        std::wstring keyName = TakeKey((int*)id);
        g->SetKey(id, value);
        if (flag) {
            if (((ECBase::ECString&)keyName).operator==(L"") ||
                ((ECBase::ECString&)keyName).operator==(*(const ECBase::ECString*)savedKey)) {
                attrString.SetValue(LocString(0x5eab4).GetText());
            } else {
                GroupedInputs* g2 = GetAction(keyName);
                std::wstring* first;
                std::wstring* second;
                attrString.SetValue((void*)&ConcatValue(std::wstring(ConcatValue(std::wstring(g2->field78, L" ", first), first), LocString(0x5eab5), second), second));
            }
        }
        return true;
    }
    return false;
}


