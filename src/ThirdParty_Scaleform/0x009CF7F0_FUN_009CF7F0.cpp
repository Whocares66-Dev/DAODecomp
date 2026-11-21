#include "GFxResource.h"
#include <new>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned int size);
};

class GColor {
public:
    unsigned int value;

    explicit GColor(unsigned int rgba) : value(rgba) {}
    GColor(const GColor& other) : value(other.value) {}
    static GColor __stdcall Blend(GColor a, GColor b, float t);
};

class GMatrix2D {
public:
    float M[2][3];
    void SetLerp(const GMatrix2D& first, const GMatrix2D& second, float t);
};

struct RefHandle {
    int flags;
    GFxResource* resource;
    RefHandle* Assign(const RefHandle& other);
};

class GFxGradientData;

struct GradientDispatch {
    void* unk0;
    void (__fastcall *release)(GFxGradientData*, int);
};

struct GradientStop {
    unsigned char ratio;
    GColor color;

    __forceinline GColor GetColor() const { return color; }
};

enum FillType {
    FillSolid = 0,
    FillGradient = 0x10,
    FillBitmap = 0x40
};

class GFxGradientData {
public:
    int unk0, unk4;
    union {
        GradientDispatch* unk8;
        unsigned int unk8Magic;
    };
    int unkC;
    unsigned char unk10, unk11;
    unsigned short unk12;
    GradientStop* unk14;
    float unk18;

    GFxGradientData(FillType kind, unsigned int count, unsigned char linear) throw();
    __forceinline GradientStop& operator[](unsigned int i) { return unk14[i]; }
    __forceinline unsigned short GetCount() const { return unk12; }
};

class FUN_009CF7F0_Object {
public:
    unsigned char type, flags;
    union {
        GFxGradientData* gradient;
        unsigned int rgba;
    };
    RefHandle handle;
    GMatrix2D matrix;

    __forceinline GColor GetColor() const { return GColor(rgba); }
    __forceinline void SetColor(const GColor& color) { rgba = color.value; }
    void FUN_009CF7F0(const FUN_009CF7F0_Object&, const FUN_009CF7F0_Object*, float);
};

__forceinline float Lerp(float a, float b, float t) {
    return a + t * (b - a);
}

// Interpolates solid colors, gradient stops, focal ratios, and fill matrices.
// FUNCTION: 0x009CF7F0
void FUN_009CF7F0_Object::FUN_009CF7F0(const FUN_009CF7F0_Object& a, const FUN_009CF7F0_Object* volatile pb, float t) {
    type = a.type;
    if (type == FillSolid) {
        const FUN_009CF7F0_Object& b = *pb;
        SetColor(GColor::Blend(a.GetColor(), b.GetColor(), t));
        return;
    }
    if (type & FillGradient) {
        GFxGradientData* second = pb->gradient;
        GFxGradientData* first = a.gradient;
        if (gradient)
            gradient->unk8->release(gradient, 0);

        void* mem = GMemory::Alloc(sizeof(GFxGradientData));
        GFxGradientData* result;
        if (mem) {
            // The allocator marks both words before the constructor initializes them.
            static_cast<GFxGradientData*>(mem)->unk4 = 0x56471e89;
            static_cast<GFxGradientData*>(mem)->unk8Magic = 0x9fe1234a;
            unsigned char linear = a.flags & 1;
            unsigned int count = first->unk12;
            FillType kind = static_cast<FillType>(a.type);
            result = new(mem) GFxGradientData(kind, count, linear);
        } else {
            result = 0;
        }
        gradient = result;
        if (result) {
            for (unsigned int i = 0; i < gradient->GetCount(); ++i) {
                float v = (*first)[i].ratio;
                float ratio = v + t * (static_cast<float>((*second)[i].ratio) - v);
                (*gradient)[i].ratio = static_cast<unsigned char>(ratio + 0.5);
                (*gradient)[i].color = GColor::Blend((*first)[i].GetColor(), (*second)[i].GetColor(), t);
            }
        }
        gradient->unk18 = Lerp(first->unk18, second->unk18, t);
        if (!handle.flags && handle.resource)
            handle.resource->Release();
        handle.flags = 0;
        handle.resource = 0;
    } else if (type & FillBitmap) {
        handle.Assign(a.handle);
    }
    matrix.SetLerp(a.matrix, pb->matrix, t);
}
