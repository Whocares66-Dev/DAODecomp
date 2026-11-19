// Candidate for 0x00A356B0 CNetLayer::SetStartMenuReturnArgument. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <CNetLayer.h>

// FUNCTION: 0x00A356B0
void CNetLayer::SetStartMenuReturnArgument(unsigned int value)
{
    startMenuReturnArgument = value;
}
