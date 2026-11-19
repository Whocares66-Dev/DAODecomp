namespace Renderer {

class FrameBufferEffect {
public:
    void UpdateDependencies(unsigned int flags);
private:
    void EnableDependencies();
    void ReleaseRequirements();
    void DetachFromRequirements();
};

}

// FUNCTION: 0x0045F870
void Renderer::FrameBufferEffect::UpdateDependencies(unsigned int flags) {
    if (flags & 1) {
        EnableDependencies();
    }
    if (flags & 2) {
        ReleaseRequirements();
    }
    if (flags & 4) {
        DetachFromRequirements();
    }
}
