#include "Messages/Observable.h"
#define DAO_IATTRIBUTE_INHERIT_MEMBER_LOOKUP
#include "SmartData/IAttribute.h"
#undef DAO_IATTRIBUTE_INHERIT_MEMBER_LOOKUP
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
namespace ECBase {
template <class K> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
} // namespace ECBase
namespace SmartData {
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template <class T, class L, class S, class N>
class Attribute : public IAttribute {
public:
  __declspec(noalias) Attribute(const T &) throw();
  ~Attribute() throw();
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
  virtual void SetValue(T);
  int pad[3];
};
template <>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage,
                ObserverNotification> : public IAttribute {
public:
  Attribute(const ECBase::ECString &);
  ~Attribute() throw();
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
  virtual void SetValue(const ECBase::ECString &);
  int pad[3];
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                  ECBase::ECHashParams<unsigned int> >,
                NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public Messages::Observable {
public:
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
  virtual void *CreateMemberIterator();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *,
                                    ECBase::ECHashParams<unsigned int> >,
                  NamedMemberLookup, InternalStorage, ObserverNotification>
    SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
  SmartObject();
  virtual Messages::ClassInfo *GetClassInfo();
  virtual Messages::MessageObserver *Clone();
  virtual int RegisterClass();
  virtual ~SmartObject();
  virtual void *GetOwner();
};
} // namespace SmartData
typedef SmartData::Attribute<int, SmartData::NoMemberLookup,
                             SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrInt;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup,
                             SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrBool;
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup,
                             SmartData::InternalStorage,
                             SmartData::ObserverNotification>
    AttrStr;

class PRCContent : public SmartData::SmartObject {
public:
  PRCContent();
  virtual ~PRCContent();
  static int s_nextId;
  char pad0[0x58 - 0x28];
  AttrInt a58, a68;
  AttrBool a78, a88, a98;
  AttrStr aA8;
  char padEnd[0x18];
};

class PRCDownloadingContent : public PRCContent {
public:
  PRCDownloadingContent(ECBase::ECString *, int, int, int);
  virtual ~PRCDownloadingContent();
  AttrInt a0d0;
  AttrStr a0e0;
  int p0e0[6];
  AttrInt a108, a118;
  AttrStr a128;
  int p128[6];
  AttrStr a150;
  int p150[6];
  AttrStr a178;
  int p178[6];
  AttrStr a1a0;
  int p1a0[6];
  AttrStr a1c8;
  int p1c8[6];
  AttrStr a1f0;
  int p1f0[6];
  AttrStr a218;
  int p218[6];
  AttrInt a240, a250;
  char unk260;
};

// A by-value name gives VC8 the original temporary lifetime and stack frame.
static __forceinline void RegisterMember(SmartData::SmartAttribute *attributes,
                                         ECBase::ECString name,
                                         SmartData::IAttribute *member) {
  unsigned key = Crc32Wide((void *)name.c_str(), name.size());
  attributes->AddMember(key, member);
  attributes->SetMemberName(&name, key);
}

// FUNCTION: 0x004A9DE0
PRCDownloadingContent::PRCDownloadingContent(ECBase::ECString *contentId,
                                             int status, int percent,
                                             int requestId)
    : a0d0(0), a0e0(ECBase::ECString()), a108(0), a118(0),
      a128(ECBase::ECString()), a150(ECBase::ECString()),
      a178(ECBase::ECString()), a1a0(ECBase::ECString()),
      a1c8(ECBase::ECString()), a1f0(ECBase::ECString()),
      a218(ECBase::ECString()), a240(0), a250(0) {
  SmartData::SmartAttribute *nm = this;
  RegisterMember(nm, L"Name", &a0e0);
  RegisterMember(nm, L"Status", &a108);
  RegisterMember(nm, L"DownloadPercent", &a118);
  RegisterMember(nm, L"DADMRequestId", &a0d0);
  RegisterMember(nm, L"Image", &a128);
  RegisterMember(nm, L"Title", &a150);
  RegisterMember(nm, L"Rating", &a178);
  RegisterMember(nm, L"Publisher", &a1a0);
  RegisterMember(nm, L"ReleaseDate", &a1c8);
  RegisterMember(nm, L"Description", &a1f0);
  RegisterMember(nm, L"FileSize", &a218);
  RegisterMember(nm, L"DownloadFailCount", &a240);
  RegisterMember(nm, L"InstallFailCount", &a250);
  a240.SetValue(0);
  a250.SetValue(0);
  *(ECBase::ECString *)((Stub *)&a0e0)->GetAddress_0xC() = *contentId;
  a0e0.NotifyObservers();
  *(int *)((Stub *)&a108)->GetAddress_0xC() = status;
  a108.NotifyObservers();
  *(int *)((Stub *)&a118)->GetAddress_0xC() = percent;
  a118.NotifyObservers();
  a0d0.SetValue(requestId);
  ((ECBase::ECString *)((Stub *)&a128)->GetAddress_0xC())
      ->Assign(L"Default_Missing");
  a128.NotifyObservers();
  a150.SetValue(*contentId);
  ((ECBase::ECString *)((Stub *)&a178)->GetAddress_0xC())
      ->Assign(L"Rating Here");
  a178.NotifyObservers();
  ((ECBase::ECString *)((Stub *)&a1a0)->GetAddress_0xC())
      ->Assign(L"Publisher Here");
  a1a0.NotifyObservers();
  ((ECBase::ECString *)((Stub *)&a1c8)->GetAddress_0xC())
      ->Assign(L"ReleaseDate Here");
  a1c8.NotifyObservers();
  ((ECBase::ECString *)((Stub *)&a1f0)->GetAddress_0xC())
      ->Assign(L"Description Here");
  a1f0.NotifyObservers();
  ((ECBase::ECString *)((Stub *)&a218)->GetAddress_0xC())
      ->Assign(L"File Size Here");
  a218.NotifyObservers();
  unk260 = 0;
}
