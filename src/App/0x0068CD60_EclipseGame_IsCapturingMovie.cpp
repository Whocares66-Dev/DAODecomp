#include "EclipseGame.h"

// FUNCTION: 0x0068CD60
int EclipseGame::IsCapturingMovie()
{
    if (unk254 != 0.0f) {
        return 1;
    }
    return 0;
}
