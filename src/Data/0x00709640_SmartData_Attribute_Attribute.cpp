#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// The original derived virtual tables are shared with other Attribute specializations.
extern void* const DAT_00b02d9c[];
extern void* const DAT_00b02d88[];

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {
public:
    ObserverNotification(int) {}
    virtual ~ObserverNotification() {}
};

template <class T, class L, class S, class N>
class __declspec(novtable) Attribute : public IAttribute, public N {
public:
    Attribute(void* other);
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();

    static int CopyData(void* owner, void* other) {
        int* p = (int*)owner;
        p[3] = ((int*)other)[3];
        p[2] = 0;
        return 0;
    }
};
}

// FUNCTION: 0x00709640
template <>
SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* other)
    : IAttribute(), ObserverNotification(CopyData(this, other))
{
    *(void***)this = (void**)DAT_00b02d9c;
    *(void***)((char*)this + 4) = (void**)DAT_00b02d88;
}
