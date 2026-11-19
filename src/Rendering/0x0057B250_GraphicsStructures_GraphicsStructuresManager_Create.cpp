namespace Graphics {
class IGraphicsStructuresManager {
public:
};
}

namespace GraphicsStructures {
class GraphicsStructuresManager : public Graphics::IGraphicsStructuresManager {
public:
    int pad0[0x3c];
    GraphicsStructuresManager();
    virtual ~GraphicsStructuresManager();
    static GraphicsStructuresManager* s_instance;
    static GraphicsStructuresManager* Create();
};
}

GraphicsStructures::GraphicsStructuresManager* GraphicsStructures::GraphicsStructuresManager::s_instance;

// FUNCTION: 0x0057B250
GraphicsStructures::GraphicsStructuresManager* GraphicsStructures::GraphicsStructuresManager::Create()
{
    GraphicsStructuresManager* p = new GraphicsStructuresManager();
    s_instance = p;
    return p;
}
