// Candidate for 0x00458E80 Renderer::GetSharedTarget.

namespace std {
template<class K, class V> struct map {
    V operator[](K key);
};
}

namespace Renderer {
class SmartHandle;
extern std::map<void*, void*> s_sharedTargets;
}

// FUNCTION: 0x00458E80
void* __cdecl Renderer_GetSharedTarget(void* name)
{
    return Renderer::s_sharedTargets[name];
}
