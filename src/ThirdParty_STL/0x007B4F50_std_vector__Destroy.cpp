#include <vector>
#include <string>
#include <utility>

#pragma inline_depth(0)
template<> void std::vector<std::pair<std::wstring, int> >::_Destroy(pointer _First, pointer _Last)
{
    for (; _First != _Last; ++_First)
        _First->first.std::wstring::~wstring();
}
#pragma inline_depth()

// FUNCTION: 0x007B4F50 std::vector<std::pair<std::basic_string<wchar_t>,int>>::_Destroy
template class std::vector<std::pair<std::wstring, int> >;
