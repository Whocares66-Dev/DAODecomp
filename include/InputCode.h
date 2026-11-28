#pragma once
// InputCode: free functions (no this, no vftable, no RTTI), cdecl, classifying
// an input code; signatures from the matched definitions (src/*/0x00880630,
// 0x00880670).
namespace InputCode
{
int IsMouseButton(unsigned int code);   // 0x00880630
int IsGamepadButton(unsigned int code); // 0x00880670
} // namespace InputCode
