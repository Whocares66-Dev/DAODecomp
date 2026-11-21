#include <windows.h>

namespace Math {
class VectorUA4f {
public:
    VectorUA4f(float x, float y, float z, float w);
    VectorUA4f(const void* src);
    int pad[4];
};
class Vector4f {
public:
    int pad[4];
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    void resize(unsigned int newSize);
    int pad[4];
};
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class CSpeedTreeRT {
public:
    CSpeedTreeRT();
    virtual ~CSpeedTreeRT();
    int pad[0xf4 / 4];
    class SLightShaderParams {
    public:
        SLightShaderParams();
        int pad[0x20 / 4];
    };
};

namespace GraphicsStructures {
class SpeedTreeModel : public CSpeedTreeRT {
public:
    class KindGeometry {
    public:
        KindGeometry();
        ~KindGeometry();
        int pad[0x1c0 / 4];
    };
    SpeedTreeModel(int modelId, void* library);
    virtual ~SpeedTreeModel();
    void* library;
    int index;
    int pad0[(0x19c - 0x100) / 4];
    CSpeedTreeRT::SLightShaderParams light;
    unsigned int flags;
    float unk1C0;
    float unk1C4;
    std::wstring name;
    unsigned int modelId;
    int instanceCount;
    KindGeometry branch;
    KindGeometry frond;
    KindGeometry leafCard;
    KindGeometry leafMesh;
    KindGeometry billboard;
    unsigned int kindMask;
    float leafRockScalar;
    float leafRustleScalar;
    int field_0xAB8;
    int* field_0xABC;
    int* field_0xAC0;
    int* lodCounts;
    float cameraAzimuth;
    float alphaMultiplier;
    int pad1[(0xb90 - 0xad0) / 4];
    std::vector<Math::Vector4f> irradiance;
    void* currentGeometry;
    int selectedKind;
    int pad2[(0xbc8 - 0xba8) / 4];
    float treeScale;
    int treePosRaw[4];
    int pad3[(0xc5c - 0xbdc) / 4];
    Math::VectorUA4f color;
    int pad4[(0xc7c - 0xc6c) / 4];
    int branchDiffScaleRaw[4];
    int frondDiffScaleRaw[4];
    int leafMeshDiffScaleRaw[4];
    int leafCardDiffScaleRaw[4];
    float leafLightingAdjust;
    int pad5[(0xd10 - 0xcc0) / 4];
    float windMatrixOffset;
    int d14;
    int d18;
    int d1c;
    int d20;
    int d24;
    void* branchMaterial;
    void* frondMaterial;
    void* leafCardMaterial;
    void* leafMeshMaterial;
    void* selectedMaterial;
    std::vector<unsigned int> indexBuf;
    int d4c;
    int d50;
    int pad7;
    unsigned char d58;
    static int s_instanceCount;
};
}

// FUNCTION: 0x005355B0
GraphicsStructures::SpeedTreeModel::SpeedTreeModel(int modelId, void* lib)
    : library(lib), index(-1), irradiance(0), color(1.0f, 1.0f, 1.0f, 1.0f), branchMaterial(0), frondMaterial(0), leafCardMaterial(0), leafMeshMaterial(0), selectedMaterial(0), indexBuf(0)
{
    unk1C0 = -1.0f;
    unk1C4 = -1.0f;
    d4c = 0;
    leafRockScalar = 0.0f;
    d50 = 0;
    leafRustleScalar = 0.0f;
    d58 = 0;
    cameraAzimuth = 0.0f;
    flags = 0;
    this->modelId = modelId;
    alphaMultiplier = 1.0f;
    instanceCount = 0;
    kindMask = 0;
    field_0xAB8 = 0;
    field_0xABC = 0;
    field_0xAC0 = 0;
    lodCounts = 0;
    currentGeometry = 0;
    windMatrixOffset = 0.0f;
    treeScale = 0.0f;
    d14 = 0;
    d18 = 0;
    d1c = 0;
    d20 = 0;
    d24 = 0;
    int local[4];
    ((Math::VectorUA4f*)branchDiffScaleRaw)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)frondDiffScaleRaw)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)leafMeshDiffScaleRaw)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    ((Math::VectorUA4f*)leafCardDiffScaleRaw)->Math::VectorUA4f::VectorUA4f((const void*)&(((Math::VectorUA4f*)local)->Math::VectorUA4f::VectorUA4f(1.0f, 1.0f, 1.0f, 1.0f)));
    leafLightingAdjust = 0.0f;
    s_instanceCount = s_instanceCount + 1;
    irradiance.resize(0xc);
}
