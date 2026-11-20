#include <vector>
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template <class T, class L, class S, class N> class Attribute;
template <> class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute() throw();
    int pad[4];
};
}
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> Elem;
// FUNCTION: 0x007B3680 std::_Uninit_copy<SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *,SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> *>
template Elem* std::_Uninit_copy(Elem*, Elem*, Elem*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

