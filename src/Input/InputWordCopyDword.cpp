#include "PCH/CorePCH.h"
#include "InputWord.h"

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
