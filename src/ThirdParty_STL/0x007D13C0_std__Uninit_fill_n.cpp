#include <vector>
#include <memory>
namespace EC { namespace Cutscene { namespace Actor {
struct BlendTail {
    float e, f, g, h; unsigned char flag;
    BlendTail(const BlendTail& o) : e(o.e), f(o.f), g(o.g), h(o.h), flag(o.flag) {}
};
struct BlendGadRecord {
    float a; unsigned b, c, d;
    BlendTail tail;
    BlendGadRecord(const BlendGadRecord& o) : a(o.a), b(o.b), c(o.c), d(o.d), tail(o.tail) {}
};
}}}
// FUNCTION: 0x007D13C0 std::_Uninit_fill_n<EC::Cutscene::Actor::BlendGadRecord*>
template void std::_Uninit_fill_n(EC::Cutscene::Actor::BlendGadRecord*, unsigned int, const EC::Cutscene::Actor::BlendGadRecord&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
