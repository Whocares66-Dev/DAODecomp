// The original translation unit of the object 0x00A0F7F0..0x00A1C570 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AudioPCH.h"
#include "CCTriggerAudioVolume.h"
#include "PCH/CorePCH.h"
#include "InputWord.h"

// Folded with Stub::ReturnFour (0x00A11120).
// FUNCTION: 0x00A11120
int CCTriggerAudioVolume::GetTriggerKind()
{
    return 4;
}

// FUNCTION: 0x00A12A40
__declspec(noinline) InputWord *InputWord::CopyDword(const unsigned int *src)
{
    value = *src;
    return this;
}

// Folded with Stub::CopyDword (0x00A12A40) — used by InputRegisterActions.cpp.
__declspec(noinline) InputWord::InputWord(const unsigned int &encoded)
{
    value = encoded;
}
