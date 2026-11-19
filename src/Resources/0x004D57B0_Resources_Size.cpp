// Candidate for 0x004D57B0 Resources::Size.

class Resource {
public:
    int unk0[12];
    int size;
};

class Resources {
public:
    Resource* resource;
    bool LockSource();
    bool UnlockSource();
    int Size();
};

// FUNCTION: 0x004D57B0
int Resources::Size()
{
    int result = 0;
    if (LockSource())
    {
        result = resource->size;
        UnlockSource();
    }
    return result;
}
