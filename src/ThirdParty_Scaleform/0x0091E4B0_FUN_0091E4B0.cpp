namespace GMemory { void* __stdcall Alloc(unsigned); }
class GRefCountBaseImpl { public: void AddRef(); };
class GFxResource : public GRefCountBaseImpl { public: void Release(); GFxResource* FUN_00913D70(void*, int); };
struct GFxImageResourceCreator {
    bool FUN_0091E4B0(GFxResource**, GFxResource**, void*);
};
struct Data { char pad0[0x10]; void* p10; int p14; char pad18[8]; int p20; char pad24[4]; int p28,p2c; char pad30[4]; int p34; char pad38[12]; char p44; };
struct Args { int a,b,c; GFxResource** out; int d,e,f,g,h; bool i; };
struct Image { char pad[8]; void (**vtable)(); };
struct Loader { virtual void f0(); virtual Image* Load(Args*); };
// Creates an image resource using the loader and assigns it to the output.
// FUNCTION: 0x0091E4B0
bool GFxImageResourceCreator::FUN_0091E4B0(GFxResource** out, GFxResource** unused, void* data0) {
    Data* data = (Data*)data0;
    Args args;
    args.out = out;
    args.e = data->p28;
    args.f = data->p14;
    args.a = 1; args.c = 0; args.b = 0; args.d = 0;
    args.g = data->p2c;
    args.h = data->p34;
    args.i = data->p44 || data->p20 != 0;
    Loader* loader = *(Loader**)((char*)data->p10 + 0x18);
    if (!loader) return false;
    Image* image = loader->Load(&args);
    if (!image) return false;
    GFxResource* resource = (GFxResource*)GMemory::Alloc(0x1c);
    if (resource) resource = resource->FUN_00913D70(image, 1);
    if (!resource) {
        ((void (__fastcall *)(Image*, int))image->vtable[1])(image, 0);
        return false;
    }
    {
        resource->AddRef();
        GFxResource** result = unused;
        if (*result) (*result)->Release();
        *result = resource;
        resource->Release();
        ((void (__fastcall *)(Image*, int))image->vtable[1])(image, 0);
        return true;
    }
}



