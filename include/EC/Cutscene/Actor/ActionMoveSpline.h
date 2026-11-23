#pragma once
#include "EC/Cutscene/Curve.h"
#include "Quaternion.h"
#include <xmmintrin.h>
#include <intrin.h>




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
namespace EC { namespace Cutscene {

// Preserve the caller's Vec4 interface to the three-component rotation.
struct SplineRotation {
    static __forceinline Vec4* RotateVector(Vec4* out, const ::Quaternion* q, const Vec4* v) {
        return reinterpret_cast<Vec4*>(::Quaternion::RotateVector(
            reinterpret_cast<Vector3*>(out), q, reinterpret_cast<const Vector3*>(v)));
    }
};

class Actor {
public:
class Action {
public:
    Action(void* reader, void* actor);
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
class ActionMoveSpline : public Action {
public:
    typedef SplineRotation Quaternion;
    ActionMoveSpline(void* gffStruct, void* actor);
    virtual void Update(float dt, float tLocal);
};
    int pad0[0x70 / 4];
    Vec4 travelSlope;
    int pad1[(0xe0 - 0x80) / 4];
    Vec4 originPos;
    Quaternion originOri;
    void SetStagePlace(const Vec4* localPosition, int flag);
};

} }
