// Candidate for 0x00537860 GraphicsStructures::SceneCamera::ProjectToScreen.

namespace Math {
    struct Vector3 {
        float x, y, z;
    };
}

namespace GraphicsStructures {
    class ICameraInternal {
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
        virtual void ProjectToScreen(Math::Vector3* worldPoint, float* outX, float* outY, bool* outClipZNotNegative);
    };

    class SceneCamera {
    public:
        void ProjectToScreen(Math::Vector3* worldPoint, float* outX, float* outY, bool* outClipZNotNegative);
    private:
        int unk0;
    public:
        ICameraInternal* innerCamera;
    };
}

// FUNCTION: 0x00537860
void GraphicsStructures::SceneCamera::ProjectToScreen(Math::Vector3* worldPoint, float* outX, float* outY, bool* outClipZNotNegative)
{
    this->innerCamera->ProjectToScreen(worldPoint, outX, outY, outClipZNotNegative);
}
