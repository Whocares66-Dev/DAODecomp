#include "GameMode.h"
#include "GameModeExplore.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x0070E7B0 GameModeExplore::Clone.




// keeps its own GameModeExplore: DIFFERS 0x0070e7b0 GameModeExplore::Clone  (34 bytes, original 109)

// FUNCTION: 0x0070E7B0
SmartData::SmartObject* GameModeExplore::Clone()
{
    return new GameModeExplore(*this);
}
