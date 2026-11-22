// Candidate for 0x006A1BF0 CCCreature::EyesLocal.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Math {
class Vector4f {
public:
    static void* UnitW();
};
class Matrix4x4f {
public:
    static void __cdecl MultiplyVector4(float* out, float* matrix, float* v);
};
}

class Bone {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void GetTransform(float* m, float* e);
};

class BoneLookup {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Bone* FindBone(std::wstring& name);
};

class ModelObj {
public:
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
    virtual BoneLookup* GetSkeleton();
};

class AnimX {
public:
    int pad0;
    ModelObj* model;  // 0x4
};

class AnimBase {
public:
    char pad0[0x18];
    AnimX* x;  // 0x18
};

class SEffectsHolder {
public:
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
    virtual AnimBase* GetAnimation();
};

extern float g_defaultCreatureHeight;

class CCCreature {
public:
    int pad0[0x70 / 4];
    SEffectsHolder effects;  // 0x070
    void EyesLocal(float* out);
};

// FUNCTION: 0x006A1BF0
void CCCreature::EyesLocal(float* out)
{
    __declspec(align(16)) float m[16];
    __declspec(align(16)) float e[16];
    AnimBase* anim = effects.GetAnimation();
    if (anim != 0)
    {
        ModelObj* model = anim->x->model;
        if (model != 0 && model->GetSkeleton() != 0)
        {
            Bone* left;
            Bone* right;
            {
                std::wstring nameL(L"eye_Left");
                left = model->GetSkeleton()->FindBone(nameL);
            }
            {
                std::wstring nameR(L"eye_Right");
                right = model->GetSkeleton()->FindBone(nameR);
            }
            if (left == 0 || right == 0)
            {
                {
                    std::wstring nameL(L"LeftEye");
                    left = model->GetSkeleton()->FindBone(nameL);
                }
                {
                    std::wstring nameR(L"RightEye");
                    right = model->GetSkeleton()->FindBone(nameR);
                }
            }
            if (left != 0 && right != 0)
            {
                __declspec(align(16)) float v1[4];
                __declspec(align(16)) float v2[4];
                left->GetTransform(m, e);
                Math::Matrix4x4f::MultiplyVector4(v1, m, (float*)Math::Vector4f::UnitW());
                right->GetTransform(m, e);
                Math::Matrix4x4f::MultiplyVector4(v2, m, (float*)Math::Vector4f::UnitW());
                out[0] = (v1[0] + v2[0]) * 0.5f;
                out[1] = (v1[1] + v2[1]) * 0.5f;
                out[2] = (v1[2] + v2[2]) * 0.5f;
                return;
            }
            Bone* head;
            {
                std::wstring nameH(L"Head");
                head = model->GetSkeleton()->FindBone(nameH);
            }
            if (head != 0)
            {
                __declspec(align(16)) float v[4];
                head->GetTransform(m, e);
                Math::Matrix4x4f::MultiplyVector4(v, m, (float*)Math::Vector4f::UnitW());
                out[0] = v[0];
                out[1] = v[1];
                out[2] = v[2];
                return;
            }
        }
    }
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = g_defaultCreatureHeight;
}


