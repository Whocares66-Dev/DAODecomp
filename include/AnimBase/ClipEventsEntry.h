#pragma once

namespace std {
struct wstring {
    char storage[0x1c];
    ~wstring();
};
}

class Resources {
public:
    char storage[4];
    ~Resources();
};

namespace Gff4 {
class TemplateView {
public:
    int pad0[4];
    void* GetFieldByIndex(int index);
};
class StructReader {
public:
    void* image;
    unsigned int imageSize;
    unsigned int typeIndex;
    void* dataPtr;
    TemplateView GetTemplateView();
    int ReadDword(void* field, unsigned int* value);
    double ReadDouble(void* field, double* default_);
};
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
