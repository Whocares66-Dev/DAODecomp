#include "AddInItem.h"  // verified class header (tools/adopt.py)
// Use the compiler's memory algorithms with the header's record types.
#define pair _Compiler_pair
#include <memory>
#undef pair
// FUNCTION: 0x004A0860 std::_Uninit_fill_n<AddInItem*,unsigned int,AddInItem>
void* force_nonscalar = (void*)(void(*)(AddInItem*, unsigned int, const AddInItem&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<AddInItem*, unsigned int, AddInItem>;
