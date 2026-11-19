namespace Multithreading {
template <class T>
struct SynchSafePointer {
    void* target;
    int unk4;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

void* operator_new(unsigned int size);
void operator_delete(void* p);

struct ResourceHandle {
    void* target;
    int unk4;
    ResourceHandle(void* object);
    void Release();
    ~ResourceHandle() { Release(); }
    void operator=(const Multithreading::SynchSafePointer<int>& other);
};

struct GraphicsObj {
    char pad[0xc8];
    unsigned char flag;
};
extern GraphicsObj* g_graphics;

struct TexManager {
    struct TextureManager {
        static TextureManager* Get();
    };
    Multithreading::SynchSafePointer<int> MakeTextureHandle(void* self, void* bytes, void* existing, unsigned flag);
    struct DDSResourceHelper {
        static bool __stdcall LoadResource(void* self, void* ddsBytes, unsigned size, void** outObject, unsigned* outObjectSize);
    };
};

// FUNCTION: 0x00847670
bool __stdcall TexManager::DDSResourceHelper::LoadResource(void* self, void* ddsBytes, unsigned size, void** outObject, unsigned* outObjectSize)
{
    unsigned char bl = g_graphics->flag;
    ResourceHandle* h = new ResourceHandle(0);
    h->operator=(reinterpret_cast<TexManager*>(TexManager::TextureManager::Get())->MakeTextureHandle(self, ddsBytes, 0, bl == 0));
    if (h->target != 0) {
        *outObject = h;
        *outObjectSize = 8;
        return true;
    }
    delete h;
    return false;
}
