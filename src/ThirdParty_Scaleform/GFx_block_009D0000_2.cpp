// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMesh.h"
#include "gfx/GFxScale9Grid.h"

// From src/ThirdParty_Scaleform/0x009D07F0_FUN_009D07F0.cpp
// FUNCTION: 0x009D07F0
void GFxMeshSet::SetScale9GridKey(const Float *key, GFxCharacter *inst)
{
    if (Scale9GridKey == 0)
        Scale9GridKey = (Float *)GALLOC(sizeof(Float) * GFxScale9GridInfo::KeySize);
    for (UInt i = 0; i < GFxScale9GridInfo::KeySize; ++i)
        Scale9GridKey[i] = key[i];
    pInstance = inst;
}

// From src/ThirdParty_Scaleform/0x009D19D0_FUN_009D19D0.cpp
// FUNCTION: 0x009D19D0 std::garray<GFxTexture9Grid>::resize_impl
template void GTL::garray<GFxTexture9Grid>::resize_impl(size_t newSize);

// From src/ThirdParty_Scaleform/0x009D1C70_FUN_009D1C70.cpp
// FUNCTION: 0x009D1C70
GFxCachedStroke::GFxCachedStroke() : Vertices(GRenderer::Vertex_None, 0)
{
    CachedWidth = -4.0f;
    pCachedMesh = 0;
    CachedStrokeMatrixSx = 0.0f;
    CachedScaleFlag = false;
    EdgeAADisabled = false;
    CachedStrokeMatrixSy = 0.0f;
    UsedStrokerAA = false;
    EdgeAA = false;
    AllowCxformAddAlpha = false;
    Style = -1;
}
