#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <math.h>

// callee body (0x004D4650, matched elsewhere)
Math::Vector4f* Math::Vector4f::NormalizeW() {
    float s = (-fabsf(w) >= 0.0f) ? 1.0f : w;
    float r = 1.0f / s;
    __declspec(align(16)) float t[4];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    t[3] = r;
    __m128 b = _mm_load_ps(t);
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, b);
    _mm_store_ps(&x, v);
    return this;
}

// best attempt, score 4 (0 = match), Claude Haiku 5.5: Bytes match (0 bytes differ) with a function-local `static Vector3 s_vector2;` whose inline ctor x(0),y(0),z(0) gives the fldz/fst body. Only remaining issue is a reference name: the compiler's own guard variable (?1??Zero@Vector3@@SAPAXXZ@4HA, the $S1 thread-safe-init guard) is at 0xC2C034, which the address library calls Vector3::Zero::s_guard2. NAME: 0x004D4F10 Vector3::Zero::s_guard2 cannot be declared truthfully because that address is the compiler-generated static-init guard for the local static, not a user-declared variable.

class Vector3 {
public:
    float x;
    float y;
    float z;
    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    static void* Zero();
};

class Stub {
public:
    int GetDword_0x0();
};

namespace Multithreading {

class TaskPriorityMap {
public:
    void* Front();
    void PopFront();
};

class TaskGroup {
public:
    void RunNextTask();
    void RunInline();
    char pad0[0x18];
    unsigned char flag18;
    unsigned char flag19;
    char pad1[2];
    Stub waiter;
    TaskGroup* RemoveFromQueue(void* manager);
};

}

struct TaskManager {
    int pad0[9];                              // up to +0x24
    Multithreading::TaskPriorityMap queue;    // +0x24
};

// From src/Core/0x004D4750_Math_Vector4f_SubHomogeneous.cpp
// FUNCTION: 0x004D4750
Math::Vector4f* __cdecl Math::Vector4f::SubHomogeneous(Vector4f* out, const Vector4f* a, const Vector4f* b) {
    Math::Vector4f* o = out;
    const float* fa = &a->x;
    const float* fb = &b->x;
    o->x = fa[0];
    o->y = fa[1];
    o->z = fa[2];
    o->w = fa[3];
    Math::Vector4f tmp(fb[0], fb[1], fb[2], fb[3]);
    o->NormalizeW();
    tmp.NormalizeW();
    float m = (o->w > tmp.w) ? o->w : tmp.w;
    *(__m128*)o = _mm_sub_ps(*(__m128*)o, *(__m128*)&tmp);
    o->w = m;
    return out;
}

// From src/Core/0x004D4F10_Vector3_Zero.cpp
// FUNCTION: 0x004D4F10
void* Vector3::Zero()
{
    static Vector3 s_vector2;
    return &s_vector2;
}

// From src/Core/0x004D7E60_Multithreading_TaskGroup_RemoveFromQueue.cpp
// FUNCTION: 0x004D7E60
Multithreading::TaskGroup* Multithreading::TaskGroup::RemoveFromQueue(void* manager)
{
    TaskManager* m = (TaskManager*)manager;
    if (waiter.GetDword_0x0() < 0) {
        if (*(Multithreading::TaskGroup**)m->queue.Front() == this) {
            m->queue.PopFront();
            this->flag19 = 1;
        }
    }
    return this;
}
