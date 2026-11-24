#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

namespace GraphicsStructures {
class Object {
public:
    void AddRenderableNode(unsigned int nodeInterface);
private:
    int pad0[0x60 / 4];
    ECBase::ECDynArray<unsigned int> renderableNodes;
};
}

// FUNCTION: 0x0054D790
void GraphicsStructures::Object::AddRenderableNode(unsigned int nodeInterface)
{
    if (renderableNodes.IndexOf(nodeInterface) == -1)
        renderableNodes.push_back(nodeInterface);
}
