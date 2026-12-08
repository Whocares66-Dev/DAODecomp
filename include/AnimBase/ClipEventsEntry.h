#pragma once

#include <stddef.h>
#include "Gff4/ListReader.h"
#include "Resources.h"

// AnimBase has RTTI as a class. Some earlier translations open it as a
// namespace.
#ifdef DAO_ANIMBASE_CLASS_DECLARED
class AnimBase::ClipEventsEntry
{
#else
namespace AnimBase
{
class ClipEventsEntry
{
#endif
  public:
    ClipEventsEntry(const ECBase::ECString &clipName,
                    unsigned int id); // 0x00A385B0
    ~ClipEventsEntry();               // 0x00A38550
    int GetEventTimeMs(int eventId);  // 0x00A38780
    Gff4::ListReader events;          // +0x00
    Resources resource;               // +0x10
    unsigned int animId;              // +0x14
    ECBase::ECString name;            // +0x18
    unsigned char valid;              // +0x34
};
#ifndef DAO_ANIMBASE_CLASS_DECLARED
}
#endif
