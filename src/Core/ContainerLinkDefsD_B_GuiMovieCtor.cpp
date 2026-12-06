#include "PCH/CorePCH.h"
#include "DefaultSet.h"

class GuiMovie;

template <class T> DefaultSet<T>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

// FUNCTION: 0x00515030 DefaultSet<GuiMovie *>::DefaultSet
template DefaultSet<GuiMovie *>::DefaultSet(GuiMovie *);
