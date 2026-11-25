#include "CCPlaceable.h"

// FUNCTION: 0x0074CFC0
void CCPlaceable::ForScript_SetLocName(const LocString& locName)
{
    nameAttribute.Set(locName);
    locName.CopyTo(placeableName.GetValueAddress());
    placeableName.NotifyObservers();
}
