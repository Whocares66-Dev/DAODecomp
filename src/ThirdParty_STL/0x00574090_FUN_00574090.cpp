#include <algorithm>
class Resources { public: int unk0; Resources& operator=(const Resources&); };
// Copies a Resources range backward into the destination range.
// FUNCTION: 0x00574090 std::_Copy_backward_opt
 template Resources* std::_Copy_backward_opt(Resources*, Resources*, Resources*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
