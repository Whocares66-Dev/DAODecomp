namespace Graphics {
class ISceneInstance {
public:
    ~ISceneInstance();
    static void __cdecl Destroy(Graphics::ISceneInstance* scene);
};
}

namespace ECMemory {
    void operator_delete(void* p);
}

// FUNCTION: 0x00539F30
void __cdecl Graphics::ISceneInstance::Destroy(Graphics::ISceneInstance* scene)
{
    if (scene != 0) {
        scene->~ISceneInstance();
        ECMemory::operator_delete(scene);
    }
}
