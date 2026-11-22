// Keep the standard-library dependency separate from Observable's legacy vector.
#define vector AttributeHeaderVector
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef vector
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)

namespace SmartData {
inline IAttribute::~IAttribute() {}

class Attribute : public IAttribute, public std::vector<void*>, public Messages::Observable {
public:
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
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
    virtual void vf48();
    virtual void* GetOwner();
};
}

// FUNCTION: 0x004AB810
SmartData::Attribute::~Attribute()
{
}


