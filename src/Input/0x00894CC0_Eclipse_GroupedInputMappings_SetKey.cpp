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
    ECBase::ECString* Get();
};
}

// Construct the concatenation directly into temporary string storage, preserving
// the executable's hidden-result calling convention.
class ConcatString {
public:
    char storage[sizeof(ECBase::ECString)];
    __forceinline ConcatString(AttrString& attr, const wchar_t* rhs, ECBase::ECString*& result) {
        typedef ECBase::ECString* (__thiscall *Proc)(const ECBase::ECString&, ECBase::ECString*, const wchar_t*);
        result = ((Proc)(ECBase::PoolString (*)(const ECBase::PoolString&, const wchar_t*))&std::operator+)(*attr.Get(), (ECBase::ECString*)storage, rhs);
    }
    __forceinline ConcatString(const ECBase::ECString& lhs, const LocString& rhs, ECBase::ECString*& result) {
        typedef ECBase::ECString* (__thiscall *Proc)(const ECBase::ECString&, ECBase::ECString*, const ECBase::ECString&);
        result = ((Proc)(ECBase::PoolString (*)(const ECBase::PoolString&, const ECBase::PoolString&))&std::operator+)(lhs, (ECBase::ECString*)storage, *(ECBase::ECString*)((LocString&)rhs).GetText());
    }
    __forceinline ~ConcatString() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
};
__forceinline const ECBase::ECString& ConcatValue(const ConcatString&, ECBase::ECString* const& result) { return *result; }

namespace Eclipse {
class GroupedInputMappings {
public:
    class GroupedInputs {
    public:
        bool IsKeyValid(unsigned int* id);
        void SetKey(unsigned int* id, int value);
        char pad[0x78]; AttrString field78;
    };
    ECBase::ECString TakeKey(int* id);
    GroupedInputMappings::GroupedInputs* GetAction(ECBase::ECString key);
    bool SetKey(const ECBase::ECString& key, unsigned int* id, int value, bool flag);
    char pad0[0x94];
    AttrString attrString;
};
}

// FUNCTION: 0x00894CC0
bool Eclipse::GroupedInputMappings::SetKey(const ECBase::ECString& key, unsigned int* id, int value, bool flag)
{
    const ECBase::ECString* savedKey = &key;
    GroupedInputs* g = GetAction(key);
    if (g->IsKeyValid(id)) {
        ECBase::ECString keyName = TakeKey((int*)id);
        g->SetKey(id, value);
        if (flag) {
            if (keyName.operator==(L"") ||
                keyName.operator==(*savedKey)) {
                attrString.SetValue(LocString(0x5eab4).GetText());
            } else {
                GroupedInputs* g2 = GetAction(keyName);
                ECBase::ECString* first;
                ECBase::ECString* second;
                attrString.SetValue((void*)&ConcatValue(ConcatString(ConcatValue(ConcatString(g2->field78, L" ", first), first), LocString(0x5eab5), second), second));
            }
        }
        return true;
    }
    return false;
}


