#include <vector>
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include <windows.h>

template<> void std::vector<void*>::_Tidy() throw();

inline SmartData::IAttribute::~IAttribute() {}

namespace SmartData {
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
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
};
}

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, int index);
};
}

namespace SmartData {
class IndexedMemberLookup {
public:
    static void* __stdcall GetMemberName(void* array, int index);
};
}

// From src/Data/0x007B5170_SmartData_Attribute_Attribute.cpp
// FUNCTION: 0x007B5170
SmartData::Attribute::~Attribute()
{
}

// From src/Data/0x007B5200_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
// FUNCTION: 0x007B5200
void* SmartData::IndexedPointerMemberLookup::GetMemberName(void* array, int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}

// From src/Data/0x007B6710_SmartData_IndexedMemberLookup_GetMemberName.cpp
// FUNCTION: 0x007B6710
void* __stdcall SmartData::IndexedMemberLookup::GetMemberName(void* array, int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}
