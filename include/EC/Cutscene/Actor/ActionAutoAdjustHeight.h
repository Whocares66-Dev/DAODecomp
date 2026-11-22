#pragma once

#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
    Vec4 operator+(const Vec4& o) const {
        Vec4 r;
        __m128 b = _mm_load_ps(&o.x);
        __m128 a = _mm_load_ps(&x);
        _mm_store_ps(&r.x, _mm_add_ps(a, b));
        return r;
    }
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    Vec4* GetStageLocalPosition(Vec4* out);
    void SetStagePlace(const Vec4* localPosition, int flag);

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
        unsigned short pad0E;
        Actor* actor;
        bool firstFrame;
        int curves0, curves1, curves2, curves3;
    };

    class ActionAutoAdjustHeight : public Action {
    public:
        ActionAutoAdjustHeight(void* gffStruct, void* actor);
        virtual void Update(float dt, float tLocal);
        struct Data {
            int field_0x28, pad2C;
            float field_0x30, field_0x34, field_0x38, field_0x3C;
            Data() { field_0x30 = 0.0f; field_0x34 = 0.0f; field_0x38 = 0.0f; }
        };
        Data data;
    };
};
}
}


