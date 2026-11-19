#include <windows.h>

namespace Umbra {
struct Vector3 { float x, y, z; };
class OBBModel {
public:
    static void* create(Vector3* a, Vector3* b);
};
}

namespace Renderer {
class EclipseUmbraScene {
public:
    int pad0[0x44];
    float unk110;
    float unk114;
    float unk118;
    float unk11C;
    float unk120;
    float unk124;
    float unk128;
    static void* __stdcall CreateObbModel(void* aabb);
};
}

// FUNCTION: 0x00466EB0
void* __stdcall Renderer::EclipseUmbraScene::CreateObbModel(void* aabb)
{
    Renderer::EclipseUmbraScene* s = (Renderer::EclipseUmbraScene*)aabb;
    Umbra::Vector3 lo, hi;
    hi.x = s->unk110;
    hi.y = s->unk114;
    hi.z = s->unk118;
    lo.x = s->unk120;
    lo.y = s->unk124;
    lo.z = s->unk128;
    return Umbra::OBBModel::create(&hi, &lo);
}
