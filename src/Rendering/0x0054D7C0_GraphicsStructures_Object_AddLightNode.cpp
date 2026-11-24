#include "ECBase/ECDynArray.h"

namespace GraphicsStructures {
class ILight;
}

namespace std { template<> void vector<GraphicsStructures::ILight*>::push_back(GraphicsStructures::ILight* const& value); }

namespace GraphicsStructures {
class Object {
public:
    void AddLightNode(void* lightInterface);
private:
    int pad0[0x70 / 4];
    ECBase::ECDynArray<ILight*> lightNodes;
};
}

// FUNCTION: 0x0054D7C0
void GraphicsStructures::Object::AddLightNode(void* lightInterface)
{
    if (lightNodes.IndexOf((ILight*&)lightInterface) == -1)
        lightNodes.push_back((ILight*&)lightInterface);
}
