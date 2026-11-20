#include <memory>
class Resources {
public:
    void* resource;
    Resources(const Resources&);
    ~Resources();
};
struct Elem12 { int unk0; Resources resource; bool unk8; };
// FUNCTION: 0x004E4520 std::_Uninit_fill_n
template void std::_Uninit_fill_n(Elem12*, unsigned int, const Elem12&, std::allocator<Elem12>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
