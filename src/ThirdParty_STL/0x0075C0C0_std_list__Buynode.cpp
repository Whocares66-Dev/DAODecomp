#include <list>
#include <string>
#include <utility>
namespace PlotManager { struct PlotEntry { int a, b, c, d, e, f; bool operator==(const PlotEntry&) const; bool operator<(const PlotEntry&) const; }; }
// FUNCTION: 0x0075C0C0 std::list<std::pair<std::basic_string<wchar_t> const,PlotManager::PlotEntry>>::_Buynode
template class std::list<std::pair<const std::wstring, PlotManager::PlotEntry> >;
