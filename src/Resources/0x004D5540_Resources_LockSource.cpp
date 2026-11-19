namespace ECResMan {
class ResourceSource {
public:
    bool Lock(bool block);
};
}

class Resource {
public:
    int pad0[7];
    ECResMan::ResourceSource* source;
};

class Resources {
public:
    Resource* resource;
    int LockSource();
};

// FUNCTION: 0x004D5540
int Resources::LockSource()
{
    if (resource != 0)
    {
        ECResMan::ResourceSource* s = resource->source;
        if (s != 0)
        {
            if (s->Lock(false))
                return true;
        }
    }
    return false;
}
