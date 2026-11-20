class TlkString;
namespace SmartData {
struct NoMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T, class L, class S, class N> class Attribute {
public:
    int pad[0x30 / 4];
    virtual void vf00();
    virtual ~Attribute();
};
}
namespace std { template<class T> void __stdcall _Destroy_range(T* first, T* last) { for (; first != last; ++first) first->~T(); } }
// FUNCTION: 0x006EE4A0 std::_Destroy_range<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template void std::_Destroy_range<SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >(SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*, SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*);
