#include <new>
#include "GFxResource.h"

struct Log;
struct JPEG;
struct PNG;
struct GRefCountBaseImpl;

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
};

struct File {
    virtual void f0();
    virtual const char* f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual int f6();
};

struct Image {
    struct RefOps {
        void (__thiscall *addRef)(Image*);
        void (__fastcall *release)(Image*, int);
    };
    int unk0, unk4;
    RefOps* unk8;
};

struct GFxImageResource : GFxResource {
    Image* unkC;
    int unk10, unk14, unk18;
    GFxImageResource(Image*, int) throw();
};

struct ImageRequest {
    int type, unk4, unk8;
    Image* decoded;
    int unk10;
    GRefCountBaseImpl* unk14;
    Log* log;
    JPEG* jpeg;
    PNG* png;
    bool flag;
};

struct GFxImageCreator {
    virtual void f0();
    virtual Image* load(ImageRequest*);
};

struct GFxLoadStates {
    char pad0[0x10];
    struct {
        char pad0[0x18];
        GFxImageCreator* creator;
    } *unk10;
    Log* log;
    int unk18, unk1C;
    GRefCountBaseImpl* unk20;
    int unk24;
    GRefCountBaseImpl* unk28;
    JPEG* jpeg;
    int unk30;
    PNG* png;
    int unk38, unk3C, unk40;
    bool unk44;
};

struct GFxMovieDataDef { struct LoadTaskData {
    char pad0[0x24]; int unk24;
    void FUN_0091C750(int, GFxResource*, int);
}; };

struct FUN_009173F0_owner {
    void FUN_009173F0(int);
    void FUN_00918B60(long, int);
};

template<class T> struct Ptr {
    T* p;
    __forceinline T* operator->() const { return p; }
    __forceinline T* Get() const { return p; }
};
struct GFxLoaderTask {
    virtual ~GFxLoaderTask();
    virtual void FUN_00914440();
    char pad4[0x14];
    Ptr<GFxLoadStates> loadStates;
};

struct GFxMovieImageLoadTask : GFxLoaderTask {
    struct Owner {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
        virtual void f12();
        virtual long f13();

        char pad4[0x18];
        GFxMovieDataDef::LoadTaskData* unk1C;
    } *unk1C;
    struct {
        char pad0[0x1C];
        FUN_009173F0_owner* unk1C;
    } *unk20;
    File* file;
    int fileType;
    GFxResource* imageResource;
    virtual void FUN_00914440();
};

void* FUN_0090C680(File*, int, int, Log*, JPEG*, PNG*);

__forceinline Image* OpenImage(File* file, const int& type, Log* log, JPEG* jpeg, PNG* png)
{
    return static_cast<Image*>(FUN_0090C680(file, type, 1, log, jpeg, png));
}

// Decodes an image, installs its resource, and reports the load status.
// FUNCTION: 0x00914440
void GFxMovieImageLoadTask::FUN_00914440()
{
    Image* image = 0;
    Image* decoded = OpenImage(file, fileType, loadStates->log, loadStates->jpeg, loadStates->png);
    if (decoded) {
        ImageRequest info;
        const Ptr<GFxLoadStates>& states = loadStates;
        GRefCountBaseImpl* value = states->unk28;
        info.type = 1;
        info.decoded = decoded;
        info.unk8 = 0;
        info.unk4 = 0;
        info.unk10 = 0;
        info.log = 0;
        info.jpeg = 0;
        info.png = 0;
        info.unk14 = value;
        info.flag = false;
        info.flag = states->unk44 || states->unk20;
        image = loadStates.Get()->unk10->creator->load(&info);
        if (image) {
            void* storage = GMemory::Alloc(sizeof(GFxImageResource));
            GFxResource* resource = storage ? new (storage) GFxImageResource(image, 1) : 0;
            if (imageResource)
                imageResource->Release();
            imageResource = resource;
        }
    }

    GFxResource* resource = imageResource;
    if (resource) {
        Owner* owner = unk1C;
        int value = file->f6();
        owner->unk1C->FUN_0091C750(value, resource, 1);
        int other = unk1C->unk1C->unk24;
        FUN_009173F0_owner* target = unk20->unk1C;
        target->FUN_00918B60(unk1C->f13(), other);
        unk20->unk1C->FUN_009173F0(0x302);
    } else {
        unk20->unk1C->FUN_009173F0(4);
    }
    if (image)
        image->unk8->release(image, 0);
    if (decoded)
        decoded->unk8->release(decoded, 0);
}
