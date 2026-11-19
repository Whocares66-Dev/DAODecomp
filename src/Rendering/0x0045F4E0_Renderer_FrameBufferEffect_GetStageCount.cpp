// Candidate for 0x0045F4E0 Renderer::FrameBufferEffect::GetStageCount.

namespace Renderer {
class FrameBufferStage;

class FrameBufferEffect {
public:
    int GetStageCount() const;
private:
    int pad0[10];
    FrameBufferStage** stagesFirst;
    FrameBufferStage** stagesLast;
};
}

// FUNCTION: 0x0045F4E0
int Renderer::FrameBufferEffect::GetStageCount() const {
    FrameBufferStage** first = stagesFirst;
    if (first == 0) {
        return 0;
    }
    return (int)(stagesLast - first);
}
