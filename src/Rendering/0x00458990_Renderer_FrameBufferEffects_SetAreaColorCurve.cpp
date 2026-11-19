namespace Multithreading {
class SynchSafePointer {
public:
    int pad[2];
    ~SynchSafePointer() { Release(); }
    void Release();
};
}

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    Multithreading::SynchSafePointer Load(void* name, int flags, unsigned char allowAsync);
};
}

namespace Renderer {

class ResourceHandle {
public:
    void operator=(const Multithreading::SynchSafePointer& p);
};

extern ResourceHandle g_areaColorCurveTexture;

namespace FrameBufferEffects {

// FUNCTION: 0x00458990
void SetAreaColorCurve(void* name)
{
    g_areaColorCurveTexture.operator=(TexManager::TextureManager::Get()->Load(name, 1, 0));
}

}
}
