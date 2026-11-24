#pragma once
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
    ~ClipEventsEntry();
    int GetEventTimeMs(int eventId);
    void* listData;
    void* listImage;
    unsigned int listImageSize;
    unsigned int listType;
    Resources resource;
    unsigned int animId;
    ECBase::ECString name;
    unsigned char valid;
};
#ifndef DAO_ANIMBASE_CLASS_DECLARED
}
#endif
