// Candidate for 0x004D5570 Resources::UnlockSource.

namespace ECResMan {
class ResourceSource {
public:
    bool Unlock();
};
}

class Resource {
public:
    char pad0[0x1c];
    ECResMan::ResourceSource* source;
};

class Resources {
public:
    Resource* resource;
    int UnlockSource();
};

// FUNCTION: 0x004D5570
int Resources::UnlockSource()
{
    if (resource != 0)
    {
        if (resource->source != 0)
        {
            if (resource->source->Unlock())
                return 1;
        }
    }
    return 0;
}
