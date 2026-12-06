#include "PCH/CorePCH.h"
#include "Map.h"
#include "GUI/ScaleformTokenObserver.h"

template <> void Map<unsigned int, GUI::ScaleformTokenObserver *>::DeleteValues();

// FUNCTION: 0x00519230
template <> void Map<unsigned int, GUI::ScaleformTokenObserver *>::DeleteValues()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
        delete it->second;
    entries.clear();
}

typedef Map<unsigned int, GUI::ScaleformTokenObserver *>::Tree ObserverMap;

template __declspec(noinline) void ObserverMap::_Mybase::_Erase(_Nodeptr);
