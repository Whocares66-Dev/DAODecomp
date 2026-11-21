#include <vector>
#include <string>
template<> void std::vector<std::wstring>::_Destroy(std::wstring*, std::wstring*);
// Inserts a range of wide strings into a vector.
// FUNCTION: 0x00A6C340 std::vector<std::basic_string<wchar_t>>::_Insert
void force_insert(std::vector<std::wstring>& v, std::vector<std::wstring>::iterator p, std::wstring* a, std::wstring* b) { v.insert(p, a, b); }
