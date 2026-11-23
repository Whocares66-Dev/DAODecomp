#pragma once
namespace Gff4 { class StructReader; }

#include "Resources.h"

namespace Gff4 {
class ListReader {
public:
    unsigned int GetCount();
    StructReader GetStructElement(unsigned int index);
};
}

// AnimBase has RTTI as a class. Some earlier translations open it as a namespace.
#ifdef DAO_ANIMBASE_CLASS_DECLARED
class AnimBase::ClipEventsEntry {
#else
namespace AnimBase {
class ClipEventsEntry {
#endif
public:
    ~ClipEventsEntry();
    int GetEventTimeMs(int eventId);
    void* listData;
    void* listImage;
    unsigned int listImageSize;
    unsigned int listType;
    Resources resource;
    unsigned int animId;
    std::wstring name;
    unsigned char valid;
};
#ifndef DAO_ANIMBASE_CLASS_DECLARED
}
#endif
