#include <vector>
#include <string>
#include "Elem16.h"  // verified class header (tools/adopt.py)

template<> std::vector<std::wstring>::~vector();

// FUNCTION: 0x005E5FA0 std::vector<std::vector<std::basic_string<wchar_t>>>::erase
template class std::vector<std::vector<std::wstring> >;
