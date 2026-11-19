namespace std {
struct wstring;
template<class K, class V> struct map {
    void* unk0;
    void* head;
    int pad[9];
    void* find(void* out, void* key);
    void** operator[](void* key);
};
}

namespace Renderer {

class FrameBufferEffect {
public:
    void* FindResource(void* name);
private:
    char pad0[0x34];
    std::map<std::wstring, void*> resources;
};

}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x004602D0
void* Renderer::FrameBufferEffect::FindResource(void* name) {
    void* pvVar1 = resources.head;
    int local[2];
    int* piVar2 = (int*)resources.find(local, name);
    if (*piVar2 == 0 || *piVar2 != (int)&resources) {
        _invalid_parameter_noinfo();
    }
    if (piVar2[1] != (int)pvVar1) {
        return *resources.operator[](name);
    }
    return 0;
}
