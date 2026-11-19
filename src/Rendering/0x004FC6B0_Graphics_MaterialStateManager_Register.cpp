namespace Graphics {
struct MaterialState;
}

namespace Multithreading {
template <class T>
struct SynchSafePointer {
    int raw;
    ~SynchSafePointer();
    void MakeWeak();
    void Release();
};
}

namespace std {
template <class T>
struct vector {
    void push_back(void* value);
    Multithreading::SynchSafePointer<Graphics::MaterialState>* back();
    ~vector();
};
}

namespace Graphics {
class MaterialStateManager {
public:
    void Register(Multithreading::SynchSafePointer<Graphics::MaterialState> v0, unsigned int v1);
    int pad0;
    std::vector<Multithreading::SynchSafePointer<Graphics::MaterialState>> IMemoryFootprint_data;
};
}

// FUNCTION: 0x004FC6B0
void Graphics::MaterialStateManager::Register(Multithreading::SynchSafePointer<Graphics::MaterialState> v0, unsigned int v1)
{
    IMemoryFootprint_data.push_back(&v0);
    Multithreading::SynchSafePointer<Graphics::MaterialState>* p = IMemoryFootprint_data.back();
    p->MakeWeak();
}
