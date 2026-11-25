#include "DefaultSet.h"
#include "GuiMovieEntry.h"

// FUNCTION: 0x0052A8D0
template<class T> DefaultSet<T>::DefaultSet(T defaultValue)
    : defaultValue(new T(defaultValue))
{
}

template DefaultSet<GuiMovieEntry>::DefaultSet(GuiMovieEntry);
