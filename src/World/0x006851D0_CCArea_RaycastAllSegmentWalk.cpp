#include <windows.h>
#include <xmmintrin.h>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

// Aligned storage for the raycast's XYZ copy and SIMD output.
namespace RaycastWalk {
__declspec(align(16)) struct Vector3 : ::Vector3 {
    float w;
    void* CopyXYZ(void* src);
};
}
typedef RaycastWalk::Vector3 SegmentVector;

struct Pos3 {
    float x, y, z;
};

using Math::CollisionOutputParameter;

struct HitInfo {
    int pad0;
    unsigned flags;    // +4
    Pos3 pos;          // +8
    Pos3 normal;       // +0x14
    int unk20;
    int unk24;
    int pad28[6];
    int unk40;
    int unk44;
};

extern CollisionOutputParameter g_collisionOutputParameter;
namespace std {
template<> __forceinline unsigned vector<CollisionOutputParameter>::size() const { return first ? last - first : 0; }
template<> vector<CollisionOutputParameter>::~vector();
template<> CollisionOutputParameter& vector<CollisionOutputParameter>::operator[](unsigned);
}

__forceinline CollisionOutputParameter* GetHit(std::vector<CollisionOutputParameter>& hits, unsigned i) {
    return hits.first && i < hits.size() ? hits.first + i : &g_collisionOutputParameter;
}

struct Frame {
    std::vector<CollisionOutputParameter> hits;
    SegmentVector vv;
    __forceinline Frame() : hits(0) {}
};
extern CollisionOutputParameter g_collisionOutputParameter;

class PhysicsScene {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int RaycastAll(void* out, __m128* a, __m128* b, int flags, int x, int y);
};

class CCArea {
public:
    int pad0[0x62C / 4];
    Graphics::ISceneInstance* scene;

    bool RaycastAllSegmentWalk(__m128* a, __m128* b, __m128* outA, __m128* outB, HitInfo* info);
};

// FUNCTION: 0x006851D0
bool CCArea::RaycastAllSegmentWalk(__m128* a, __m128* b, __m128* outA, __m128* outB, HitInfo* info)
{
    *outA = *a;
    *outB = *b;
    if (scene == 0) return true;
    PhysicsScene* ps = (PhysicsScene*)scene->GetPhysicsScene(0);
    if (ps == 0) return true;
    Frame frame;
    std::vector<CollisionOutputParameter>& hits = frame.hits;
    ps->RaycastAll(&hits, a, b, 0x24, 0, 0);
    if (hits.size() != 0) {
        unsigned count = hits.size();
        unsigned idx = count - 1;
        CollisionOutputParameter* p = GetHit(hits, 0);
        Pos3 tmp;
        SegmentVector& vv = frame.vv;
        SegmentVector* v = &vv;
        tmp.x = p->f8;
        tmp.y = p->fC;
        tmp.z = p->f10;
        v->CopyXYZ(&tmp);
        *outA = *(__m128*)&vv;

        p = hits.first;
        if (p) {
            unsigned n = hits.last - p;
            if (idx < n) p += idx;
            else p = &g_collisionOutputParameter;
        } else p = &g_collisionOutputParameter;
        tmp.x = p->f8;
        tmp.y = p->fC;
        tmp.z = p->f10;
        v->CopyXYZ(&tmp);
        *outB = *(__m128*)&vv;

        if (info != 0) {
            CollisionOutputParameter* e = &hits[0];
            tmp.x = e->f8;
            tmp.y = e->fC;
            tmp.z = e->f10;
            v->CopyXYZ(&tmp);
            info->pos.x = v->x;
            info->pos.y = v->y;
            info->pos.z = v->z;
            *(volatile unsigned*)&info->flags |= 1;
            e = &hits[0];
            tmp.x = e->f14;
            tmp.y = e->f18;
            tmp.z = e->f1C;
            v->CopyXYZ(&tmp);
            info->normal.x = v->x;
            info->normal.y = v->y;
            info->normal.z = v->z;
            *(volatile unsigned*)&info->flags |= 2;
            info->unk20 = hits[0].i20;
            info->flags |= 4;
            int value = hits[0].i24;
            info->flags |= 8;
            info->unk24 = value;
            info->unk40 = 1;
            info->unk44 = 1;
        }
        return false;
    }
    return true;
}

