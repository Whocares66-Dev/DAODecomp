#pragma once
#include "SmartData/IAttribute.h"
namespace std
{
template <> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string();
template <> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
} // namespace std
namespace SmartData
{
inline IAttribute::~IAttribute()
{
}

struct NullAttributeName
{
    int unk0;
    wchar_t buffer[8];
    unsigned size;
    unsigned capacity;
    __forceinline ~NullAttributeName()
    {
        reinterpret_cast<std::wstring *>(this)->~basic_string();
    }
};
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
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *text);
    virtual void *GetTextInto(void *outText);
    virtual void *GetText(void *out);
    std::wstring GetText();
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *other);
    NullAttributeName name;

    int unk20;
};
// the shared null attribute (0x00BF99E0) the member lookups return for an
// unknown member (0x005DFF60, 0x0060C150)
extern NullAttribute g_nullAttribute;
} // namespace SmartData
