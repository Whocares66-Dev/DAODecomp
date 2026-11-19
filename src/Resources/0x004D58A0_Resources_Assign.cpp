class Resource {
public:
    int pad0[7];
    void AddReference();
};

class Resources {
public:
    Resource* resource;
    bool LockSource();
    bool UnlockSource();
    void Release();
    void Assign(void* other);
};

// FUNCTION: 0x004D58A0
void Resources::Assign(void* other)
{
    if (*(Resource**)other != resource)
    {
        if (resource != 0)
            Release();
        resource = *(Resource**)other;
        if (LockSource())
        {
            resource->AddReference();
            UnlockSource();
        }
    }
}
