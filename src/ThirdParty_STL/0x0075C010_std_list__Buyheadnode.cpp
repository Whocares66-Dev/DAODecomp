#include <list>
#include <string>
#include <utility>
class PlotManager { public: struct PlotEntry { char data[24]; bool operator==(const PlotEntry&) const; bool operator<(const PlotEntry&) const; }; };
// FUNCTION: 0x0075C010 std::list<std::pair<std::basic_string<wchar_t> const,PlotManager::PlotEntry>>::_Buynode
template class std::list<std::pair<const std::wstring, PlotManager::PlotEntry> >;


