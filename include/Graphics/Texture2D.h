#pragma once
#include "Graphics/TextureInternal.h"
#include "Graphics/LockedRect.h"

namespace Graphics
{

// 0x2C bytes. vftable 0x00AF8BD4 (23 slots), the IMemoryFootprint table at +4
// 0x00AF8BC4; constructor 0x00554790.
class Texture2D : public TextureInternal
{
  public:
    Texture2D();                 // 0x00554790
    virtual ~Texture2D();        // 0x005547D0
    virtual int GetWidth() = 0;  // slot 4
    virtual int GetHeight() = 0; // slot 5
    virtual int GetPool() = 0;   // slot 9
    virtual bool WriteLevel(void *src, int level,
                            int unused); // slot 12, 0x00554800
    virtual bool ReadRect(const tagRECT *rect, char *buffer, int level,
                          int unused); // slot 13, 0x005548C0
    virtual bool WriteRect(const tagRECT *rect, char *buffer, int level,
                           int unused); // slot 14, 0x00554A10
    virtual bool CopyRectFrom(Texture2D *source, const tagRECT *sourceRect, const tagRECT *destinationRect, int level,
                              int unused); // slot 15, 0x00554B10
    virtual bool LockTopLevel(int *width, int *height, int *pitch,
                              void **bits); // slot 16, 0x00554C50
    virtual bool UnlockTopLevel();          // slot 17, 0x005545C0
    virtual void LockLevel(int level, const tagRECT *rect, LockedRect *locked,
                           unsigned flags) = 0; // slot 21
    virtual void UnlockLevel(int level) = 0;    // slot 22

    void GetDynamicData(int level, const tagRECT *rect, LockedRect *locked); // 0x00554510

    void *systemCopy; // +0x24
    int lockedSpan;   // +0x28
};
} // namespace Graphics
