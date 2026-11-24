#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Core/ListQueue.h"
#include "Math/Matrix4x4f.h"

// Out of line in the exe (std::list<?>::push_back 0x0054B3E0).
namespace std { template<> void list<GraphicsStructures::ObjectNode*>::push_back(GraphicsStructures::ObjectNode* const& value); }

namespace {
// the children's element range through the vector's own checked iterators
template<class T> __forceinline T* ChildrenBegin(ECBase::ECDynArray<T>& children) {
    if (children.size()) return &*children.begin();
    return 0;
}
template<class T> __forceinline T* ChildrenEnd(ECBase::ECDynArray<T>& children) {
    if (children.size()) return &*(children.end() - 1) + 1;
    return 0;
}
}

// FUNCTION: 0x0054ECA0
bool GraphicsStructures::Object::ClearMorph()
{
    bool ok = true;
    Multithreading::SynchSafePointer<Morph> morph(morphRef);
    if (!morph.target) return true;
    morphRef = (Morph*)0;
    transformsPending = true;
    placeChanged = true;
    Core::ListQueue<ObjectNode*> pending(0);
    ObjectNode* node = rootNode;
    while (node) {
        Multithreading::SynchSafePointer<Morph>& source = morph;
        ok &= node->ApplyMorph(source.Get(), 0, 2);
        for (ObjectNode** it = ChildrenBegin(node->children); it != ChildrenEnd(node->children); ++it)
            pending.push_back(*it);
        node = pending.PopFront();
    }
    rootNode->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
    return ok;
}
