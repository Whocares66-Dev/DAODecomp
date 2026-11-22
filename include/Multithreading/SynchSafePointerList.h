#pragma once
#include "Multithreading/ScopedLock.h"

namespace std {
template<class T> class vector {
public:
    bool empty();
    int pad[4];
};
}
namespace General {
class SafePointer { public: void* Assign(void* target); };
}
class Core {
public:
    template<class T> T* VectorBackOrDefault();
};
namespace Animation { class AnimationTree; class ModelAnimation; }
namespace Graphics {
class MaterialState; class MaterialPixelShader; class MaterialVertexShader;
class MaterialObject; class Material; class Texture;
}
namespace GraphicsStructures { class Mesh; class ObjectBlueprint; class Morph; }
namespace Multithreading {
// The verified base header conflicts with ScopedLock's Mutex dependency and
// lacks vector::empty; retain its proven field offsets here.
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced() const;
    std::vector<void*> list; // +0x04, 16 bytes
    unsigned int strongCount; // +0x14
    int mutex[4]; // +0x18
};
template<class T> class SynchSafePointer {
public: SynchSafePointer<T>& operator=(void* object);
};
template<class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}
