#pragma inline_depth(0)
#define __forceinline __declspec(noinline)
#include "SmartData/IAttribute.h" // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"      // verified class header (tools/adopt.py)
#undef __forceinline
// Inline the public accessors and storage wrapper, retaining the original
// out-of-line standard-allocator constructor and destructor calls.
#pragma inline_depth(255)
extern template __declspec(noinline) std::basic_string<wchar_t>::basic_string(const wchar_t *);
extern template __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
// Keep the registration temporary in word-aligned storage: the original has
// an EH cookie, but no separate local-array GS cookie. Construct the real
// string with VC8's explicit constructor syntax to avoid placement-new EH
// state.
class RegistrationName
{
    unsigned storage[sizeof(std::wstring) / sizeof(unsigned)];

  public:
    __forceinline RegistrationName(const wchar_t *name)
    {
        get().basic_string::basic_string(name);
    }
    __forceinline ~RegistrationName()
    {
        get().~basic_string();
    }
    __forceinline std::wstring &get()
    {
        return *reinterpret_cast<std::wstring *>(storage);
    }
};
namespace SmartData
{
class NoMemberLookup
{
};
class InternalStorage
{
};
class ObserverNotification
{
};
// Concrete embedded attribute interface; adds no storage or virtual slots.
class AttributeBase : public IAttribute
{
  public:
    virtual void *FindMember(unsigned int);
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual unsigned int GetMemberId(void *);
    virtual void *GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    virtual void *GetText(void *);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *);
};
template <class T, class L, class S, class N> class Attribute : public AttributeBase
{
  public:
    virtual void SetValue(T);
    char pad[12];
};
template <class L, class S, class N> class Attribute<ECBase::ECString, L, S, N> : public AttributeBase
{
  public:
    virtual void SetValue(const ECBase::ECString &);
    char pad[0x24];
};
class SmartObject
{
  public:
    char pad[0x1c];
    AttributeBase attr;
    char pad2[0x38];
};
} // namespace SmartData
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    StrAttr;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    BoolAttr;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    FloatAttr;
namespace GUI
{
class GUIScreenshotInfo : public SmartData::SmartObject
{
  public:
    StrAttr a58, a80, aa8, ad0, af8, a120, a148, a170;
    FloatAttr a198;
    BoolAttr a1a8, a1b8, a1c8, a1d8;
    int unk1e8;
    bool loaded;
    void Init(const ECBase::ECString *, const ECBase::ECString *, const ECBase::ECString *, const ECBase::ECString *,
              const ECBase::ECString *, const ECBase::ECString *, const ECBase::ECString *, const ECBase::ECString *,
              bool, bool, bool, bool);
};
} // namespace GUI
#define REGISTER(name, field)                                                                                          \
    {                                                                                                                  \
        RegistrationName temporary(L##name);                                                                           \
        std::wstring &str = temporary.get();                                                                           \
        unsigned key = Crc32Wide(const_cast<wchar_t *>(str.c_str()), str.size());                                      \
        owner->AddMember(key, &field);                                                                                 \
        owner->SetMemberName(&str, key);                                                                               \
    }
// FUNCTION: 0x00622350
void GUI::GUIScreenshotInfo::Init(const ECBase::ECString *a, const ECBase::ECString *b, const ECBase::ECString *c,
                                  const ECBase::ECString *d, const ECBase::ECString *e, const ECBase::ECString *f,
                                  const ECBase::ECString *g, const ECBase::ECString *h, bool i, bool j, bool k, bool l)
{
    SmartData::IAttribute *owner;
    {
        RegistrationName temporary(L"Filename");
        std::wstring &str = temporary.get();
        owner = &attr;
        unsigned key = Crc32Wide(const_cast<wchar_t *>(str.c_str()), str.size());
        owner->AddMember(key, &a58);
        owner->SetMemberName(&str, key);
    }
    REGISTER("Title", a80);
    REGISTER("Description", aa8);
    REGISTER("Date", ad0);
    REGISTER("Hero", af8);
    REGISTER("HeroClassID", a120);
    REGISTER("Status", a148);
    REGISTER("Type", a170);
    REGISTER("Online", a1a8);
    REGISTER("Selected", a1b8);
    REGISTER("Display", a1c8);
    REGISTER("InfoChanged", a1d8);
    REGISTER("Aspect", a198);
    a58.SetValue(*a);
    a80.SetValue(*b);
    aa8.SetValue(*c);
    ad0.SetValue(*d);
    af8.SetValue(*e);
    a120.SetValue(*f);
    a148.SetValue(*g);
    a170.SetValue(*h);
    a1a8.SetValue(i);
    a1b8.SetValue(j);
    a1c8.SetValue(k);
    a1d8.SetValue(l);
    a198.SetValue(0.0f);
    loaded = false;
    unk1e8 = 0;
}
