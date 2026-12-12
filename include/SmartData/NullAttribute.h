#pragma once
#include "SmartData/IAttribute.h"
#include "ECBase/ECString.h"
namespace SmartData
{
class NullAttribute : public IAttribute
{
  public:
    virtual void *FindMember(unsigned int token);
    virtual ~NullAttribute();
    virtual bool HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, SmartData::IAttribute *value);
    virtual void RemoveMember(unsigned int key);
    virtual void SetMemberName(const ECBase::ECString *name, unsigned int key);
    virtual unsigned int GetMemberId(const ECBase::ECString *name);
    virtual ECBase::ECString *GetMemberName(unsigned int key);
    void GetMemberName();
    virtual bool vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(const ECBase::ECString *text);
    virtual ECBase::ECString *GetTextInto(ECBase::ECString *outText);
    virtual ECBase::ECString GetText(); // 0x005C5EB0
    virtual double GetNumber();
    virtual const int *GetTypeTag();
    virtual bool SetFromAttribute(SmartData::IAttribute *other);
    ECBase::ECString name;
};
// the shared null attribute (0x00BF99E0) the member lookups return for an
// unknown member (0x005DFF60, 0x0060C150)
extern NullAttribute g_nullAttribute;
} // namespace SmartData
