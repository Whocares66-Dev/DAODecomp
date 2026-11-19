// Candidate for 0x004D5860 Resources::Release. Check: python tools/daocheck.py <this file>

namespace ECResMan {
class ResMan {
public:
    void ReleaseResource(void* resource);
};
ResMan* Manager();
}

class Resource;

class Resources {
public:
    Resource* resource;
    bool LockSource();
    bool UnlockSource();
    void Release();
};

// FUNCTION: 0x004D5860
void Resources::Release()
{
    if (resource != 0)
    {
        if (LockSource())
        {
            void* r = resource;
            ECResMan::Manager()->ReleaseResource(r);
            UnlockSource();
            resource = 0;
        }
    }
}
