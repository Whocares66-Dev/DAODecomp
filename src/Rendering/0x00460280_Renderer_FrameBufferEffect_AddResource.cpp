namespace std {
struct wstring;
template<class K, class V> struct map {
    void* unk0;
    void* head;
    int pad[9];
    void* find(void* out, void* key);
    unsigned char insert(void* key, unsigned int* value);
};
}

namespace Renderer {

class FrameBufferEffect {
public:
    void AddResource(void* resource);
private:
    char pad0[0x34];
    std::map<std::wstring, void*> resources;
};

}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00460280
void Renderer::FrameBufferEffect::AddResource(void* resource) {
    void* pvVar1 = resources.head;
    void* key = (char*)resource + 0xc;
    int local[2];
    int* piVar2 = (int*)resources.find(local, key);
    if (*piVar2 == 0 || *piVar2 != (int)&resources) {
        _invalid_parameter_noinfo();
    }
    if (piVar2[1] == (int)pvVar1) {
        resources.insert(key, (unsigned int*)&resource);
    }
}
