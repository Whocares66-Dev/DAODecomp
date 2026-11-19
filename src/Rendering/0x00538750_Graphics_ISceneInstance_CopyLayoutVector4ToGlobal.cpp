// Candidate for 0x00538750 Graphics::ISceneInstance::CopyLayoutVector4ToGlobal.

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

extern Vec4 g_treeColorLevelTint;

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x19];
    void* layout;
    void CopyLayoutVector4ToGlobal();
};
}

// FUNCTION: 0x00538750
void Graphics::ISceneInstance::CopyLayoutVector4ToGlobal()
{
    if (layout != 0) {
        Vec4* src = (Vec4*)((char*)layout + 0x90);
        __declspec(align(16)) Vec4 tmp;
        tmp.x = src->x;
        tmp.y = src->y;
        tmp.z = src->z;
        tmp.w = src->w;
        g_treeColorLevelTint = tmp;
    }
}
