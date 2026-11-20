#include <memory>
namespace SmartData {
struct NoMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& other) throw();
    int pad[4];
};
typedef Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> AttrFloat;
}
// FUNCTION: 0x007B48D0 std::_Uninit_fill_n
template void std::_Uninit_fill_n(SmartData::AttrFloat*, unsigned int, const SmartData::AttrFloat&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
