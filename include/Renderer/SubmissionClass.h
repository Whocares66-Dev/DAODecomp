#pragma once

#include <vector>

namespace Graphics
{
class MaterialSemantic;
}
namespace Renderer
{
class SubmissionClass;
class ISubmissionSwitch;
}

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
    void SetCondition(ISubmissionSwitch *cond);
    bool GetFirstObjectMaterial(Graphics::MaterialSemantic **out);
    char pad_0000[0x10];            // +0x0 unproven
    std::vector<void *> objects;    // +0x10
    char pad_0020[0x4C];            // +0x20 unproven
    unsigned int unk6C;             // +0x6C
    int unk70;                      // +0x70
    ISubmissionSwitch *condition;   // +0x74
};
} // namespace Renderer
