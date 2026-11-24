#pragma once

// The real mode of SynchSafePointerListBase.h (after the real <vector>, no legacy renames): the real
// Multithreading::SynchSafePointer and Mutex, none of the legacy stand-ins below.
#if defined(_VECTOR_) && !defined(DAO_DECL_VECTOR) && !defined(DAO_DECL_MUTEX) && !defined(vector) && !defined(std) && !defined(ECBase) && !defined(ECDynArray) \
    && !defined(Mutex) && !defined(Multithreading) && !defined(SynchSafePointerListBase) && !defined(SynchSafePointerList) \
    && !defined(SafePointer) && !defined(SynchSafePointer) && !defined(Core) && !defined(mutex) && !defined(throw)
#include "Multithreading/SynchSafePointerListBase.h"
#include "Multithreading/SynchSafePointer.h"
namespace Multithreading {
template<class T>
class SynchSafePointerList : public virtual SynchSafePointerListBase {
public:
    SynchSafePointerList();
    virtual ~SynchSafePointerList();
};
}
#else

// Some includers have already imported the base under a local name.
#if defined(vector) && (defined(SynchSafePointerList) || defined(SafePointer))
namespace Multithreading { typedef HolderListBase SynchSafePointerListBase; }
#elif defined(SynchSafePointerListBase) && (defined(vector) || defined(Core))
#pragma push_macro("SynchSafePointerListBase")
#undef SynchSafePointerListBase
namespace Multithreading { typedef SynchSafePointerListBase PointerListImportedBase; }
#pragma pop_macro("SynchSafePointerListBase")
namespace Multithreading { typedef PointerListImportedBase SynchSafePointerListBase; }
#elif defined(std) && defined(SynchSafePointer) && !defined(SynchSafePointerListBase)
namespace Multithreading {
    typedef PointerListBaseLayout::SynchSafePointerListBase SynchSafePointerListBase;
}
#endif

#ifndef DAO_DECL_MUTEX
#include "Multithreading/Mutex.h"
#define DAO_DECL_MUTEX
#endif

// The list uses only the vector and base declarations from this header.
#pragma push_macro("DAO_DECL_ECDYNARRAY")
#define DAO_DECL_ECDYNARRAY
#pragma push_macro("vector")
#pragma push_macro("throw")
#if defined(vector) && !defined(_VECTOR_) && !defined(_XSTRING_) && !defined(SynchSafePointerListBase) && !defined(SafePointer)
// These includers also use the owning vector under its standard name.
#undef vector
#ifndef mutex
// ObjectBlueprint's vector cleanup participates in destructor unwinding.
#define throw()
#endif
#endif
#pragma push_macro("mutex")
#undef mutex
#include "Multithreading/SynchSafePointerListBase.h"
#pragma pop_macro("mutex")
#pragma pop_macro("throw")
#pragma pop_macro("vector")
#pragma pop_macro("DAO_DECL_ECDYNARRAY")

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
#endif
