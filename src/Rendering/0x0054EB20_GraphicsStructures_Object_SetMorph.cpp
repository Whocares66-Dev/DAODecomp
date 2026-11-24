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

// FUNCTION: 0x0054EB20
bool GraphicsStructures::Object::SetMorph(const Multithreading::SynchSafePointer<Morph>* morphPointer, int unused)
{
    bool result = true;
    if (morphPointer->target == 0) {
        return result;
    }
    if (morphRef.target != 0) {
        return morphRef == *morphPointer;
    }
    morphRef = *morphPointer;
    transformsPending = true;
    placeChanged = true;
    Core::ListQueue<ObjectNode*> pending(0);
    ObjectNode* node = rootNode;
    while (node != 0) {
        Multithreading::SynchSafePointer<Morph>& source = const_cast<Multithreading::SynchSafePointer<Morph>&>(*morphPointer);
        result = result & node->ApplyMorph(source.Get(), unused, 0);
        for (ObjectNode** cur = ChildrenBegin(node->children); cur != ChildrenEnd(node->children); ++cur) {
            pending.push_back(*cur);
        }
        node = pending.PopFront();
    }
    rootNode->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
    return result;
}
