// Keep the STL implementation used by hash_map separate from Observable's vector.
#define vector RuntimeVector
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef vector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)

inline SmartData::IAttribute::~IAttribute() {}

namespace SmartData {
class Attribute : public IAttribute, public std::vector<void*>, public Messages::Observable {
public:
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
};
}

// FUNCTION: 0x00738EA0
SmartData::Attribute::~Attribute()
{
}

