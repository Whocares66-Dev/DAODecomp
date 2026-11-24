#pragma once
#include "GImage.h"
#include <windows.h>

#include "GRenderer.h"
#include "GImageInfoBaseImpl.h"

struct Handler;
class GImageInfo : public GImageInfoBaseImpl {
public:
    GImageInfo(GImage*, bool) throw();
    GImageInfo(void*, int, int, bool) throw();
    GImageInfo(void*, int, int);
    virtual ~GImageInfo() throw();

    // Primary vftable, after the deleting destructor.
    virtual UInt GetWidth() const;
    virtual UInt GetHeight() const;
    virtual GTexture* FUN_0090D460(GRenderer*);
    virtual void vf10();

    // Overrides of the secondary change-handler interface.
    virtual void vf04(int, int);
    virtual bool vf08(GRenderer*);

    void FUN_0090D3B0(void*);
    void SetTexture(void*, int, int);

    // Aliases preserve the access types used by the matched implementations.
    union { GImage* image; GImage* unk18; int* data; Handler* handler; volatile int raw18; }; // +0x18
    union { int width; int unk1C; }; // +0x1C
    union { int height; int unk20; int value; }; // +0x20
    union { bool unk24; volatile char raw24; }; // +0x24
};
