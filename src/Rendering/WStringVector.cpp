#include "PCH/GraphicsPCH.h"
#include "ECBase/ECString.h"
#include <vector>

// The standard-library members MaterialStateBuilderXML2.cpp calls out of line (declared there without a body).

typedef std::vector<ECBase::PoolString> WStringVector;

// FUNCTION: 0x0050E350 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>>::_Tidy
template __declspec(noinline) void WStringVector::_Tidy();

// FUNCTION: 0x0050E390 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>>::pop_back
template __declspec(noinline) void WStringVector::pop_back();

// FUNCTION: 0x0050EC00 std::vector<std::basic_string<wchar_t,std::char_traits<wchar_t>,ECMemory::StringAllocator<wchar_t>>>::push_back
template __declspec(noinline) void WStringVector::push_back(const ECBase::PoolString &);
