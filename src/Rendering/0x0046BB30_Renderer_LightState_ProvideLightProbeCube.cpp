// Candidate for 0x0046BB30 Renderer::LightState::ProvideLightProbeCube.

extern int g_materialApplyGeneration;

namespace Renderer {
class LightState {
public:
    int pad0[0x10];
    int lightParams[0x1bc / 4];
    int filledGeneration;
    void Fill(void* ambient);
    void ProvideLightProbeCube(void** outData, unsigned int* outSize, void* ambient);
};
}

// FUNCTION: 0x0046BB30
void Renderer::LightState::ProvideLightProbeCube(void** outData, unsigned int* outSize, void* ambient)
{
    if (g_materialApplyGeneration != filledGeneration) {
        Fill(ambient);
    }
    *outData = (void*)&lightParams[(0x114 - 0x10 * 4) / 4];
    *outSize = 8;
}
