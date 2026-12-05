#include "PCH/CorePCH.h"
#include "Eclipse/GuiMovieSet.h"
#include "gfx/GFxPlayer.h"

typedef Eclipse::GuiMovieSet::Set::_Mybase GuiMovieEntryTree;

// FUNCTION: 0x00529040 std::_Tree<std::_Tset_traits<GuiMovieEntry,std::less<GuiMovieEntry>,std::allocator<GuiMovieEntry>,1> >::_Erase
template __declspec(noinline) void GuiMovieEntryTree::_Erase(_Nodeptr);

// FUNCTION: 0x0052A8D0
DefaultSet<GuiMovieEntry>::DefaultSet(GuiMovieEntry defaultEntry)
{
    defaultValue = new GuiMovieEntry(defaultEntry);
}

inline GuiMovieEntry::~GuiMovieEntry()
{
}

// FUNCTION: 0x0052A980
DefaultSet<GuiMovieEntry>::~DefaultSet()
{
    delete defaultValue;
}

// FUNCTION: 0x006AD4D0 DefaultSet<unsigned int>::Next
template const unsigned int &DefaultSet<unsigned int>::Next(Iterator &);
