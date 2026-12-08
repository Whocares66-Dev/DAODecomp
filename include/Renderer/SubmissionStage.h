#pragma once
#include "ECBase/ECString.h"
#include <string>
#include "ECBase/ECDynArray.h"
#include <stddef.h>

namespace Graphics
{
class IRenderableNode;
class MaterialSemantic;
}

namespace Renderer
{
class RenderContext;
class IAffinityDirective;
class ISubmissionOperation;
class ISubmissionSwitch;

// One stage of the render submission pipeline; constructor 0x00472280. Members
// proven up to +0x7C.
class SubmissionStage
{
  public:
    SubmissionStage();                                          // 0x00472280
    ~SubmissionStage();                                         // 0x00472410
    bool AcceptsNode(Graphics::IRenderableNode *item);                               // 0x00470920
    void AddAffinityDirective(IAffinityDirective *directive);    // 0x004723D0
    void AddOperation(ISubmissionOperation *op);                         // 0x00472370
    void ClearQueue();                                          // 0x004720B0
    void DestroyContents();                                     // 0x00472320
    void MergeAffinityDirective(IAffinityDirective *directive); // 0x004720C0
    bool RemoveNode(Graphics::IRenderableNode *item);                                // 0x00471670
    void SetRenderMode(int mode);                               // folded setter of +0x70 (0x0089AFA0)
    void Submit(RenderContext *ctx);                                     // 0x00471CB0
    void SubmitBatched(RenderContext *ctx);                     // 0x00470EB0
    void SubmitDefault(RenderContext *ctx);                     // 0x004709B0
    void SubmitDisabled();                                      // 0x00471270
    void SubmitMultipass(RenderContext *ctx);                   // 0x00470C00
    void SubmitPass(RenderContext *ctx);                        // 0x00471440
    void SetKeepCopy(bool keep);                                // 0x0046F080
    bool KeepsCopy() const;                                     // 0x0046F0A0
    void SetForceDraw(bool force);                              // 0x0046F0B0
    bool HasIncludes();                                         // 0x0046F0D0
    void SetCondition(ISubmissionSwitch *cond);                 // 0x0046F110
    bool GetFirstObjectMaterial(Graphics::MaterialSemantic **out); // 0x0046F700

    ECBase::ECDynArray<IAffinityDirective *> items0;         // +0x00
    ECBase::ECDynArray<Graphics::IRenderableNode *> items10; // +0x10
    ECBase::ECDynArray<ISubmissionOperation *> items20;      // +0x20
    ECBase::ECDynArray<ISubmissionOperation *> items30;      // +0x30
    ECBase::ECDynArray<ISubmissionOperation *> items40;      // +0x40
    ECBase::ECString name50;                                 // +0x50
    unsigned int stageFlags;                                          // +0x6C
    int renderMode;                                          // +0x70
    ISubmissionSwitch *submissionSwitch;                     // +0x74
    int passIndex;                                           // +0x78
};
typedef char chk_SubmissionStage_size[sizeof(SubmissionStage) == 0x7C ? 1 : -1];
typedef char chk_SubmissionStage_items10[offsetof(SubmissionStage, items10) == 0x10 ? 1 : -1];
typedef char chk_SubmissionStage_items40[offsetof(SubmissionStage, items40) == 0x40 ? 1 : -1];
typedef char chk_SubmissionStage_name50[offsetof(SubmissionStage, name50) == 0x50 ? 1 : -1];
typedef char chk_SubmissionStage_stageFlags[offsetof(SubmissionStage, stageFlags) == 0x6C ? 1 : -1];
typedef char chk_SubmissionStage_passIndex[offsetof(SubmissionStage, passIndex) == 0x78 ? 1 : -1];
} // namespace Renderer
