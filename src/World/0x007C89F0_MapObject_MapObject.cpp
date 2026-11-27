namespace std {
template <class T> class vector {
public:
  vector(unsigned int count);
  void _Tidy() throw();
  ~vector() { _Tidy(); }
  int pad[4];
};
class wstring {
public:
  wstring();
  wstring(const wchar_t *s);
  wstring(const wstring &o);
  ~wstring();
  const wchar_t *c_str() const {
    const wchar_t *p = *(const wchar_t *const *)buf;
    if (cap < 8)
      p = (const wchar_t *)buf;
    return p;
  }
  int pad;
  int buf[4];
  int size;
  unsigned cap;
};
} // namespace std

namespace ECBase {
class ECString {
public:
  int pad[10];
};
template <class T> class ECDynArray {
public:
  int pad;
};
template <class K, class V, class P> class ECHashMap {
public:
  int pad[4];
};
template <class K> class ECHashParams {};
} // namespace ECBase
class MapLocation;
class MapTravelPoint;
class MapTrail;
namespace Messages {
class MessageReceiver {
public:
  virtual void *GetClassInfo();
  virtual void *Clone();
  virtual void *RegisterClass();
  virtual void RegisterMessageHandlers();
  virtual ~MessageReceiver();
  int unk4;
};
class Observer {
public:
  virtual void OnNotify(void *);
  virtual void OnNotifierDestroyed(void *);
  virtual ~Observer();
  int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
  virtual void OnNotify(void *);
  virtual ~MessageObserver();
};
class Observable {
public:
  virtual ~Observable();
  int pad[2];
};
} // namespace Messages
namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct IndexedPointerMemberLookup {
  char a, b;
};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
class IAttribute {
public:
  virtual void *FindMember(unsigned int token);
  virtual ~IAttribute();
  virtual void HasMember();
  virtual void AddMember(unsigned int, void *);
  virtual void RemoveMember();
  virtual unsigned char SetMemberName(void *, unsigned int);
};
template <class T, class L, class S, class N> class Attribute {
public:
  Attribute(const T &);
  ~Attribute();
  int pad[sizeof(T) == 40 ? 10 : sizeof(L) == 2 ? 7 : 4];
};
template <class L, class S, class N> class Attribute<int, L, S, N> {
public:
  Attribute(const int &) throw();
  ~Attribute();
  int pad[4];
};
template <class L, class S, class N> class Attribute<MapLocation *, L, S, N> {
public:
  Attribute(MapLocation *const &) throw();
  ~Attribute();
  int pad[4];
};
template <class T, class L, class S, class N>
class Attribute<ECBase::ECDynArray<T>, L, S, N> {
public:
  Attribute(const std::vector<void *> &);
  ~Attribute();
  int pad[7];
};
template <class L, class S, class N>
class Attribute<ECBase::ECString, L, S, N> {
public:
  Attribute(const std::wstring &);
  ~Attribute();
  int pad[10];
};
typedef ECBase::ECHashMap<unsigned int, IAttribute *,
                          ECBase::ECHashParams<unsigned int> >
    MapType;
template <>
class Attribute<MapType, NamedMemberLookup, InternalStorage,
                ObserverNotification> : public IAttribute,
                                        public Messages::Observable {
public:
  virtual void *FindMember(unsigned int token);
  virtual void AddMember(unsigned int, void *);
  virtual void RemoveMember();
  virtual unsigned char SetMemberName(void *, unsigned int);
  int pad[11];
};
class SmartObject : public Messages::MessageObserver,
                    public Attribute<MapType, NamedMemberLookup,
                                     InternalStorage, ObserverNotification> {
public:
  SmartObject();
  virtual void *GetClassInfo();
  virtual void *Clone();
  virtual void *RegisterClass();
  virtual ~SmartObject();
};
} // namespace SmartData
unsigned int __cdecl Crc32Wide(void *data, int length);
class CGameObject {
public:
  CGameObject(unsigned char, unsigned int);
  virtual ~CGameObject();
  char pad0[0x14];
};
#define REG(S, M)                                                              \
  {                                                                            \
    std::wstring name(S);                                                      \
    unsigned int k = Crc32Wide((void *)name.c_str(), name.size);               \
    sb->AddMember(k, &M);                                                      \
    sb->SetMemberName(&name, k);                                               \
  }

using SmartData::Attribute;
using namespace SmartData;

class MapObject : public CGameObject, public SmartData::SmartObject {
public:
  MapObject(void *arg);
  Attribute<int, NoMemberLookup, InternalStorage, ObserverNotification> type;
  Attribute<ECBase::ECString, NoMemberLookup, InternalStorage,
            ObserverNotification>
      resourceName;
  Attribute<ECBase::ECString, NoMemberLookup, InternalStorage,
            ObserverNotification>
      tag;
  Attribute<ECBase::ECDynArray<MapLocation *>, IndexedPointerMemberLookup,
            InternalStorage, ObserverNotification>
      locations;
  std::vector<MapTrail> trails;
  Attribute<ECBase::ECDynArray<MapTravelPoint *>, IndexedPointerMemberLookup,
            InternalStorage, ObserverNotification>
      travelPathBeforeRandomEncounter;
  Attribute<ECBase::ECDynArray<MapTravelPoint *>, IndexedPointerMemberLookup,
            InternalStorage, ObserverNotification>
      travelPathAfterRandomEncounter;
  std::wstring parentMapName;
  std::wstring ownResourceName;
  Attribute<MapLocation *, PointerMemberLookup, InternalStorage,
            ObserverNotification>
      playerLocation;
  virtual ~MapObject();
};

// FUNCTION: 0x007C89F0
MapObject::MapObject(void *arg)
    : CGameObject(0x13, 0xffffffff), type(0), resourceName(std::wstring()),
      tag(std::wstring()), locations(std::vector<void *>(0)), trails(0),
      travelPathBeforeRandomEncounter(std::vector<void *>(0)),
      travelPathAfterRandomEncounter(std::vector<void *>(0)),
      ownResourceName(*(const std::wstring *)arg),
      playerLocation(*(MapLocation **)&(arg = 0)) {
  SmartData::Attribute<SmartData::MapType, SmartData::NamedMemberLookup,
                       SmartData::InternalStorage,
                       SmartData::ObserverNotification> *sb = this;
  {
    std::wstring name(L"Locations");
    arg = (void *)Crc32Wide((void *)name.c_str(), name.size);
    sb->AddMember((unsigned)arg, &locations);
    sb->SetMemberName(&name, (unsigned)arg);
  }
  REG(L"TravelPathBeforeRandomEncounter", travelPathBeforeRandomEncounter)
  REG(L"TravelPathAfterRandomEncounter", travelPathAfterRandomEncounter)
  REG(L"Tag", tag)
  REG(L"PlayerLocation", playerLocation)
  REG(L"Type", type)
  REG(L"ResourceName", resourceName)
}
