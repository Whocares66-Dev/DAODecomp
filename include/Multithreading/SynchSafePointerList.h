#pragma once


namespace std {

#if !defined(DAO_DECL_VECTOR) || defined(vector) || defined(std) || defined(ECBase)
#if !defined(vector) && !defined(std) && !defined(ECBase)
#define DAO_DECL_VECTOR
#endif
template<class T> class vector {
public:
    bool empty();
    int pad[4];
};
#endif

}
namespace General {

#if !defined(DAO_DECL_SAFEPOINTER) || defined(SafePointer) || defined(std) || defined(ECBase)
#if !defined(SafePointer) && !defined(std) && !defined(ECBase)
#define DAO_DECL_SAFEPOINTER
#endif
class SafePointer { public: void* Assign(void* target); };
#endif

}

#if !defined(DAO_DECL_CORE) || defined(Core) || defined(std) || defined(ECBase)
#if !defined(Core) && !defined(std) && !defined(ECBase)
#define DAO_DECL_CORE
#endif
class Core {
public:
    template<class T> T* VectorBackOrDefault();
};
#endif

namespace Animation { class AnimationTree; class ModelAnimation; }
namespace Graphics {
class MaterialState; class MaterialPixelShader; class MaterialVertexShader;
class MaterialObject; class Material; class Texture;
}
namespace GraphicsStructures { class Mesh; class ObjectBlueprint; class Morph; }
namespace Multithreading {
// The verified base header conflicts with ScopedLock's Mutex dependency and
// lacks vector::empty; retain its proven field offsets here.

#if !defined(DAO_DECL_SYNCHSAFEPOINTERLISTBASE) || defined(SynchSafePointerListBase) || defined(std) || defined(ECBase)
#if !defined(SynchSafePointerListBase) && !defined(std) && !defined(ECBase)
#define DAO_DECL_SYNCHSAFEPOINTERLISTBASE
#endif
class SynchSafePointerListBase {
public:
    SynchSafePointerListBase();
    virtual ~SynchSafePointerListBase();
    virtual bool IsUnreferenced() const;
    std::vector<void*> list; // +0x04, 16 bytes
    unsigned int strongCount; // +0x14
    int mutex[4]; // +0x18
};
#endif


#if !defined(DAO_DECL_SYNCHSAFEPOINTER) || defined(SynchSafePointer) || defined(std) || defined(ECBase)
#if !defined(SynchSafePointer) && !defined(std) && !defined(ECBase)
#define DAO_DECL_SYNCHSAFEPOINTER
#endif
template<class T> class SynchSafePointer {
public:
    SynchSafePointer<T>& operator=(void* object);
};
#endif


#if !defined(DAO_DECL_SYNCHSAFEPOINTERLIST) || defined(SynchSafePointerList) || defined(std) || defined(ECBase)
#if !defined(SynchSafePointerList) && !defined(std) && !defined(ECBase)
#define DAO_DECL_SYNCHSAFEPOINTERLIST
#endif
template<class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
#endif

}
