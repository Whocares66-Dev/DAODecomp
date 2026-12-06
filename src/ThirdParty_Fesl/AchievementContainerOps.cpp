// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include <EASTL/string.h>
#include <EASTL/vector.h>

typedef eastl::vector<eastl::string> StringVector;

// Kept out of AchievementManagerImpl.cpp so CollectOfflineGroupNames (0x0043C480) does not inline it.
// FUNCTION: 0x00438650 eastl::vector<eastl::basic_string<char>>::DoDestroyValues
template void StringVector::DoDestroyValues(StringVector::pointer, StringVector::pointer);
