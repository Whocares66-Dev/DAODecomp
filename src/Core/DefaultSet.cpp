#include "DefaultSet.h"
#include "GuiMovieEntry.h"

// FUNCTION: 0x0052A8D0
template<class T> DefaultSet<T>::DefaultSet(T defaultValue)
    : defaultValue(new T(defaultValue))
{
}

template DefaultSet<GuiMovieEntry>::DefaultSet(GuiMovieEntry);

// FUNCTION: 0x0052A980
template<>
DefaultSet<GuiMovieEntry>::~DefaultSet()
{
    delete defaultValue;
}

// FUNCTION: 0x006AD4D0 DefaultSet<unsigned int>::Next
template const unsigned int& DefaultSet<unsigned int>::Next(Iterator&);
