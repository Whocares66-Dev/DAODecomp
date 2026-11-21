#include <windows.h>
#include <new>

namespace Umbra {
class ReferenceCount {
public:
    void release();
    void* getUserPointer();
};
class Cell {
public:
    static Cell* create();
    void setCellToWorldMatrix(void* m);
};
class Camera {
public:
    static Camera* create();
    void setBitMask(int mask);
    void setCell(Cell* cell);
    void setCameraToCellMatrix(void* m);
};
class SphereModel {
public:
    static SphereModel* create(void* center, float radius);
};
}

namespace std {
template <class T>
struct vector {
    vector() {}
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

void* operator_new(unsigned int size);

namespace Math {
namespace Matrix4x4f {
void* __cdecl GetIdentity();
}
}

namespace Graphics {
unsigned __int64 ParseMaterialCategory(const wchar_t* name);
}

struct Mat4 {
    int v[16];
};

struct V3 {
    float x;
    float y;
    float z;
};

namespace Renderer {

class VirtualObject {
public:
    virtual ~VirtualObject();
};

class EclipseUmbraCommander {
public:
    EclipseUmbraCommander(void* owner);
    int pad[16];
};

class EclipseUmbraScene {
public:
    EclipseUmbraScene(void* scene);
    virtual ~EclipseUmbraScene();
    virtual void SetMeshObjectsUmbraProperty0(bool value);
    int pad0[3];
    void* unk10;
    VirtualObject* unk14;
    Umbra::ReferenceCount* unk18;
    Umbra::ReferenceCount* unk1C;
    Umbra::ReferenceCount* unk20;
    Umbra::Camera* unk24;
    int unk28;
    Umbra::ReferenceCount* unk2C;
    volatile float unk30;
    float unk34;
    float unk38;
    int pad3C;
    unsigned int unk40;
    unsigned int unk44;
    float unk48;
    unsigned char unk4C;
    unsigned char unk4D;
    char pad4E[2];
    std::vector<void*> unk50;
    std::vector<void*> unk60;
    int unk70;
    static unsigned __int64 s_nonOpaquePassMask;
};
}

unsigned __int64 Renderer::EclipseUmbraScene::s_nonOpaquePassMask;

// FUNCTION: 0x00467750
Renderer::EclipseUmbraScene::EclipseUmbraScene(void* scene)
    : unk30(0.0f), unk34(0.0f), unk38(0.0f), unk10(scene), unk48(1.0f),
      unk4C(1), unk4D(0), unk50(0), unk60(0), unk70(0)
{
    unk14 = (VirtualObject*)new EclipseUmbraCommander(this);
    unk18 = (Umbra::ReferenceCount*)Umbra::Cell::create();
    unk1C = (Umbra::ReferenceCount*)Umbra::Cell::create();
    unk20 = (Umbra::ReferenceCount*)Umbra::Cell::create();
    unk24 = Umbra::Camera::create();
    unk24->setBitMask(1);
    unk24->setCell((Umbra::Cell*)unk18);
    V3 center;
    center.z = 0.0f;
    center.y = 0.0f;
    center.x = 0.0f;
    Mat4 m = *(Mat4*)Math::Matrix4x4f::GetIdentity();
    unk24->setCameraToCellMatrix(&m);
    ((Umbra::Cell*)unk18)->setCellToWorldMatrix(&m);
    unk2C = (Umbra::ReferenceCount*)Umbra::SphereModel::create(&center, 1.0f);
    unk40 = 0;
    unk44 = 0;
    unsigned __int64 r = Graphics::ParseMaterialCategory(L"3dgui");
    unk40 |= (unsigned int)r;
    unk44 |= (unsigned int)(r >> 32);
    s_nonOpaquePassMask = 0;
    r = Graphics::ParseMaterialCategory(L"3dgui");
    s_nonOpaquePassMask |= r;
    r = Graphics::ParseMaterialCategory(L"transparent");
    s_nonOpaquePassMask |= r;
    r = Graphics::ParseMaterialCategory(L"PunchThrough");
    s_nonOpaquePassMask |= r;
}
