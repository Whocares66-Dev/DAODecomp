#include <set>
struct GuiMovieEntry {
    char data[20];
    GuiMovieEntry(const GuiMovieEntry&);
    bool operator<(const GuiMovieEntry&) const;
};
// FUNCTION: 0x0052AA20 std::_Tree::_Buynode
template class std::_Tree<std::_Tset_traits<GuiMovieEntry, std::less<GuiMovieEntry>, std::allocator<GuiMovieEntry>, false> >;
