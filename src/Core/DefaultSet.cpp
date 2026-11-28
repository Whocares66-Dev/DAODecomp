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

// FUNCTION: 0x006AD4D0 DefaultSet<unsigned int>::Next
template const unsigned int &DefaultSet<unsigned int>::Next(Iterator &);
