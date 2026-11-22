#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
// Observable supplies the vector declaration used by this layout; IAttribute
// does not use any hash_map declarations.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"

inline SmartData::IAttribute::~IAttribute() {}

namespace SmartData {
class Attribute : public IAttribute, public std::vector<void*>, public Messages::Observable {
public:
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
    virtual int GetMemberCount();
    virtual void vf48();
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
    virtual void* CreateMemberIterator();
};
}

// FUNCTION: 0x0068ECC0
SmartData::Attribute::~Attribute()
{
}
