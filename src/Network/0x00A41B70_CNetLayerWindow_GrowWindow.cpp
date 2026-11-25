// Candidate for 0x00A41B70 CNetLayerWindow::GrowWindow.

#include "CNetLayerWindow.h"


// FUNCTION: 0x00A41B70
void CNetLayerWindow::GrowWindow()
{
    if (unk92C < 0x10)
        unk92C = unk92C * 2;
}
