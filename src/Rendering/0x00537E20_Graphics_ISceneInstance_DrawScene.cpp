namespace Stub {
void* GetDword_0xC0();
}

class Renderer {
public:
    static void* ResolveCamera(void* node);
    void ResolveVisibilityAndDraw(void* camera);
};

namespace Graphics {
class MaterialStateManager {
public:
    int pad0[0x17C];
    unsigned char unk5F0;
    static MaterialStateManager* Get();
};

class ISceneInstance {
public:
    int pad0[0x23];
    unsigned char unk8C;
    int pad1[0x11];
    void* umbraScene;
    void DrawScene();
};
}

static __forceinline void SetState(unsigned char v)
{
    Graphics::MaterialStateManager::Get()->unk5F0 = v;
}

// FUNCTION: 0x00537E20
void Graphics::ISceneInstance::DrawScene()
{
    void* node = Stub::GetDword_0xC0();
    void* camera = Renderer::ResolveCamera(node);
    unsigned char saved = MaterialStateManager::Get()->unk5F0;
    SetState(this->unk8C);
    ((Renderer*)this->umbraScene)->ResolveVisibilityAndDraw(camera);
    MaterialStateManager::Get()->unk5F0 = saved;
}
