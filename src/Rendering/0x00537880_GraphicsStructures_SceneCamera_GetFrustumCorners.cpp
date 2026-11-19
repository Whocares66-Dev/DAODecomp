#include <xmmintrin.h>

namespace Math {
    struct __declspec(align(16)) Vector4f {
        float x, y, z, w;
    };
}

namespace GraphicsStructures {
    struct InnerCamera {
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
        virtual void GetFrustumCorners(Math::Vector4f* outCorners);
    };

    class SceneCamera {
    public:
        void GetFrustumCorners(Math::Vector4f* outCorners);
    private:
        int unk0;
    public:
        InnerCamera* innerCamera;
    };
}

// FUNCTION: 0x00537880
void GraphicsStructures::SceneCamera::GetFrustumCorners(Math::Vector4f* outCorners)
{
    this->innerCamera->GetFrustumCorners(outCorners);
}
