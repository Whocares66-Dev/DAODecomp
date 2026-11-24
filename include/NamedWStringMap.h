#pragma once
// NamedWStringMap was this project's name for WStringMap<void*> (include/WStringMap.h). The alias stays only until
// its last user, src/Resources/0x00A2C3C0_Gff4_File_File.cpp (header wave W1), includes WStringMap.h itself.
#include "WStringMap.h"
typedef WStringMap<void*> NamedWStringMap;
