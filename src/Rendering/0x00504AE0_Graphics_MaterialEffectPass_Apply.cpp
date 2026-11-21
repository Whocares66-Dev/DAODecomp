#include "Renderer/FrameBufferEventGroup.h"  // verified class header (tools/adopt.py)
namespace Renderer {  }
void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int pad; T* first; T* last; T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T* data(unsigned i) {
        T* begin = first;
        if (begin != 0 && i < size()) {
            if (begin > last) _invalid_parameter_noinfo();
            if (begin >= last) _invalid_parameter_noinfo();
            return begin;
        }
        return 0;
    }
}; }
namespace Graphics { class MaterialEffectPass { public: bool Apply(int,int,int,void*,int); int pad0[70]; std::vector<Renderer::FrameBufferEventGroup*> stages; }; }
// FUNCTION: 0x00504AE0
bool Graphics::MaterialEffectPass::Apply(int,int,int,void*,int) {
    unsigned count = stages.size();
    Renderer::FrameBufferEventGroup** base = stages.data(0);
    for (unsigned i = 0; i < count; ++i) base[i]->RunOwnEvent();
    return true;
}

