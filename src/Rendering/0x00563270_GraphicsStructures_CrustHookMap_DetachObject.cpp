#include "GraphicsStructures/ObjectNodeCrust.h"
#include "std/_Tree/const_iterator.h"
#include <vector>

class Core {
public:
    template<class K, class V> V* MapFindValue(const K& key);
};

namespace GraphicsStructures {
class Object;
class AttachDependency : public Graphics::IMemoryFootprint {
public:
    Object* target;
    ObjectNode* targetNode;
};

class Object {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual void f21();
    virtual void f22();
    virtual void f23();
    virtual void f24();
    virtual void f25();
    virtual void f26();
    virtual void f27();
    virtual void f28();
    virtual void f29();
    virtual void f30();
    virtual void f31();
    virtual void f32();
    virtual void f33();
    virtual void RemoveDependent(AttachDependency* dep);
};

}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& At(unsigned i) {
        return i < this->size() ? std::vector<T>::operator[](i) : s_default;
    }
};
}

template<class K, class V> class Map : public Core {
public:
    typedef typename std::map<K, V>::const_iterator Position;
    struct Iterator {
        Position position;
        bool valid;
    };
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;

    __forceinline bool First(Iterator& it) const {
        if (entries.empty()) {
            it.valid = false;
            return false;
        }
        it.position = entries.begin();
        it.valid = true;
        return true;
    }
    __forceinline const K& Key(const Iterator& it) const {
        return it.valid ? it.position->first : defaultKey;
    }
    __forceinline void Next(Iterator& it) const {
        if (it.valid) {
            it.position._Inc();
            if (it.position == entries.end())
                it.valid = false;
        }
    }
};

namespace GraphicsStructures {
class CrustHookMap {
public:
    typedef Map<unsigned, void*> Hooks;
    Hooks hooks;
    Object* followedObject;
    void DetachObject(Object* childObject);
};
}

// FUNCTION: 0x00563270
void GraphicsStructures::CrustHookMap::DetachObject(Object* childObject)
{
    if (followedObject) {
        if (followedObject == childObject) {
            Hooks::Iterator it;
            if (hooks.First(it)) {
                do {
                    unsigned key = hooks.Key(it);
                    typedef ECBase::ECDynArray<ObjectNodeCrust*> NodeList;
                    NodeList* list = static_cast<NodeList*>(*hooks.MapFindValue<unsigned, void*>(key));
                    unsigned count = list->size();
                    for (unsigned i = 0; i < count; ++i) {
                        ObjectNodeCrust* node = list->At(i);
                        AttachDependency* dep = reinterpret_cast<AttachDependency*>(node->GetAttachDependency());
                        if (dep) {
                            if (dep->targetNode)
                                followedObject->RemoveDependent(dep);
                            node->DeleteAttachDependency();
                        }
                    }
                    hooks.Next(it);
                } while (it.valid);
            }
        }
        followedObject = 0;
    }
}