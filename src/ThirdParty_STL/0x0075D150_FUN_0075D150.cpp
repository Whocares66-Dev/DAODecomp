#include <hash_map>
#include <string>
namespace PlotManager { struct PlotEntry { int a,b,c,d,e,f; bool operator==(const PlotEntry&) const; bool operator<(const PlotEntry&) const; }; }
unsigned int __cdecl Crc32Wide(void*, int);
struct PlotHash : stdext::hash_compare<std::wstring> {
 size_t operator()(const std::wstring& s) const { return Crc32Wide((void*)s.c_str(), s.size()); }
 bool operator()(const std::wstring& a, const std::wstring& b) const { return a < b; }
};
// Inserts a plot entry into the hash table.
// FUNCTION: 0x0075D150 stdext::_Hash::insert
template class stdext::hash_map<std::wstring, PlotManager::PlotEntry, PlotHash>;
