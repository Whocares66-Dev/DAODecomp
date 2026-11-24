#include "ECBase/ECString.h"


class EclipseGame {
public:
    char pad0[0x128];
    ECBase::ECString startupScript;
    void SetStartupScript(ECBase::ECString script);
};

// FUNCTION: 0x006C5310
void EclipseGame::SetStartupScript(ECBase::ECString script)
{
    startupScript = script;
}
