// Candidate for 0x00631650 std::_Copy_opt<SmartData::Attribute<bool,...>*, SmartData::Attribute<bool,...>*>.
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

#include <vector>
#include <memory>
#include <xutility>

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

// The element is 16 bytes; its bases sit at +0, +4 and +0xC. Converting a pointer to a base
// with a non-zero offset gives the null-checked address the original shows.
struct Pad4 { int pad; };
struct Mid8 { int a; int b; };
struct Tail1 { bool value; };

template<class T, class L, class S, class N>
class Attribute : public Pad4, public Mid8, public Tail1 {
public:
    Attribute& operator=(const Attribute& o) {
        const Tail1* s = &o;
        Tail1::value = s->value;
        const Mid8* sm = &o;
        Mid8::b = sm->b;
        return *this;
    }
};
}

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;

// FUNCTION: 0x00631650 std::_Copy_opt<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*,SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>*>
template AttrBool* std::_Copy_opt(AttrBool*, AttrBool*, AttrBool*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
