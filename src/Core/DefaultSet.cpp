#include "Eclipse/GuiMovieSet.h"

// FUNCTION: 0x0052A8D0
DefaultSet<GuiMovieEntry>::DefaultSet(GuiMovieEntry defaultEntry)
{
    defaultValue = new GuiMovieEntry(defaultEntry);
}

// FUNCTION: 0x0052A980
DefaultSet<GuiMovieEntry>::~DefaultSet()
{
    delete defaultValue;
}

// the cursor is built by a call to the pair constructor (0x005389F0), as in IGraphicsInternalGuiMovies.cpp
template __declspec(noinline) std::pair<Eclipse::GuiMovieSet::Set::const_iterator, bool>::pair();

// FUNCTION: 0x005293D0
DefaultSet<GuiMovieEntry>::Iterator DefaultSet<GuiMovieEntry>::Erase(Iterator &it)
{
    Iterator next;
    if (it.second)
    {
        it.second = false;
        next.first = set.erase(reinterpret_cast<Set::iterator &>(it.first));
        if (next.first != set.end())
            next.second = true;
    }
    return next;
}

// FUNCTION: 0x006AD4D0 DefaultSet<unsigned int>::Next
template const unsigned int &DefaultSet<unsigned int>::Next(Iterator &);
