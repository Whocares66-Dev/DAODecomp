#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderableNode.h"

// the folded static of the inline pointer-array lookup (the library's name for 0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
__forceinline Graphics::IRenderableNode*& NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize()) return nodes.CheckedAt(i);
    return PtrVector_AtOrDefault::s_default;
}

// NAME: 0x0051F550 is ECDynArray<ECString>::IndexOf (thiscall on the array, ret 4), but the address library names it
// Core::VectorIndexOf<std::wstring>; the call is declared under that name until the library is reconciled.
class Core {
public:
    template<class T> int VectorIndexOf(const T& value);
};

// FUNCTION: 0x0054C170
void GraphicsStructures::Object::CollectUserParamNames(ECBase::ECDynArray<ECBase::ECString>* outNames)
{
    unsigned int count = renderableNodes.InlineSize();
    ECBase::ECString name;
    unsigned int i = 0;
    if (count > 0) {
        do {
            Graphics::IRenderableNode* node = NodeAt(renderableNodes, i);
            node->GetUserParamName(&name);
            if (name.size() > 0) {
                if (reinterpret_cast<Core*>(outNames)->VectorIndexOf(name) == -1)
                    outNames->push_back(name);
            }
            ++i;
        } while (i < count);
    }
}