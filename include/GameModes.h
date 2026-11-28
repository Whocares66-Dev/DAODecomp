#pragma once
// GameModes: two free functions the address library files under this name (no
// object: no `this`, cdecl, results in eax/st0). Not known to be a class:
// nothing in the exe holds a GameModes instance or reads memory through one.

namespace GameModes
{
float __cdecl DistanceToFocus2D(void *position); // 0x007C4A10: 2D distance from *position (a Vector4f) to
                                                 // the explore camera's focus; 0 without a camera
void __cdecl ClearType2EffectVisualsInArea();    // 0x007F2FF0: plain ret, no arguments;
                                                 // GameModeDialog/GameModeCutscene::Enter call
                                                 // it
} // namespace GameModes
