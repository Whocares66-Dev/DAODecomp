#pragma once
#include "SmartData/IAttribute.h"
#include "ECBase/ECString.h"
namespace SmartData
{
inline IAttribute::~IAttribute()
{
}

class NullAttribute : public IAttribute
{
  public:
    virtual void *FindMember(unsigned int token);
    virtual ~NullAttribute();
    virtual bool HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void *value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void *name, unsigned int key);
    virtual unsigned int GetMemberId(void *name);
    virtual void *GetMemberName(unsigned int key);
    void GetMemberName();
    virtual bool vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *text);
    virtual void *GetTextInto(void *outText);
    virtual ECBase::ECString GetText(); // 0x005C5EB0
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *other);
    ECBase::ECString name;

    int unk20;
};
// the shared null attribute (0x00BF99E0) the member lookups return for an
// unknown member (0x005DFF60, 0x0060C150)
extern NullAttribute g_nullAttribute;
} // namespace SmartData
