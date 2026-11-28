#pragma once
// sizeof 0x28 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class GameModeDialog;

class ModeTable
{
  public:
    char modes[40]; // +0x0
};
typedef char ModeTable_off_modes[offsetof(ModeTable, modes) == 0x0 ? 1 : -1];
typedef char ModeTable_size[sizeof(ModeTable) == 0x28 ? 1 : -1];
