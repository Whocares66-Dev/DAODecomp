#include "GUI/GUIScene.h"
#include "GUI/GUIChampionshipScoreboard.h"


// FUNCTION: 0x0072CD40
SmartData::SmartObject* GUI::GUIChampionshipScoreboard::Clone()
{
    return new GUIChampionshipScoreboard(*this);
}
