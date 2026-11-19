namespace Graphics {
class IRenderableNode;
}

namespace ECBase {
template <class T>
struct ECDynArray {
    T* first;
    T* last;
    T* end;
    int unk0C;
};
}

namespace GraphicsStructures {
class Object {
public:
    unsigned int GetRenderableNodeCount();
private:
    int pad0[0x5C / 4];
    ECBase::ECDynArray<Graphics::IRenderableNode*> renderableNodes;
};
}

// FUNCTION: 0x0054F940
unsigned int GraphicsStructures::Object::GetRenderableNodeCount()
{
    if (renderableNodes.first == 0)
        return 0;
    return renderableNodes.last - renderableNodes.first;
}
