// Candidate for 0x006C5200 GameModeLoading::ReleaseGraphicsCaches.

namespace TexManager {
class TextureManager {
public:
    static TextureManager* Get();
    void FUN_00845A50();
};
}

namespace Animation {
class AnimationManager {
public:
    static AnimationManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static GraphicsStructuresManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
};
}

namespace Graphics {
class MaterialManager {
public:
    static MaterialManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void PurgeExpired();
};

class MaterialStateManager {
public:
    static MaterialStateManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void PurgeExpired();
};

class MaterialShaderManager {
public:
    static MaterialShaderManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void PurgeReleased();
};
}

namespace Multithreading {
class SynchSafeDeleteQueue {
public:
    static SynchSafeDeleteQueue* Get();
    void DeleteUnreferenced(bool flag);
};
}

class GameModeLoading {
public:
    static void ReleaseGraphicsCaches();
};

// FUNCTION: 0x006C5200
void GameModeLoading::ReleaseGraphicsCaches()
{
    TexManager::TextureManager::Get()->FUN_00845A50();
    if (Animation::AnimationManager::Get() != 0) {
        Animation::AnimationManager::Get()->vf58();
    }
    if (GraphicsStructures::GraphicsStructuresManager::Get() != 0) {
        GraphicsStructures::GraphicsStructuresManager::Get()->vf6C();
    }
    Graphics::MaterialManager::Get()->PurgeExpired();
    Graphics::MaterialStateManager::Get()->PurgeExpired();
    Graphics::MaterialShaderManager::Get()->PurgeReleased();
    Multithreading::SynchSafeDeleteQueue::Get()->DeleteUnreferenced(true);
}
