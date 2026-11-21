#include <vector>
#include <string>
namespace Renderer {
class SubmissionStage { public: void Submit(void*); };
class SubmissionGroup { public: std::vector<SubmissionStage*> unk0; std::vector<void*> unk10; std::wstring name; bool unk3c; void Render(void*); };
}
// FUNCTION: 0x0046EAA0
void Renderer::SubmissionGroup::Render(void* ctx) {
 if (!unk3c) return;
 unsigned count = unk0.size();
 SubmissionStage** begin;
 if (!unk0.empty()) begin = &*unk0.begin(); else begin = 0;
 for (unsigned i = 0; i < count; ++i) begin[i]->Submit(ctx);
}


