// Candidate for 0x004FC2C0 Graphics::MaterialStateManager::SetState.

namespace Graphics {
class MaterialStateManager {
public:
    void BeginState(void* state);
    void ApplyState(void* state);
    void SetState(void* state);
};
}

// FUNCTION: 0x004FC2C0
void Graphics::MaterialStateManager::SetState(void* state)
{
    BeginState(state);
    ApplyState(state);
}
