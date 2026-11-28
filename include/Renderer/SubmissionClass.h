#pragma once

#include <vector>

namespace Renderer
{
class SubmissionClass;
}

namespace Renderer
{
class SubmissionCondition
{
  public:
    virtual void Release(int freeMemory);
    SubmissionClass *owner;
};
} // namespace Renderer

namespace Renderer
{
class SubmissionClass
{
  public:
    void SetKeepCopy(bool keep);
    unsigned int rawbits() const
    {
        return unk6C;
    }
    bool KeepsCopy() const;
    void SetForceDraw(bool force);
    bool HasIncludes();
    void SetCondition(SubmissionCondition *cond);
    bool GetFirstObjectMaterial(void **out);
    char pad_0000[0x10];            // +0x0 unproven
    std::vector<void *> objects;    // +0x10 own, 1 files
    char pad_0020[0x4C];            // +0x20 unproven
    unsigned int unk6C;             // +0x6C own, 5 files
    int unk70;                      // +0x70 own, 1 files
    SubmissionCondition *condition; // +0x74 own, 1 files
};
} // namespace Renderer
