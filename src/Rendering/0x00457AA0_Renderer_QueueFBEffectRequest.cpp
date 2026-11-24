#include "Renderer/FBEffectRequest.h"  // verified class header (tools/adopt.py)
namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

namespace Renderer {
extern std::vector<unsigned int>* s_pendingFBEffectRequests;
void QueueFBEffectRequest(int owner, const ECBase::ECString& file, const ECBase::ECString& effect);
}

// FUNCTION: 0x00457AA0
void Renderer::QueueFBEffectRequest(int owner, const ECBase::ECString& file, const ECBase::ECString& effect)
{
    Renderer::FBEffectRequest* p = new Renderer::FBEffectRequest(owner, file, effect);
    s_pendingFBEffectRequests->push_back((unsigned int)p);
}
