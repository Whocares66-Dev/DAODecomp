#include <map>
class GuiMovieEntry { public: int data[4]; ~GuiMovieEntry(); bool operator<(const GuiMovieEntry& o) const { return data[0] < o.data[0]; } };
// Erases an entry from a tree.
// FUNCTION: 0x005290E0 std::_Tree<std::_Tmap_traits<GuiMovieEntry,int>>::erase
template class std::_Tree<std::_Tmap_traits<GuiMovieEntry,int,std::less<GuiMovieEntry>,std::allocator<std::pair<const GuiMovieEntry,int> >,false> >;
