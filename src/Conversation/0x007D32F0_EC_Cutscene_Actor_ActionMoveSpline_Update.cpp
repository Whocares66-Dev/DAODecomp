// Candidate for 0x007D32F0 EC::Cutscene::Actor::ActionMoveSpline::Update. Check: python tools/daocheck.py <this file>
#include <xmmintrin.h>
#include <intrin.h>
__forceinline double TimeValue(const volatile float& x) { double t = x; return t; }

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
};

typedef Vector3 Vec4;

struct Quaternion {
    float x, y, z, w;
    static Vector3* RotateVector(Vector3* out, const Quaternion* q, const Vector3* v);
};

namespace EC {
namespace Cutscene {
class Curve {
public:
    float SlopeAt(float t);
};
}
}

void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    void* allocator;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int Count() const { if (!first) return 0; return (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
void __cdecl _invalid_parameter_noinfo();

namespace EC {
namespace Cutscene {
class Actor {
public:
    class Action;
    class ActionMoveSpline;
    int pad0[0x70 / 4];
    Vec4 travelSlope;        // +0x70
    int pad1[(0xe0 - 0x80) / 4];
    Vec4 originPos;          // +0xe0
    Quaternion originOri;    // +0xf0
    void SetStagePlace(const Vec4* localPosition, int flag);
};
class Actor::Action {
public:
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    float EvalCurve(int curveIndex, float tLocal);
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    Actor* actor;
    bool firstFrame;
    ECBase::ECDynArray<Curve*> curves;
};

class Actor::ActionMoveSpline : public Actor::Action {
public:
    virtual void Update(float dt, float tLocal);
};
}
}

// FUNCTION: 0x007D32F0
void EC::Cutscene::Actor::ActionMoveSpline::Update(float dt, float tLocal)
{
    struct { Vec4 in; Vec4 rot; } buffers;
    Vec4 &in = buffers.in;
    Vec4 &rot = buffers.rot;
    struct { float x, y; } values;
    float z;
    values.x = EvalCurve(0, tLocal);
    values.y = EvalCurve(1, tLocal);
    z = EvalCurve(2, tLocal);
    in.x = values.x;
    in.y = values.y;
    in.z = z;
    Actor* a = this->actor;
    Vec4* r = Quaternion::RotateVector(&rot, &a->originOri, &in);
    __m128 s = _mm_load_ps(&r->x);
    s = _mm_add_ps(s, *(__m128*)&a->originPos);
    *(__m128*)&in = s;
    this->actor->SetStagePlace(&in, 1);

    Curve* const& p2 = curves[2];
    Curve* const& p1 = curves[1];
    Curve* const& p0 = curves[0];

    float t0 = (float)(TimeValue(tLocal) + start);
    rot.x = p0->SlopeAt(t0);
    float t1 = (float)(TimeValue(tLocal) + start);
    rot.y = p1->SlopeAt(t1);
    float t2 = (float)(TimeValue(tLocal) + start);
    rot.z = p2->SlopeAt(t2);
    *(__m128*)&this->actor->travelSlope = *(__m128*)&rot;
}
