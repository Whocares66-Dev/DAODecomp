namespace std { class wstring; }
namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
};
}

namespace Graphics {
class MaterialShader { public: ECBase::ECString* GetName(); };
}

namespace Multithreading {
template <class T> class SynchSafePointer {
public:
    SynchSafePointer(const SynchSafePointer<T>& other);
    ~SynchSafePointer() { Release(); }
    void MakeStrong();
    void Release();
    T* Get() const;
    T* target;
    unsigned char weak;
};
}

class Stub {
public:
    Stub* GetDword_0x0();
    ECBase::ECString* GetAddress_0x4();
};

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace ECBase {
template <class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* cap;
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return *(first + pos);
    }
    __forceinline T& AtOrDefault(unsigned int pos, T& def) {
        if (pos < size()) return (*this)[pos]; return def;
    }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialShaderManager : public IMemoryFootprint {
public:
    virtual void PurgeReleased();
    virtual ~MaterialShaderManager();
    virtual void GetMemoryFootprint(int* a, int* b);
    Multithreading::SynchSafePointer<MaterialShader> LoadVertexShader(const std::wstring* name, const Multithreading::SynchSafePointer<MaterialShader>* existing);
    Multithreading::SynchSafePointer<MaterialShader> GetVertexShader(const std::wstring& name);
    static Multithreading::SynchSafePointer<MaterialShader> s_defaultVertexShader;
    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialShader> > vertexShaders;
    ECBase::ECDynArray<Multithreading::SynchSafePointer<MaterialShader> > pixelShaders;
};
}

// FUNCTION: 0x004FE7F0
Multithreading::SynchSafePointer<Graphics::MaterialShader> Graphics::MaterialShaderManager::GetVertexShader(const std::wstring& name)
{
    unsigned int count = vertexShaders.size();
    for (unsigned int i = 0; i < count; ++i) {
        const Multithreading::SynchSafePointer<MaterialShader>& e = vertexShaders.AtOrDefault(i, s_defaultVertexShader);
        if (e.target != 0) {
            if (e.Get()->GetName()->EqualsNoCase((ECBase::ECString*)&name)) {
                Multithreading::SynchSafePointer<MaterialShader> result(e);
                result.MakeStrong();
                return result;
            }
        }
    }
    return LoadVertexShader(&name, 0);
}
