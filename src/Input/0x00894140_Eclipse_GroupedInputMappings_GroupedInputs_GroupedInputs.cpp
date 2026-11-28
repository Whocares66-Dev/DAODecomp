#include <string.h>
#include "ECBase/ECString.h"

#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/Observable.h"
namespace ECBase
{
template <class K, class V, class P> struct ECHashMap
{
};
template <class K> struct ECHashParams
{
};
} // namespace ECBase
class LocString
{
  public:
    const ECBase::ECString &GetText();
};
namespace SmartData
{
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class L, class S, class N> class Attribute;
template <class T> class Attribute<T, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute
{
  public:
    Attribute(const T &);
    ~Attribute();
    virtual int IAttribute::HasMember(unsigned int);
    virtual unsigned int IAttribute::GetMemberId(void *);
    virtual void *FindMember(unsigned int);
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual void *GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    virtual void *GetText(void *);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *);
    virtual void SetValue(const T &);
    int pad[9];
};
template <> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    Attribute(const bool &) throw();
    ~Attribute();
    int pad[4];
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                InternalStorage, ObserverNotification> : public IAttribute,
                                                         public Messages::Observable
{
  public:
    virtual int IAttribute::HasMember(unsigned int);
    virtual unsigned int IAttribute::GetMemberId(void *);
    virtual void *FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void *);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void *, unsigned int);
    virtual void *GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void *);
    virtual void *GetTextInto(void *);
    virtual void *GetText(void *);
    virtual double GetNumber();
    virtual int *GetTypeTag();
    virtual bool SetFromAttribute(void *);
    virtual int GetMemberCount();
    virtual void *CreateMemberIterator();
    virtual void vf48();
    virtual void *GetOwner();
    virtual void RefreshData();
    int pad[12];
};
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >,
                                     NamedMemberLookup, InternalStorage, ObserverNotification>
{
  public:
    SmartObject();
    virtual Messages::ClassInfo *GetClassInfo();
    virtual Messages::MessageObserver *Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void *GetOwner();
};
} // namespace SmartData
namespace Eclipse
{
namespace GroupedInputMappings
{
struct Mapping
{
    int pad[8];
};
} // namespace GroupedInputMappings
} // namespace Eclipse
namespace Eclipse
{
namespace GroupedInputMappings
{
class GroupedInputs : public SmartData::SmartObject
{
  public:
    GroupedInputs(const ECBase::ECString &, LocString *, bool, bool);
    virtual ~GroupedInputs();
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
        field58, field68;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        field78, fieldA0, fieldC8;
    std::vector<Mapping> firstKeyMappings, secondKeyMappings;
    unsigned int keyWord0, keyWord1;
    bool anyMappingValid, hiddenFromIni;
    ECBase::ECString name;
    unsigned int keysToSave;
};
} // namespace GroupedInputMappings
} // namespace Eclipse
namespace std
{
template <> vector<Eclipse::GroupedInputMappings::Mapping>::vector(unsigned int);
template <> vector<Eclipse::GroupedInputMappings::Mapping>::~vector();
} // namespace std

static __forceinline void RegisterMember(SmartData::IAttribute *owner, void *member, ECBase::ECString name)
{
    const unsigned int crc = Crc32Wide(const_cast<wchar_t *>(name.c_str()), name.size());
    owner->AddMember(crc, member);
    owner->SetMemberName(&name, crc);
}

// FUNCTION: 0x00894140
Eclipse::GroupedInputMappings::GroupedInputs::GroupedInputs(const ECBase::ECString &p, LocString *text, bool valid,
                                                            bool hidden)
    : field58(false), field68(false), field78(text->GetText()), fieldA0(ECBase::ECString()),
      fieldC8(ECBase::ECString()), firstKeyMappings(0), secondKeyMappings(0),
      anyMappingValid((memset(&keyWord0, 0, sizeof(keyWord0)), memset(&keyWord1, 0, sizeof(keyWord1)), valid)),
      hiddenFromIni(hidden), name(p), keysToSave(0)
{
    field78.SetValue(text->GetText());
    RegisterMember(this, &field78, L"Description");
    RegisterMember(this, &fieldA0, L"PrimaryMappedKey");
    RegisterMember(this, &fieldC8, L"SecondaryMappedKey");
    RegisterMember(this, &field58, L"RemappingPrimary");
    RegisterMember(this, &field68, L"RemappingSecondary");
}
