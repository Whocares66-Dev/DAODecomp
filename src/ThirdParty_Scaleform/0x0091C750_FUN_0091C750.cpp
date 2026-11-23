#include "GRefCountBase.h"
#include "GFxResource.h"
#include <new>
// The placement header declares its own GRenderer to expose Cxform.
namespace Rendering {
#include "GRenderer.h"
}
#include "GFxPlaceObject2.h"  // verified class header (tools/adopt.py)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace GMemory {
    void* __stdcall Alloc(unsigned bytes);
}

struct Key {
    unsigned value;
    __forceinline Key(unsigned v) : value(v) {}
};

class GFxShapeWithStyles {
public:
    GFxShapeWithStyles(unsigned flags);
    void FUN_0094CF30(GFxResource* image, int bitmapMode);
    char pad0[0x88];
};

class __declspec(novtable) GFxCharacterDef : public GFxResource {
public:
    Key unkC;
    __forceinline GFxCharacterDef() throw() : unkC(0x40000) {
        _ReadWriteBarrier();
    }
};

class __declspec(novtable) GFxShapeBaseCharacterDef : public GFxCharacterDef {};

class GFxShapeCharacterDef : public GFxShapeBaseCharacterDef {
public:
    GFxShapeWithStyles shape;
    virtual int vf08();
    __forceinline GFxShapeCharacterDef() throw() : shape(0x1fe2) {}
    static __forceinline void* operator new(unsigned bytes) throw() {
        return GMemory::Alloc(bytes);
    }
    void FUN_0094D0A0(GFxResource* image, int bitmapMode);
};

void GFxShapeCharacterDef::FUN_0094D0A0(GFxResource* image, int bitmapMode) {
    shape.FUN_0094CF30(image, bitmapMode);
}

class GLock {
public:
    char pad0[0x14];
    void Lock();
    void Unlock();
};

struct PlacementValues {
    GRenderer::Cxform color;
    GMatrix2D matrix;
    unsigned unk38;
    float unk3C;
    int unk40;
    Key unk44;
    unsigned short unk48;
    unsigned char unk4A, unk4B;
    Ref* unk4C;

    PlacementValues(Key id, int depth, bool flag, const GRenderer::Cxform& color,
                    bool useMatrix, const GMatrix2D& matrix, float ratio,
                    unsigned short clipDepth, int finalValue);
    __forceinline void ClearReference() {
        if (unk4C) unk4C->vt->release(unk4C, 0);
    }
};

struct __declspec(novtable) ImagePlacement : GFxPlaceObject2 {
    __forceinline ImagePlacement() throw() {}
    void FUN_009536C0(const PlacementValues& values);
};

struct PlacementBlock {
    GFxPlaceObject2* tag;
    ImagePlacement placement;
};

class ArrayData {
public:
    struct Frame {
        PlacementBlock* tags;
        unsigned count;
    }* data;
    unsigned size, capacity;
    void FUN_004172D0(unsigned count);
};

class FUN_00917220 {
public:
    unsigned unk0, unk4;
    unsigned* head;
    unsigned* Add(unsigned size);
};

class GFxMovieDataDef {
public:
    class LoadTaskData {
    public:
        char pad0[0x10];
        FUN_00917220 allocator;
        char pad1C[8];
        int unk24;
        char pad28[0x18];
        unsigned unk40;
        char pad44[0xa0];
        GLock lock;
        ArrayData frames, initActions;
        int unk110;
        void FUN_0091BB70(Key id, GFxResource* resource);
        void FUN_00917260(int first, int second);
        void FUN_0091C750(int source, GFxResource* image, int bitmapMode);
    };
};

// Registers the image and its shape and places the shape in the first frame.
// FUNCTION: 0x0091C750
void GFxMovieDataDef::LoadTaskData::FUN_0091C750(int source, GFxResource* image, int bitmapMode) {
    unk24 = source;
    FUN_0091BB70(0, image);
    GFxShapeCharacterDef* shape = new GFxShapeCharacterDef;
    shape->FUN_0094D0A0(image, bitmapMode);
    Key* id = reinterpret_cast<Key*>(reinterpret_cast<ULONG_PTR>(shape) + offsetof(GFxShapeCharacterDef, unkC));
    *id = 1;
    FUN_0091BB70(1, shape);

    lock.Lock();
    const unsigned count = unk40;
    ArrayData* first = &frames;
    first->FUN_004172D0(count);
    const unsigned initActionCount = unk40;
    initActions.FUN_004172D0(initActionCount);
    unk110 = 0;
    PlacementBlock* block = reinterpret_cast<PlacementBlock*>(allocator.Add(sizeof(PlacementBlock)));
    if (block) {
        ImagePlacement* place = &block->placement;
        if (place) new(place) ImagePlacement;
        GMatrix2D matrix;
        matrix.SetIdentity();
        PlacementValues values(1, 1, false, GRenderer::Cxform(), true, matrix, 0.0f, 0, 0);
        place->FUN_009536C0(values);
        block->tag = place;
        first->data[0].tags = block;
        first->data[0].count = 1;
        values.ClearReference();
    }
    lock.Unlock();
    FUN_00917260(unk40, 2);
    if (shape) shape->Release();
}

