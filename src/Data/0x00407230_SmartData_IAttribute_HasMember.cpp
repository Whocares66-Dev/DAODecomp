#include <hash_map>

class Stub {
public:
    void* GetAddress_0xC();
};

namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id) = 0;
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
    virtual unsigned int GetMemberId(void* name) = 0;
    virtual void GetMemberName() = 0;
    virtual void vf20() = 0;
    virtual void NotifyObservers() = 0;
    virtual void SetFromText(void* text) = 0;
    virtual void* GetTextInto(void* outText) = 0;
    virtual void* GetText(void* out) = 0;
    virtual double GetNumber() = 0;
    virtual void* GetTypeTag() = 0;
    virtual bool SetFromAttribute(void* other) = 0;
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void vf54(void* p);
};
}

typedef stdext::hash_map<unsigned int, void*> AttrMap;

static inline int HasKey(AttrMap* h, unsigned int key) {
    if (!h->empty()) {
        AttrMap::iterator endIt = h->end();
        AttrMap::iterator it = h->lower_bound(key);
        if (it != endIt) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: 0x00407230
int SmartData::IAttribute::HasMember(unsigned int id)
{
    return HasKey((AttrMap*)((Stub*)this)->GetAddress_0xC(), id);
}
