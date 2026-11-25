#include "IGUISystem.h"

// The destructor is defined inline in IGUISystem.h (GUISystem's destructor 0x00524880 has its body in place); the
// out-of-line copy the vftable points to is emitted where the class is constructed.
// FUNCTION: 0x00401E20 IGUISystem::~IGUISystem
IGUISystem* MakeIGUISystem()
{
    return new IGUISystem();
}
