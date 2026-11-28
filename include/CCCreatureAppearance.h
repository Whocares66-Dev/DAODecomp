#pragma once

class CCCreatureAppearance
{
  public:
    unsigned int GetRestrictionGroup();
    int pad_0000[0x58 / 4];        // +0x0 unproven
    unsigned short restrictionKey; // +0x58 own, 1 files
};
