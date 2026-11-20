namespace std { class wstring { public: wstring(const wstring&); ~wstring(); int pad[7]; }; }
struct TlkString { unsigned char unk00; int unk04; std::wstring unk08; unsigned char unk24, unk25, unk26; };
namespace Messages { class Observable { public: Observable(): unk04(0) {} virtual ~Observable(); int unk04; }; }
namespace SmartData {
class NoMemberLookup {};
class ObserverNotification : public Messages::Observable { public: virtual ~ObserverNotification(); };
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class T, class L, class S, class N> class Attribute;
class InternalStorage { public: InternalStorage(const Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>&); };
template<class T, class L, class S, class N> class Attribute : public IAttribute, public S, public N {
public: Attribute(const Attribute&); virtual void FindMember(); virtual ~Attribute(); int unk0C[10];
};
inline InternalStorage::InternalStorage(const Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification>& src) {
 const TlkString& value = *(const TlkString*)((const char*)&src + 12);
 TlkString* dest = (TlkString*)this;
 dest->unk00 = value.unk00;
 dest->unk04 = value.unk04;
 dest->unk08.std::wstring::wstring(value.unk08);
 dest->unk24 = value.unk24;
 dest->unk25 = value.unk25;
 dest->unk26 = value.unk26;
}
}
// FUNCTION: 0x006EB390
template<> SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(const Attribute& src) : InternalStorage(src) {}


