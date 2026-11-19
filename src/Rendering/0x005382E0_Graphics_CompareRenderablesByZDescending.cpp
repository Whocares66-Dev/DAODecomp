namespace Graphics {
    struct __declspec(align(16)) Vec3 {
        float x;
        float y;
        float z;
    };

    class Renderable {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual Vec3* GetPosition(Vec3* out);
    };

    bool __cdecl CompareRenderablesByZDescending(void* a, void* b);
}

// FUNCTION: 0x005382E0
bool __cdecl Graphics::CompareRenderablesByZDescending(void* a, void* b)
{
    Graphics::Vec3 pa;
    Graphics::Vec3 pb;
    Graphics::Vec3* ra = ((Graphics::Renderable*)a)->GetPosition(&pa);
    Graphics::Vec3* rb = ((Graphics::Renderable*)b)->GetPosition(&pb);
    if (ra->z > rb->z)
        return true;
    return false;
}
