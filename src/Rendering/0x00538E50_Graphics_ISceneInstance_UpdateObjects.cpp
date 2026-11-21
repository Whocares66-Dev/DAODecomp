#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
namespace Graphics {

class IRenderable { public: virtual void UpdateTransforms(int force); };
}
namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable { public: void InvalidateDependencies(); };
}
namespace ECBase { template<class T> class ECDynArray { public: void GetVectorRange(T**, T**); T* first; T* last; int unk8[2]; }; }
namespace Graphics { class ISceneInstance { public: int pad0[0x2c]; ECBase::ECDynArray<GraphicsStructures::Object*> updateObjects; void UpdateObjects(); }; }
// FUNCTION: 0x00538E50
void Graphics::ISceneInstance::UpdateObjects() {
    GraphicsStructures::Object **begin, **end;
    ECBase::ECDynArray<GraphicsStructures::Object*> *arr = &updateObjects;
    arr->GetVectorRange(&begin, &end);
    GraphicsStructures::Object **it = (GraphicsStructures::Object** volatile&)begin, **e = (GraphicsStructures::Object** volatile&)end;
    if (it < e) { do { (*it)->InvalidateDependencies(); ++it; } while (it < e); begin = it; }
    arr->GetVectorRange(&begin, &end);
    it = begin; e = end;
    if (it < e) do { (*it)->UpdateTransforms(0); ++it; } while (it < e);
}


