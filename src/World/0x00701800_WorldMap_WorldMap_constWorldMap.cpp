#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include <string>
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>& other);
template<> std::basic_string<wchar_t>::~basic_string();

struct MapObject;
struct unk_ptr;



#include "WorldMap.h"


// FUNCTION: 0x00701800
WorldMap::WorldMap(const WorldMap& other)
    : SmartData::SmartObject(other),
      maps(other.maps),
      primaryMap(other.primaryMap),
      secondaryMap(other.secondaryMap),
      fadeMap(other.fadeMap),
      guiStatus(other.guiStatus),
      guiTravelStatus(other.guiTravelStatus),
      lastClickedPinIndex(other.lastClickedPinIndex),
      encounterArea(other.encounterArea),
      encounterWaypoint(other.encounterWaypoint),
      transitionBegun(other.transitionBegun)
{
}




