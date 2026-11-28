#pragma once
// Language: free functions (no this, no vftable, no RTTI), stdcall, returning
// an ECString through a hidden pointer; signatures from the matched definitions
// (src/*/0x00402270, 0x00402390).
#include "ECBase/ECString.h"

namespace Language
{
ECBase::ECString __stdcall ReadInstalledCode();                                    // 0x00402270
ECBase::ECString __stdcall CodeToLocaleName(const ECBase::ECString &languageCode); // 0x00402390
} // namespace Language
