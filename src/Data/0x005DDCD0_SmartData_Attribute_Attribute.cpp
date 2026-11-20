namespace std { class wstring { public: wstring(const wstring&); ~wstring(); int pad[7]; }; }
struct TlkString { unsigned char a00; int a04; std::wstring s08; unsigned char b24, b25, b26; };
namespace Messages { class Observable { public: Observable() : observers(0) {} virtual ~Observable(); int observers; }; }
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class ObserverNotification : public Messages::Observable {};
class Storage { public: Storage(const TlkString* v) : value(*v) {} TlkString value; };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public Storage, public ObserverNotification { public: Attribute(const T* value); virtual void FindMember(); virtual ~Attribute(); };
}
// FUNCTION: 0x005DDCD0
template<> SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const TlkString* value) : Storage(value) {}
