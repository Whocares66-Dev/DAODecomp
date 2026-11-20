#include <memory>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& other) throw();
    int pad[4];
};
typedef Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification> AttrBool;
}
// FUNCTION: 0x006AA360 std::_Uninit_fill_n
template void std::_Uninit_fill_n(SmartData::AttrBool*, unsigned int, const SmartData::AttrBool&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
