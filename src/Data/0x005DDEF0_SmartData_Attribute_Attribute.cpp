#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
namespace std { class wstring { public: ~wstring(); int pad[7]; }; }
namespace Messages {  }
class TlkString { public: int pad[2]; std::wstring text; };
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute() {} };
template<class T, class L, class S, class N>
class Attribute : public IAttribute, public T, public Messages::Observable {
public: virtual void FindMember(); virtual ~Attribute();
};
}
// FUNCTION: 0x005DDEF0
template<> SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute() {}
