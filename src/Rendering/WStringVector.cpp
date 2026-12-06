#include "PCH/GraphicsPCH.h"
#include "ECBase/ECString.h"
#include <vector>

typedef std::vector<ECBase::PoolString> WStringVector;

// FUNCTION: 0x0050E390 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>>::pop_back
template __declspec(noinline) void WStringVector::pop_back();
