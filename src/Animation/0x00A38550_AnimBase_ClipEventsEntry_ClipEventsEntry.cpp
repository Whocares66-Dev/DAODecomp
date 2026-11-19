// Candidate for 0x00A38550 AnimBase::ClipEventsEntry::~ClipEventsEntry.

namespace std {
struct wstring {
    ~wstring();
};
}

class Resources {
public:
    ~Resources();
};

namespace AnimBase {
class ClipEventsEntry {
public:
    ~ClipEventsEntry();
    void* listData;
    void* listImage;
    unsigned int listImageSize;
    unsigned int listType;
    Resources resource;
    unsigned int animId;
    std::wstring name;
    unsigned char valid;
};
}

// FUNCTION: 0x00A38550
AnimBase::ClipEventsEntry::~ClipEventsEntry()
{
}
