#pragma once
#include <hash_map>
namespace ECBase
{
class ECString;
}
namespace Messages
{
class Observable;
}
namespace SmartData
{
class MemberIteratorImpl;

class IAttribute
{
  public:
    virtual void *FindMember(unsigned int token) = 0;
    virtual ~IAttribute()
    {
    }
    virtual bool HasMember(unsigned int id) = 0;
    virtual void AddMember(unsigned int key, SmartData::IAttribute *value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual void SetMemberName(const ECBase::ECString *name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(const ECBase::ECString *name) = 0;
    virtual ECBase::ECString *GetMemberName(unsigned int key) = 0;
    virtual bool vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(const ECBase::ECString *text) = 0;
    virtual ECBase::ECString *GetTextInto(ECBase::ECString *outText) = 0;
    virtual ECBase::ECString GetText() = 0;
    virtual double GetNumber() = 0;
    virtual const int *GetTypeTag() = 0;
    virtual bool SetFromAttribute(SmartData::IAttribute *other) = 0;
    virtual int GetMemberCount()
    {
        return 0;
    }
    virtual MemberIteratorImpl *CreateMemberIterator()
    {
        return 0;
    }
    virtual Messages::Observable *GetObservable()
    {
        return 0;
    }
    virtual void *GetOwner()
    {
        return 0;
    }
    virtual void RefreshData()
    {
    }
    // Non-virtual tail-call thunk to vftable slot 0 (0x006796E0: mov eax,[ecx]; mov eax,[eax]; jmp eax),
    // defined in IAttribute.cpp: every caller calls it out of line.
    void *CallVirtualSlot0(unsigned int token);
    bool HasMemberByName(const ECBase::ECString &name)
    {
        return HasMember(GetMemberId(&name));
    }
    // A member by name: GetMemberId (slot 6), then FindMember through the slot-0
    // thunk 0x006796E0 (inline in CClientOptions::ApplyChangedOptions
    // 0x005E1370, +0xD3..+0xEA, on a tab's IAttribute base).
    IAttribute *FindMemberByName(const ECBase::ECString &name)
    {
        return static_cast<IAttribute *>(CallVirtualSlot0(GetMemberId(&name)));
    }
};

inline const int *IAttribute::GetTypeTag()
{
    extern const int DAT_00AFFD3C;
    return &DAT_00AFFD3C;
}
} // namespace SmartData

// Removes the member registered under a name.
inline void RemoveNamedMember(SmartData::IAttribute *owner, const ECBase::ECString &name)
{
    owner->RemoveMember(owner->GetMemberId(&name));
}
