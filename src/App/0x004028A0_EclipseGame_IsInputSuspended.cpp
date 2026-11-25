// Candidate for 0x004028A0 EclipseGame::IsInputSuspended.

class EngineServices {
public:
    bool GetByte_0xE4();
    static EngineServices* Get();
};

#include "EclipseGame.h"


// FUNCTION: 0x004028A0
bool EclipseGame::IsInputSuspended()
{
    if (EngineServices::Get() != 0) {
        return EngineServices::Get()->GetByte_0xE4();
    }
    return false;
}
