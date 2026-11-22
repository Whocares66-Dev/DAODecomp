#include <vector>
#include <string>

// Use the library string in AreaEntry, skipping the header's legacy stand-in.
#define ADOPT_JOIN_I(a, b) a##b
#define ADOPT_JOIN(a, b) ADOPT_JOIN_I(a, b)
#define ADOPT_TOKEN_0 __if_not_exists(std::wstring) { class
#define ADOPT_TOKEN_1 } struct
#define ADOPT_TOKEN_2 struct
#define ADOPT_TOKEN_3 class
#define class ADOPT_JOIN(ADOPT_TOKEN_, __COUNTER__)
#define struct ADOPT_JOIN(ADOPT_TOKEN_, __COUNTER__)
// Preserve the out-of-line copy constructor used by this instantiation.
#define path path; AreaEntry(const AreaEntry&)
#include "AreaEntry.h"
#undef path
#undef struct
#undef class
#undef ADOPT_TOKEN_3
#undef ADOPT_TOKEN_2
#undef ADOPT_TOKEN_1
#undef ADOPT_TOKEN_0
#undef ADOPT_JOIN
#undef ADOPT_JOIN_I

template __declspec(noinline) void std::_Destroy_range(AreaEntry*, AreaEntry*, std::allocator<AreaEntry>&, std::_Nonscalar_ptr_iterator_tag);
// FUNCTION: 0x00680900 std::vector<AreaEntry>::_Insert_n
template class std::vector<AreaEntry>;
