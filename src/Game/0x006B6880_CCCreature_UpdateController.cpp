// Candidate for 0x006B6880 CCCreature::UpdateController.

#include <math.h>
#include <xmmintrin.h>

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
    static Vector3* Scale3(Vector3* out, const Vector3* v, float s);
};
namespace Math {
__declspec(align(16)) struct Vector4f { float x,y,z,w; };
struct CollisionOutputParameter;
}

class CCArea {
public:
    int WalkLine(const Vector3& start, const Vector3& end, const float& width, float height, Math::CollisionOutputParameter* collision);
};

#include <Physics/PhysicsControllerCapsule.h>

class CCObject {
public:
    virtual void vf00();
    void RefreshGroundCache();
    void SetPosition(const Math::Vector4f* pos, bool force);
};

class CAppearance {
public:
    char pad0[0x60];
    float radius;  // 0x60
};

class CCCreature : public CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual CCArea* GetArea();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual float GetHeight(bool useAppearance);

    void SyncPositionFromController();
    void SnapToGround(float* pos);
    void UpdateController(float dt, const Math::Vector4f* pos);

    char pad00[0x120 - 4];
    Math::Vector4f position;                       // 0x120
    char pad0[0x1B0 - 0x130];
    Math::Vector4f groundVector;           // 0x1B0
    char pad1[0x770 - 0x1C0];
    Physics::PhysicsControllerCapsule* physicsController;  // 0x770
    char pad2[0x788 - 0x774];
    float unk788;                        // 0x788
    char pad3[0x7B0 - 0x78C];
    CAppearance* appearance;               // 0x7B0
};

__forceinline __m128 Subtract(const __m128& a, __m128 b) { return _mm_sub_ps(a, b); }

// FUNCTION: 0x006B6880
void CCCreature::UpdateController(float dt, const Math::Vector4f* pos)
{
            struct Work {
                int reserved;
                union { float e; unsigned int flags; };
                float c;
                union { unsigned int out1c; float radius; };
                    Vector3 diff, gv;
                union { double zd; Vector3 nb; };
                Vector3 tmpO;
                } work;
    static unsigned char s_noControllerMove;
    if (physicsController != 0 && s_noControllerMove == 0)
    {
        if (!physicsController->GetCollision(1))
        {
            SetPosition(pos, false);
            return;
        }
        {
            *(__m128*)&work.diff = Subtract(*(const __m128*)pos, *(const __m128*)&position);
            work.diff.z = 0.0f;
            RefreshGroundCache();
            work.gv.x = groundVector.x;
            work.gv.y = groundVector.y;
            work.gv.z = groundVector.z;
            float& c = work.c;
            work.zd = (double)work.gv.z;
            c = (float)cos(1.0471967458724976);
            c = (float)((double)c + 0.0000009999999974752427);
            if (work.zd < (double)c)
            {
                c = (float)((double)dt * 5.0 + (double)unk788);
                unk788 = c;
                if (c > 20.0)
                    unk788 = 20.0f;
                if (unk788 > 0.01f)
                {
                    work.gv.z = 0.0f;
                    Vector3* nr = Vector3::Normalized(&work.nb, &work.gv);
                    float f = unk788;
                    _mm_store_ps((float*)&work.gv, _mm_load_ps((float*)nr));
                    Vector3* s2 = Vector3::Scale3(&work.gv, Vector3::Scale3(&work.nb, &work.gv, dt), unk788);
                    *reinterpret_cast<__m128*>(&work.diff) = _mm_add_ps(_mm_load_ps((float*)s2), *reinterpret_cast<const __m128*>(&work.diff));
                }
            }
            else
            {
                work.e = (float)(1.0 - (double)dt * 3.0);
                if ((double)work.e > (double)0.9f)
                    work.e = 0.9f;
                else if ((double)work.e < (double)0.1f)
                    work.e = 0.1f;
                unk788 = unk788 * work.e;
            }
            work.diff.z = -9.81f;
            work.flags = 0x2011134;
            physicsController->GetDebugPosition(&work.tmpO.x);
            physicsController->Move(&work.diff.x, 0x2011134, 0.001f, (unsigned char*)&work.out1c, 1.0f, &work.flags);
            if (physicsController->IsCollidingUp())
            {
                physicsController->SetPosition(&work.tmpO.x);
                physicsController->SetStepOffset(0.0f);
                physicsController->Move(&work.diff.x, 0x2011134, 0.001f, (unsigned char*)&work.out1c, 1.0f, &work.flags);
                physicsController->SetStepOffset(0.5f);
            }
            SyncPositionFromController();
            return;
        }
    }
    if (appearance != 0 && GetArea() != 0)
    {
        work.diff.x = pos->x;
        work.diff.y = pos->y;
        work.diff.z = pos->z;
        work.radius = appearance->radius;
        if (((CCArea*)GetArea())->WalkLine(*(const Vector3*)&position, work.diff, work.radius, GetHeight(0), 0) == 1)
        {
            SnapToGround(&work.diff.x);
            SetPosition((const Math::Vector4f*)&work.diff, false);
        }
    }
}

