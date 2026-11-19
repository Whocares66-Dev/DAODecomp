class ResourceHandle {
public:
    void* ptr;
    void operator=(ResourceHandle* other);
};

namespace std {
class wstring;
template<class K, class V> struct map {
    V& operator[](void* name);
};
}

typedef ResourceHandle SmartHandle;

class Renderer {
public:
    static std::map<std::wstring, SmartHandle> s_sharedTargets;
    static void RegisterSharedTarget(void* name, ResourceHandle* handle);
};

// FUNCTION: 0x00458E50
void Renderer::RegisterSharedTarget(void* name, ResourceHandle* handle)
{
    if (handle->ptr != 0) {
        SmartHandle& slot = s_sharedTargets[name];
        slot.operator=(handle);
    }
}
