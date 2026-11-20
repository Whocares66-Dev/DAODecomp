#include <memory>
struct AbilityInstance;
namespace SmartData {
struct PointerMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& other) throw();
    int pad[4];
};
typedef Attribute<AbilityInstance*, PointerMemberLookup, InternalStorage, ObserverNotification> AttrAI;
}
// FUNCTION: 0x0062AC30 std::_Uninit_fill_n
template void std::_Uninit_fill_n(SmartData::AttrAI*, unsigned int, const SmartData::AttrAI&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
