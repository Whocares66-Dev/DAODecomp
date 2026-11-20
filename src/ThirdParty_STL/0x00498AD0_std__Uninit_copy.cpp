#include <memory>
struct Offer { char data[0x174]; Offer(const Offer&); ~Offer(); };
// FUNCTION: 0x00498AD0 std::_Uninit_copy<Offer*,Offer*>
template Offer* std::_Uninit_copy(Offer*, Offer*, Offer*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
