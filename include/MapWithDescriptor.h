#pragma once
// A map of string lists with the localized string that describes it (sizeof 0x38): constructor 0x00411280 takes the
// descriptor by value, destructor 0x00411340. The engine keeps eight of them as globals.
#include <stddef.h>
#include <map>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "LocString.h"

class MapWithDescriptor
{
  public:
    MapWithDescriptor(LocString descriptor); // 0x00411280
    ~MapWithDescriptor();                    // 0x00411340

    std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > entries; // +0x0
    char pad_000C[0x4];                                                        // +0xC nothing proves a field here
    LocString descriptor;                                                      // +0x10
};
typedef char MapWithDescriptor_off_descriptor[offsetof(MapWithDescriptor, descriptor) == 0x10 ? 1 : -1];
typedef char MapWithDescriptor_size[sizeof(MapWithDescriptor) == 0x38 ? 1 : -1];
