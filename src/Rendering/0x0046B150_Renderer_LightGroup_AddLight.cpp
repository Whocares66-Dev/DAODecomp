// Candidate for 0x0046B150 Renderer::LightGroup::AddLight.

#include "Renderer/LightSlot.h"  // verified class header (tools/adopt.py)
namespace std {
template<class T>
struct vector {
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void push_back(const T& v);
};
}

namespace Renderer {
class LightGroup {
public:
    void AddLight(void* choice, bool chosen, bool fade);
    std::vector<void*> indices;
};
}

// FUNCTION: 0x0046B150
void Renderer::LightGroup::AddLight(void* choice, bool chosen, bool fade)
{
    *(void**)&fade = new LightSlot(*static_cast<const Multithreading::SynchSafePointer<ObjectNodeLightReference>*>(choice), chosen, fade);
    indices.push_back(*(void**)&fade);
}
