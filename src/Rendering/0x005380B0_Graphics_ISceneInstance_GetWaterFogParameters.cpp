// Candidate for 0x005380B0 Graphics::ISceneInstance::GetWaterFogParameters. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Graphics {
class ISceneInstance {
public:
    int pad0[9];
    int waterFogParameters;
    void GetWaterFogParameters(void** outData, int* outSize);
};
}

// FUNCTION: 0x005380B0
void Graphics::ISceneInstance::GetWaterFogParameters(void** outData, int* outSize)
{
    *outData = &waterFogParameters;
    *outSize = 0x10;
}
