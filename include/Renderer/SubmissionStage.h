#pragma once
#include <string>
#include <vector>
#include <stddef.h>

namespace Renderer {
class AffinityDirective;
class RenderContext;
class RenderItem;
class RenderObject;

// One stage of the render submission pipeline; constructor 0x00472280. Members proven up to +0x7C.
class SubmissionStage {
public:
    SubmissionStage();  // 0x00472280
    ~SubmissionStage();  // 0x00472410
    bool AcceptsNode(void* item);  // 0x00470920
    void AddAffinityDirective(AffinityDirective* directive);  // 0x004723D0
    void AddOperation(unsigned int op);  // 0x00472370
    void ClearQueue();  // 0x004720B0
    void DestroyContents();  // 0x00472320
    void MergeAffinityDirective(unsigned int directive);  // 0x004720C0
    bool RemoveNode(void* item);  // 0x00471670
    void Submit(void* ctx);  // 0x00471CB0
    void SubmitBatched(RenderContext* ctx);  // 0x00470EB0
    void SubmitDefault(RenderContext* ctx);  // 0x004709B0
    void SubmitDisabled();  // 0x00471270
    void SubmitMultipass(RenderContext* ctx);  // 0x00470C00
    void SubmitPass(void* ctx);  // 0x00471440

    char pad_0000[0x4];
    AffinityDirective** begin4;  // +0x4
    AffinityDirective** end8;  // +0x8
    char pad_000C[0x4];
    std::vector<RenderItem*> items10;  // +0x10
    std::vector<RenderItem*> items20;  // +0x20
    std::vector<RenderItem*> items30;  // +0x30
    std::vector<unsigned int> items40;  // +0x40
    std::wstring name50;  // +0x50
    int unk6c;  // +0x6C
    int unk70;  // +0x70
    RenderObject* unk74;  // +0x74
    int unk78;  // +0x78
};
typedef char chk_SubmissionStage_items10[offsetof(SubmissionStage, items10) == 0x10 ? 1 : -1];
typedef char chk_SubmissionStage_items40[offsetof(SubmissionStage, items40) == 0x40 ? 1 : -1];
typedef char chk_SubmissionStage_name50[offsetof(SubmissionStage, name50) == 0x50 ? 1 : -1];
typedef char chk_SubmissionStage_unk6c[offsetof(SubmissionStage, unk6c) == 0x6C ? 1 : -1];
typedef char chk_SubmissionStage_unk78[offsetof(SubmissionStage, unk78) == 0x78 ? 1 : -1];
}
