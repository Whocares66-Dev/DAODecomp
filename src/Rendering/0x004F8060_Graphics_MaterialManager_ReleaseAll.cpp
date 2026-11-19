// Candidate for 0x004F8060 Graphics::MaterialManager::ReleaseAll. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace General {
struct SafePointer { int unk0; };
}

namespace std {
template<class T>
struct vector {
    void Clear(bool keepCapacity);
};
}

namespace Graphics {

class MaterialStateManager {
public:
    static MaterialStateManager* Get();
    void Shutdown();
};

class MaterialManager {
public:
    int unk0;
    std::vector<General::SafePointer> IMemoryFootprint_data;
    void ReleaseAll();
};

}

// FUNCTION: 0x004F8060
void Graphics::MaterialManager::ReleaseAll()
{
    IMemoryFootprint_data.Clear(false);
    Graphics::MaterialStateManager* m = Graphics::MaterialStateManager::Get();
    m->Shutdown();
}
