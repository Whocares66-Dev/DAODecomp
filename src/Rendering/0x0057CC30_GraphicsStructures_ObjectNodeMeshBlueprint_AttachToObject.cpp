namespace Renderer {
class LightStatePool {
public:
    int AcquireConstructed();
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager {
public:
    static void* Get();
};

class ObjectNodeMeshBlueprint {
public:
    void AttachToObject(void* owner, void* node);
};
}

// FUNCTION: 0x0057CC30
void GraphicsStructures::ObjectNodeMeshBlueprint::AttachToObject(void* owner, void* node)
{
    if (*(int*)((char*)owner + 0x30c) == 0) {
        void* mgr = GraphicsStructures::GraphicsStructuresManager::Get();
        Renderer::LightStatePool* pool = (Renderer::LightStatePool*)mgr;
        int r = pool->AcquireConstructed();
        *(int*)((char*)node + 0x1bc) = r;
        return;
    }
    *(int*)((char*)node + 0x1bc) = *(int*)((char*)owner + 0x30c);
}
