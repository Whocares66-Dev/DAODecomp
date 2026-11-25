#include "WStringMap.h"
#include "gfx/GFxPlayer.h"

// FUNCTION: 0x00515CE0
template<class T> WStringMap<T>::WStringMap(T defaultValue)
{
    this->defaultValue = defaultValue;
}

template WStringMap<GPtr<GFxMovieDef> >::WStringMap(GPtr<GFxMovieDef>);
