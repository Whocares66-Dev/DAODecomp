// Candidate for 0x00A41950 CNetLayerWindow::IsBeforeIdleDeadline.

#include "CNetLayerWindow.h"


// FUNCTION: 0x00A41950
int CNetLayerWindow::IsBeforeIdleDeadline(unsigned int now)
{
    if (unk60 == 0)
        return 1;
    return now < unk5C;
}
