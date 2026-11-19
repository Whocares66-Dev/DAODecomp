// Candidate for 0x0046BAF0 Renderer::LightState::ProvideLightParams. Check: python tools/daocheck.py <this file>

extern int g_materialApplyGeneration;

namespace Renderer {
class LightState {
public:
    int pad0[0x10];
    int lightParams[0x1bc / 4];
    int filledGeneration;
    void Fill(void* ambient);
    void ProvideLightParams(void* node, void** outData, unsigned int* outSize, void* ambient);
};
}

// FUNCTION: 0x0046BAF0
void Renderer::LightState::ProvideLightParams(void* node, void** outData, unsigned int* outSize, void* ambient)
{
    if (g_materialApplyGeneration != filledGeneration) {
        Fill(ambient);
    }
    *outData = lightParams;
    *outSize = 0xd0;
}
