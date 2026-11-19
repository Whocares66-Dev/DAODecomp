namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f() {}
    Vector4f(float a, float b, float c, float d) : x(a), y(b), z(c), w(d) {}
    void* NormalizedW(float* source);
};
}

class StrikeSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void GetPoint(float* out);
};

// keeps its own CCPlaceable: C2065 'field154' : undeclared identifier
class CCPlaceable {
public:
    char pad0[0x120];
    float position[4];
    char pad1[0x154 - 0x130];
    void* field154;
    Math::Vector4f* GetStrikePoint(Math::Vector4f* out, int unused);
};

// FUNCTION: 0x0074D580
Math::Vector4f* CCPlaceable::GetStrikePoint(Math::Vector4f* out, int unused)
{
    out->x = position[0];
    out->y = position[1];
    out->z = position[2];
    if (field154 != 0) {
        void* a = *(void**)((char*)field154 + 0x18);
        void* b = *(void**)((char*)a + 4);
        if (b != 0) {
            typedef void* (__thiscall *Fn1)(void*, int);
            void* c = ((Fn1)(*(void***)b)[31])(b, 1);
            if (c != 0) {
                StrikeSource* s = (StrikeSource*)c;
                __declspec(align(16)) Math::Vector4f vv(0.0f, 0.0f, 0.0f, 1.0f);
                float* v = &vv.x;
                s->GetPoint(v);
                out->NormalizedW(v);
            }
        }
    }
    return out;
}
