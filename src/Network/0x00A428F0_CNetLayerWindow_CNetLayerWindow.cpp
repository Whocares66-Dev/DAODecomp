// Candidate for 0x00A428F0 CNetLayerWindow::~CNetLayerWindow.

#include <list>
#include "CNetLayerWindow.h"



// FUNCTION: 0x00A428F0
CNetLayerWindow::~CNetLayerWindow()
{
    ReleaseAllFrames();
    unk0 = 0;
}
