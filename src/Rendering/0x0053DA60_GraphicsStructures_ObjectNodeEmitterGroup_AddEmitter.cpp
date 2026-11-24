#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

namespace GraphicsStructures {
class ObjectNodeEmitterGroup {
public:
    char pad0[0x240];
    ECBase::ECDynArray<unsigned int> emitters;
    void AddEmitter(unsigned int emitterNode);
};
}

// FUNCTION: 0x0053DA60
void GraphicsStructures::ObjectNodeEmitterGroup::AddEmitter(unsigned int emitterNode)
{
    if (emitters.IndexOf(emitterNode) == -1) {
        emitters.push_back(emitterNode);
    }
}
