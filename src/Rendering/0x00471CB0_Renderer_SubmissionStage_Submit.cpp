// Candidate for 0x00471CB0 Renderer::SubmissionStage::Submit.

class RenderObject {
public:
    virtual void vf00();
    virtual bool vf04();
};

namespace Renderer {
    class SubmissionStage {
    public:
        int pad0[0x1c];
        int unk70;
        RenderObject* unk74;
        void Submit(void* ctx);
        void SubmitMultipass(void* ctx);
        void SubmitBatched(void* ctx);
        void SubmitDisabled();
        void SubmitPass(void* ctx);
        void SubmitDefault(void* ctx);
    };
}

// FUNCTION: 0x00471CB0
void Renderer::SubmissionStage::Submit(void* ctx)
{
    if (unk74 == 0 || unk74->vf04()) {
        switch (unk70) {
        case 0:
            SubmitMultipass(ctx);
            return;
        case 3:
            SubmitBatched(ctx);
            return;
        case 1:
            SubmitDisabled();
            return;
        case 2:
            SubmitPass(ctx);
            return;
        default:
            SubmitDefault(ctx);
        }
    }
}
