namespace GMemory { void* __stdcall Alloc(unsigned); }
struct Image { virtual void unused(); virtual void* Load(const char*); };
struct Resource { int unk0, unk4; void** unk8; };
struct Wrapper { char pad[28]; Wrapper* FUN_00913D70(Resource*, int); };
struct Log { char pad[20]; };
void FUN_00913CB0(void*, const char*, ...);
Resource* FUN_00913AE0();
// Loads an image and wraps the resulting resource.
// FUNCTION: 0x00914E70
Wrapper* FUN_00914E70(const char* name, Image* loader, Log* log) {
    Resource* resource = loader ? (Resource*)loader->Load(name) : 0;
    if (!resource) {
        if (log) FUN_00913CB0((char*)log + 20, "Could not load user image \"%s\" - GFxImageLoader failed or not specified\n", name);
        resource = FUN_00913AE0();
    }
    Wrapper* result;
    if (resource) {
        Wrapper* p = (Wrapper*)GMemory::Alloc(28);
        if (p) result = p->FUN_00913D70(resource, 1);
        else result = 0;
    } else result = 0;
    if (resource) ((void (__fastcall *)(Resource*, int))resource->unk8[1])(resource, 0);
    return result;
}


