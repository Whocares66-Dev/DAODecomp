#include <xstring>
#pragma push_macro("throw")
// Preserve the executable's opaque, potentially throwing string destructor.
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#pragma inline_depth(0)
#pragma strict_gs_check(on)
class LocString;
#include <windows.h>

namespace ECBase { class ECString; }
namespace SmartData {
class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> AttrString;
class LocString {
public:
    LocString(unsigned int stringId);
    __forceinline ~LocString() {}
    void* GetText();
    int hdr[2]; std::wstring text; int flags;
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

// Construct the concatenation directly into temporary string storage, preserving
// the executable's hidden-result calling convention.
namespace std {
wstring operator+(const wstring& left, const wchar_t* right);
wstring operator+(const wstring& left, const wstring& right);
}
class ConcatString {
public:
    char storage[sizeof(std::wstring)];
    __forceinline ConcatString(AttrString& attr, const wchar_t* rhs, std::wstring*& result) {
        typedef std::wstring* (__thiscall *Proc)(const std::wstring&, std::wstring*, const wchar_t*);
        result = ((Proc)(std::wstring (*)(const std::wstring&, const wchar_t*))&std::operator+)(*attr.Get(), (std::wstring*)storage, rhs);
    }
    __forceinline ConcatString(const std::wstring& lhs, const LocString& rhs, std::wstring*& result) {
        typedef std::wstring* (__thiscall *Proc)(const std::wstring&, std::wstring*, const std::wstring&);
        result = ((Proc)(std::wstring (*)(const std::wstring&, const std::wstring&))&std::operator+)(lhs, (std::wstring*)storage, *(std::wstring*)((LocString&)rhs).GetText());
    }
    __forceinline ~ConcatString() { ((std::wstring*)storage)->std::wstring::~basic_string(); }
};
__forceinline const std::wstring& ConcatValue(const ConcatString&, std::wstring* const& result) { return *result; }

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
                attrString.SetValue((void*)&ConcatValue(ConcatString(ConcatValue(ConcatString(g2->field78, L" ", first), first), LocString(0x5eab5), second), second));
            }
        }
        return true;
    }
    return false;
}


