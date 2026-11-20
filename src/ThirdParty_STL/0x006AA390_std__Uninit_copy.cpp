#include <memory>
struct TintBlock {
    char data[0xbc];
    TintBlock(const TintBlock&);
    ~TintBlock();
};
// FUNCTION: 0x006AA390 std::_Uninit_copy<TintBlock*>
template TintBlock* std::_Uninit_copy(TintBlock*, TintBlock*, TintBlock*, std::allocator<TintBlock>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
