namespace ECMemory {
void __cdecl PushPoolId(unsigned int id);
void __cdecl PopPoolId(unsigned int id) throw();
}

class PoolScope {
public:
    unsigned int id;
    PoolScope(unsigned int i) : id(i) { ECMemory::PushPoolId(i); }
    ~PoolScope() throw() { ECMemory::PopPoolId(id); }
};

namespace GraphicsStructures {
void __cdecl ApplyLightmapsOrTextureVariant(void* object, void* lightmaps, void* variant);

class GraphicsStructuresManager {
public:
    void ApplyLightmapToExistingModel(void* object, void* block, int a3, int pool);
};
}

// FUNCTION: 0x00573880
void GraphicsStructures::GraphicsStructuresManager::ApplyLightmapToExistingModel(void* object, void* block, int a3, int pool)
{
    PoolScope scope(pool);
    GraphicsStructures::ApplyLightmapsOrTextureVariant(object, (char*)block + 0x7c, (char*)block + 0x60);
}
