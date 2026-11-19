// Candidate for 0x0046B1E0 Renderer::LightState::SetDefaultProbeCube.

struct ECString {
    int pad[7];
};
extern ECString g_defaultBlackCubemapName;

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
    int pad[2];
    SynchSafePointer() {}
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class ResourceHandle {
public:
    int pad[2];
    ResourceHandle& operator=(const Multithreading::SynchSafePointer<int>& p);
};

namespace TexManager {
class TextureManager {
public:
    Multithreading::SynchSafePointer<int> Load(const ECString* name, int flags, unsigned char allowAsync);
    static TextureManager* Get();
};
}

namespace Renderer {
class LightState {
public:
    char pad0[0x110];
    void* currentProbe;
    ResourceHandle envMapHandle;
    void SetDefaultProbeCube();
};
}

// FUNCTION: 0x0046B1E0
void Renderer::LightState::SetDefaultProbeCube()
{
    envMapHandle = TexManager::TextureManager::Get()->Load(&g_defaultBlackCubemapName, 0, 0);
    currentProbe = 0;
}
