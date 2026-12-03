#pragma once
// Language: language helpers called with this in ecx from
// EclipseGame::SetUpFileAliases (0x0040F000), returning an ECString through
// the hidden pointer; signatures from the matched definitions
// (src/App/Language.cpp: 0x00402270, 0x00402390).
#include "ECBase/ECString.h"

class Language
{
  public:
    ECBase::ECString ReadInstalledCode();                                    // 0x00402270
    ECBase::ECString CodeToLocaleName(const ECBase::ECString &languageCode); // 0x00402390
};
