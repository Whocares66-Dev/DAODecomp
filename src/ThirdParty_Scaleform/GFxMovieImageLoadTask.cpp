// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "GFxResource.h"
#include "GFxLoadStates.h"
#include "GFxMovieImageLoadTask.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

void *FUN_0090C680(File *, int, int, Log *, JPEG *, PNG *);

__forceinline GRefCountBaseImpl *OpenImage(File *file, const int &type, Log *log, JPEG *jpeg, PNG *png)
{
    return static_cast<GRefCountBaseImpl *>(FUN_0090C680(file, type, 1, log, jpeg, png));
}

// From src/ThirdParty_Scaleform/0x009143D0_FUN_009143D0.cpp
// FUNCTION: 0x009143D0
GFxMovieImageLoadTask::GFxMovieImageLoadTask(GRefCountBaseImpl *a, GRefCountBaseImpl *b, void *c, int d, int e) throw()
    : GFxLoaderTask(reinterpret_cast<UnkOwner *>(e), 0x20002)
{
    if (a)
        ((GFxResource *)a)->AddRef();
    unk1C = reinterpret_cast<Owner *>(a);
    if (b)
        ((GFxResource *)b)->AddRef();
    unk20 = reinterpret_cast<Owner2 *>(b);
    if (c)
        (**(void(__thiscall ***)(void *))((char *)c + 8))(c);
    file = static_cast<File *>(c);
    unk28 = d;
    _ReadWriteBarrier();
    imageResource = 0;
}

// From src/ThirdParty_Scaleform/0x00914440_FUN_00914440.cpp
// FUNCTION: 0x00914440
void GFxMovieImageLoadTask::vfunction2_for_GFxLoaderTask()
{
    GRefCountBaseImpl *image = 0;
    GRefCountBaseImpl *decoded =
        OpenImage(file, fileType, (Log *)loadStates->pLog.p, (JPEG *)loadStates->unk2C.p, (PNG *)loadStates->unk34.p);
    if (decoded)
    {
        ImageRequest info;
        const GFxLoaderTaskDetail::GPtr<GFxLoadStates> &states = loadStates;
        GRefCountBaseImpl *value = states->unk28.p;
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
        info.flag = *(bool *)&states->unk44 || states->unk20.p;
        image = static_cast<GRefCountBaseImpl *>(
            ((GFxImageCreator *)loadStates.Get()->unk10.p->unk18)->CreateImage(*(GUI::ImageCreateInfo *)&info));
        if (image)
        {
            void *storage = GMemory::Alloc(sizeof(GFxImageResource));
            GFxResource *resource =
                storage ? ::new (storage) GFxImageResource((GImageInfoBase *)image, GFxResource::Use_Bitmap) : 0;
            if (imageResource)
                imageResource->Release();
            imageResource = resource;
        }
    }

    GFxResource *resource = imageResource;
    if (resource)
    {
        Owner *owner = unk1C;
        int value = file->f6();
        owner->unk1C->FUN_0091C750(value, resource, 1);
        int other = unk1C->unk1C->unk24;
        FUN_009173F0_owner *target = unk20->unk1C;
        target->FUN_00918B60(unk1C->f13(), other);
        unk20->unk1C->FUN_009173F0(0x302);
    }
    else
    {
        unk20->unk1C->FUN_009173F0(4);
    }
    if (image)
        image->Release();
    if (decoded)
        decoded->Release();
}

typedef void(__fastcall *FileReleaseFn)(void *, int);

// Inlined into the deleting destructor 0x00915150: the image resource, the
// file, the two owners, then the loader task.
GFxMovieImageLoadTask::~GFxMovieImageLoadTask() throw()
{
    if (imageResource)
        imageResource->Release();
    if (file)
        (*(FileReleaseFn **)((char *)file + 8))[1](file, 0);
    if (unk20)
        ((GFxResource *)unk20)->Release();
    if (unk1C)
        ((GFxResource *)unk1C)->Release();
}
