#include "dao_vc8_intrin.h"
#include "GRenderer.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_WriteBarrier, _ReadWriteBarrier)

#include "gfx/GMatrix2D.h"
struct ResourceId { unsigned value; };

struct ReleaseObject;
struct ReleaseVtbl {
    void* unk00;
    void (__fastcall *release)(ReleaseObject*, int);
};

struct ReleaseObject {
    void* unk00[2];
    ReleaseVtbl* vtable;
};

struct PositionInfo {
    GRenderer::Cxform colorTransform;
    GMatrix2D matrix;
    volatile unsigned unk38;
    volatile float ratio;
    volatile unsigned depth;
    volatile ResourceId resourceId;
    volatile unsigned short clipDepth;
    volatile bool matrixFlag, colorFlag;
    ReleaseObject* volatile ref;

    PositionInfo* FUN_009175B0(ResourceId, unsigned, bool, const GRenderer::Cxform&,
                               bool, const GMatrix2D*, float, unsigned short, unsigned);
};

// Copies the display object's transforms and placement fields, then clears its reference.
// FUNCTION: 0x009175B0
PositionInfo* PositionInfo::FUN_009175B0(volatile ResourceId id, volatile unsigned newDepth,
                                         volatile bool hasColor, const GRenderer::Cxform& color,
                                         volatile bool hasMatrix, const GMatrix2D* volatile transform,
                                         float newRatio, volatile unsigned short newClipDepth,
                                         volatile unsigned field38) {
    const GMatrix2D* source = transform;
    union {
        bool color;
        unsigned short clipDepth;
        unsigned word;
    } placement;
    placement.color = hasColor;

    colorTransform = color;
    for (int j = 0; j < 5; ++j) {
        matrix.M_[0][j] = source->M_[0][j];
    }
    const float* __restrict lastComponent = &source->M_[1][2];
    bool matrixPresent = hasMatrix;
    static_cast<volatile GMatrix2D&>(matrix).M_[1][2] = *lastComponent;
    _WriteBarrier();

    unsigned idValue = id.value;
    ref = 0;
    matrixFlag = matrixPresent;
    unsigned depthValue = newDepth;
    ratio = newRatio;
    colorFlag = placement.color;
    placement.clipDepth = newClipDepth;
    depth = depthValue;
    resourceId.value = idValue;
    unsigned value38 = field38;
    clipDepth = placement.clipDepth;
    unk38 = value38;

    _ReadWriteBarrier();
    ReleaseObject* previous = ref;
    if (previous) {
        previous->vtable->release(previous, 0);
    }
    ref = 0;
    return this;
}
