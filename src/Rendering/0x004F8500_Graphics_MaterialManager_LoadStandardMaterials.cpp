namespace std {
class wstring {
public:
    wchar_t buf[8];
    int unk10;
    int size;
    int unk18;
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Multithreading {
__declspec(align(8)) class SynchSafePointer {
public:
    int unk[2];
    void Release();
};
}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    static D3DGraphicsDriverManager* Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void* vf1C();
};
}

namespace Graphics {
class MaterialManager {
public:
    int pad0[13];
    int unk0;
    void GetMaterial(Multithreading::SynchSafePointer* out, std::wstring* name, void* device);
    void LoadStandardMaterials();
};
}

// FUNCTION: 0x004F8500
void Graphics::MaterialManager::LoadStandardMaterials()
{
    static const wchar_t* s_standardMaterialNames[] = { 0 };
    void* dev = D3DDriver::D3DGraphicsDriverManager::Get()->vf1C();
    bool done = false;
    const wchar_t** p = s_standardMaterialNames;
    do {
        std::wstring name(*p);
        if (name.size == 0) {
            done = true;
        } else {
            Multithreading::SynchSafePointer h;
            GetMaterial(&h, &name, dev);
            h.Release();
            ++p;
        }
    } while (!done);
}
