namespace ECResMan {
class ResourceSource {
public:
    bool Lock(bool block);
    bool Unlock();
};

class ResMan {
public:
    static void __stdcall ReleaseResource(void* resource);
};
}

class Resource {
public:
    void DropReference();
    int pad0[7];
    ECResMan::ResourceSource* source;
};

// FUNCTION: 0x004C5450
void __stdcall ECResMan::ResMan::ReleaseResource(void* resource) {
    Resource* r = (Resource*)resource;
    if (r) {
        ECResMan::ResourceSource* src = r->source;
        if (src && src->Lock(false)) {
            r->DropReference();
            src->Unlock();
        }
    }
}
