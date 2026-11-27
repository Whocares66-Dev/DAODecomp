#pragma once
// Audio: a free function (no this, no vftable, no RTTI; cdecl) deciding whether
// a creature's movement makes a sound; signature from the matched definition
// (src/*/0x007C4A80; the argument is a cutscene/AI creature object, the library
// does not say which class).
namespace Audio {
unsigned char ShouldPlayMovementSound(void *creature); // 0x007C4A80
}
