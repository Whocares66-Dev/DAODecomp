#include <xmmintrin.h>
__declspec(align(16)) struct Vec3 { float x,y,z,w; Vec3():x(0),y(0),z(0) {} };
__declspec(align(16)) struct Matrix { float a[16]; };
struct Four { float x,y,z,w; };
namespace Math {
class CollisionObject { public: virtual ~CollisionObject() {} };
class AABB : public CollisionObject { public: AABB(); void Merge(float*,float*); int pad[(0x140-4)/4]; };
__declspec(align(16)) class Sphere { public: Sphere(); virtual ~Sphere() {} float pad[3]; float x,y,z,pad1,radius; };
class Vector4f { public: Vector4f():x(0),y(0),z(0) {} void* NormalizedW(float*); float x,y,z,w; };
class Matrix4x4f { public: static float* __cdecl MultiplyVector4(float*,float*,float*); };
}
namespace GraphicsStructures { class SpeedTreeForest { public: unsigned int GetModelGroupCount(); }; }
class IObjectNode { public:
virtual void vf0();
virtual void vf1();
virtual void vf2();
virtual void vf3();
virtual void vf4();
virtual void vf5();
virtual void vf6();
virtual void vf7();
virtual void vf8();
virtual void vf9();
virtual void vf10();
virtual void vf11();
virtual void vf12();
virtual void vf13();
virtual void vf14();
virtual void vf15();
virtual void vf16();
virtual void vf17();
virtual void vf18();
virtual void vf19();
virtual void vf20();
virtual void vf21();
virtual void vf22();
virtual void vf23();
virtual void vf24();
virtual void vf25();
virtual void vf26();
virtual void vf27();
virtual void vf28();
virtual void vf29();
virtual void vf30();
virtual void vf31();
virtual void vf32();
virtual bool vf84(); virtual void vf88(Math::Sphere*,Math::AABB*);
};
class IRenderable { public: virtual void vf00(); virtual void vf04(); virtual float* GetMatrix(); virtual void vf0c(); virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual int GetKind(); };
namespace Renderer {
class ICuller { public: virtual ~ICuller(); char pad[0x1c]; Math::AABB volume; };
class IGenericMeshFrustumCuller : public ICuller { public: bool MatchesCategory(void*); };
class CShadowCasterCuller : public IGenericMeshFrustumCuller { public: bool TestNode(IRenderable*); bool IsCasterCandidate(void*); bool IsSphereReachable(float*,float); };
}
// FUNCTION: 0x00A24E80
bool Renderer::CShadowCasterCuller::TestNode(IRenderable* node) {
    int kind = node->GetKind();
    Math::Vector4f center;
    bool result;
    bool merge = false;
    Vec3 minv, maxv;
    float radius;
    if (kind == 1) {
        IObjectNode* object = (IObjectNode*)((char*)node - 0x180);
        if (IsCasterCandidate(object)) {
        if (!object->vf84()) { result = true; goto done; }
        {
            Math::AABB box;
            Math::Sphere sphere;
            result = true;
            object->vf88(&sphere, &box);
            float* m = ((IRenderable*)((char*)object + 0x180))->GetMatrix();
            Four v, out;
            Matrix rows;
            *(__m128*)&rows.a[0] = *(__m128*)(m+0); v.x = sphere.x;
            *(__m128*)&rows.a[4] = *(__m128*)(m+4); v.y = sphere.y;
            *(__m128*)&rows.a[8] = *(__m128*)(m+8); v.z = sphere.z; v.w = 1.0f;
            *(__m128*)&rows.a[12] = *(__m128*)(m+12);
            center.NormalizedW(Math::Matrix4x4f::MultiplyVector4((float*)&out,rows.a,(float*)&v));
            radius = sphere.radius;
            char* p = *(char**)((char*)object+0x154);
            if (!MatchesCategory(p ? p+8 : 0)) {
                merge = true;
                minv.x=center.x-radius; minv.y=center.y-radius; minv.z=center.z-radius;
                maxv.x=center.x+radius; maxv.y=center.y+radius; maxv.z=center.z+radius;
            }
        }
        } else return false;
    } else if (kind == 11) {
        if (!((GraphicsStructures::SpeedTreeForest*)node)->GetModelGroupCount()) goto failed;
        radius = *(float*)((char*)node+0x130);
        *(__m128*)&center = *(__m128*)((char*)node+0x120);
        merge = true;
        minv.x=center.x-radius; minv.y=center.y-radius; minv.z=center.z-radius;
        maxv.x=center.x+radius; maxv.y=center.y+radius; maxv.z=center.z+radius;
    } else { result = true; goto done; }
    result = IsSphereReachable(&center.x,radius);
    if (merge && result) volume.Merge(&minv.x,&maxv.x);
done:
    return result;
failed:
    return false;
}


