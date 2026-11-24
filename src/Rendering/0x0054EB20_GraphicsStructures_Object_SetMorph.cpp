#include <vector>
#include "Math/Matrix4x4f.h"
// Isolate legacy dependency declarations supplied by the node header.
#include "Math/Vector4f.h"
namespace NodeHeaderMath { using ::Math::Vector4f; }
#define Math NodeHeaderMath
#define Object NodeHeaderObject
#include "GraphicsStructures/ObjectNode.h"
#undef Object
#undef Math
// The handle accessor is used by this source as an out-of-line call.
#define weak weak; void* Get() const
#include "ResourceHandle.h"
#undef weak

namespace Core {
template<class T> class ListQueue;
}

namespace std {
template<class T> class list {
public:
    int pad0[4];
    list(int unused);
    ~list() throw();
    void push_back(const void* value);
};
}

namespace Core {
template<class T> class ListQueue : public std::list<T> {
public:
    ListQueue(int unused);
    unsigned int PopFront();
};
}

namespace Multithreading {
template<class T> class SynchSafePointer : public ResourceHandle {
public:
    bool operator==(const SynchSafePointer& other) const;
};
}

template<class T> struct CheckedChildren {
    // the element range through the vector's own checked iterators
    static __forceinline T* begin(ECBase::ECDynArray<T>& children) {
        if (children.size()) return &*children.begin();
        return 0;
    }
    static __forceinline T* end(ECBase::ECDynArray<T>& children) {
        if (children.size()) return &*(children.end() - 1) + 1;
        return 0;
    }
};


namespace GraphicsStructures {
class Object {
public:
    bool SetMorph(const Multithreading::SynchSafePointer<int>* morphPointer, int unused);
private:
    char pad0[0x50];
    ObjectNode* rootNode;
    char pad1[0xe4 - 0x54];
    bool placeChanged;
    bool transformsPending;
    char pad2[0x274 - 0xe6];
    Multithreading::SynchSafePointer<int> morphRef;
};
}

// FUNCTION: 0x0054EB20
bool GraphicsStructures::Object::SetMorph(const Multithreading::SynchSafePointer<int>* morphPointer, int unused)
{
    bool result = true;
    if (morphPointer->target == 0) {
        return result;
    }
    if (morphRef.target != 0) {
        return morphRef == *morphPointer;
    }
    morphRef.ResourceHandle::operator=(*morphPointer);
    transformsPending = true;
    placeChanged = true;
    Core::ListQueue<void*> pending(0);
    ObjectNode* node = rootNode;
    while (node != 0) {
        const ResourceHandle* s = (const ResourceHandle*)morphPointer;
        result = result & node->ApplyMorph((void*)s->Get(), unused, 0);
        ECBase::ECDynArray<ObjectNode*>& children = node->children;
        for (ObjectNode** cur = CheckedChildren<ObjectNode*>::begin(children); cur != CheckedChildren<ObjectNode*>::end(children); ++cur) {
            pending.push_back(cur);
        }
        node = reinterpret_cast<ObjectNode*>(pending.PopFront());
    }
    rootNode->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
    return result;
}

