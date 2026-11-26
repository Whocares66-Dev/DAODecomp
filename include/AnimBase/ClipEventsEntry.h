#pragma once

#include <stddef.h>
#include "Gff4/ListReader.h"
#include "Resources.h"

// AnimBase has RTTI as a class. Some earlier translations open it as a namespace.
#ifdef DAO_ANIMBASE_CLASS_DECLARED
class AnimBase::ClipEventsEntry {
#else
namespace AnimBase {
class ClipEventsEntry {
#endif
public:
    ClipEventsEntry(const ECBase::ECString& clipName, unsigned int id);  // 0x00A385B0
    ~ClipEventsEntry();                                                  // 0x00A38550
    int GetEventTimeMs(int eventId);                                     // 0x00A38780
    void* listData;                                                      // +0x00
    void* listImage;                                                     // +0x04
    unsigned int listImageSize;                                          // +0x08
    unsigned int listType;                                               // +0x0C
    Resources resource;                                                  // +0x10
    unsigned int animId;                                                 // +0x14
    ECBase::ECString name;                                               // +0x18
    unsigned char valid;                                                 // +0x34
};
#ifndef DAO_ANIMBASE_CLASS_DECLARED
}
#endif

typedef char ClipEventsEntry_resource_at_0x10[offsetof(AnimBase::ClipEventsEntry, resource) == 0x10 ? 1 : -1];
typedef char ClipEventsEntry_animId_at_0x14[offsetof(AnimBase::ClipEventsEntry, animId) == 0x14 ? 1 : -1];
typedef char ClipEventsEntry_name_at_0x18[offsetof(AnimBase::ClipEventsEntry, name) == 0x18 ? 1 : -1];
typedef char ClipEventsEntry_valid_at_0x34[offsetof(AnimBase::ClipEventsEntry, valid) == 0x34 ? 1 : -1];
typedef char ClipEventsEntry_size_must_be_0x38[sizeof(AnimBase::ClipEventsEntry) == 0x38 ? 1 : -1];
