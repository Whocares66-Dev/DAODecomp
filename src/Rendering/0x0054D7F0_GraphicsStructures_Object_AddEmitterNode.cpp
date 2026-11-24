#include <vector>
#include "GraphicsStructures/ObjectNode.h"

namespace Core {
class Core {
public:
    template<class T> int VectorIndexOf(T*);
};
}

// FUNCTION: 0x0054D7F0
void GraphicsStructures::Object::AddEmitterNode(ObjectNode* volatile node)  // top-level volatile: same signature as the header's
{
    ObjectNode* n = node;
    if (n->GetKind() != 6 && n->GetKind() != 7 &&
        n->GetKind() != 0x13 && n->GetKind() != 0x14)
        return;

    ECBase::ECDynArray<unsigned int>* list = reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(&emitters);
    if (reinterpret_cast<Core::Core*>(list)->VectorIndexOf((unsigned int*)&node) == -1)
        list->push_back((unsigned int&)node);
}
