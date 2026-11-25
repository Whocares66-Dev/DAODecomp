#include <string>
#include <vector>
#include "GameMode.h"
#include "GameModeMovie.h"




// FUNCTION: 0x006DC530
SmartData::SmartObject* GameModeMovie::Clone()
{
    return new GameModeMovie(*this);
}
