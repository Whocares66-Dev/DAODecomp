#include <vector>
#include <string>
namespace std {
template<> vector<wstring>::iterator vector<wstring>::insert(iterator, const wstring&);
template<> void vector<wstring>::push_back(const wstring&);
}
#include "ECBase/ECDynArray.h"

// FUNCTION: 0x005150C0
void ECBase::ECDynArray<std::wstring>::InsertAt(const std::wstring& value, unsigned int index)
{
    if (index < size()) { iterator it = begin() + index; insert(it, value); }
    else push_back(value);
}

