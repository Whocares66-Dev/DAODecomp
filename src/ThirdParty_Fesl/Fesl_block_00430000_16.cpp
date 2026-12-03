// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/ConnectionState10.h"

namespace Fesl
{

__forceinline StateHandler::~StateHandler()
{
}

// From src/ThirdParty_Fesl/0x00432A00_FUN_00432A00.cpp
// FUNCTION: 0x00432A00
ConnectionState10::ConnectionState10(StateMachine *owner) : ConnectionStateHandler(owner)
{
}

} // namespace Fesl
