#include "GraphicsStructures/SpeedTreeLibrary.h"
#include "CSpeedTreeRT.h"

template<> ECBase::ECDynArray<Math::Float4>::ECDynArray(unsigned int count);
template<> ECBase::ECDynArray<float>::ECDynArray(unsigned int count);
template<> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int count);
template<> void std::vector<Math::Float4>::resize(unsigned int n);
template<> void std::vector<float>::resize(unsigned int n);

// FUNCTION: 0x005365C0
GraphicsStructures::SpeedTreeLibrary::SpeedTreeLibrary()
    : field1C(0.0f), windPhases(0), branchMesh(0), frondMesh(0), leafCardMesh(0), leafMeshMesh(0),
      models(0), field204(0)
{
    flags = 1;
    CSpeedTreeRT::SetTextureFlip(true);
    windPhases.resize(5);
    field204.resize(0x78);
    field218 = 0;
    for (unsigned int i = 0; i < 5; ++i) {
        unk160[i] = 0.0f;
        ((Math::VectorUA4f*)&unk174[i])->Math::VectorUA4f::VectorUA4f((const void*)&Math::VectorUA4f(0.0f, 0.0f, 0.0f, 0.0f));
        leafAngles[i].resize(0x14);
        windMatrices[i].resize(0x1c);
        windPhases[i] = (float)((float)i * (double)0.2f);
        for (unsigned int j = 0; j < 7; ++j) {
            ((Math::VectorUA4f*)&windMatrices[i][j * 4 + 0])->Math::VectorUA4f::VectorUA4f((const void*)&Math::VectorUA4f(1.0f, 0.0f, 0.0f, 0.0f));
            ((Math::VectorUA4f*)&windMatrices[i][j * 4 + 1])->Math::VectorUA4f::VectorUA4f((const void*)&Math::VectorUA4f(0.0f, 1.0f, 0.0f, 0.0f));
            ((Math::VectorUA4f*)&windMatrices[i][j * 4 + 2])->Math::VectorUA4f::VectorUA4f((const void*)&Math::VectorUA4f(0.0f, 0.0f, 1.0f, 0.0f));
            ((Math::VectorUA4f*)&windMatrices[i][j * 4 + 3])->Math::VectorUA4f::VectorUA4f((const void*)&Math::VectorUA4f(0.0f, 0.0f, 0.0f, 1.0f));
        }
    }
}
