namespace ECBase { class ECString; }
namespace std { struct wstring { int unk0; wchar_t bx[8]; unsigned mysize; int myres; wstring(const wstring&); ~wstring(); void append(const ECBase::ECString&); }; }
namespace ECBase { class ECString { public: int storage[8]; void Assign(const wchar_t*); }; }
class Resources { public: void* resource; Resources(const Resources&); ~Resources() { Release(); } void Release(); static Resources Find(std::wstring*, int); };
__forceinline const Resources& resource_ref(const Resources& r) { return r; }
class WorldDatabase { public: static WorldDatabase* Get(); };
namespace Graphics {
class IMemoryFootprint { public: virtual ~IMemoryFootprint(); virtual void GetMemoryFootprint(int*, int*); };
class MaterialShader : public IMemoryFootprint {
public:
    virtual bool Bind(); virtual bool IsValid(); virtual int GetTechnique(); virtual void vf14(Resources);
};
}
namespace Multithreading { 
class SynchSafePointerListBase {
public:
	void RemoveHolder(void* holder, unsigned char weak);
	void AddHolder(void* holder, unsigned char weak);
};


template<class T> class SynchSafePointer { public: T* ptr; int unk4; SynchSafePointer(void*); void CopyFrom(const SynchSafePointer&); SynchSafePointer(const SynchSafePointer& other) { CopyFrom(other); } SynchSafePointer& operator=(void*); SynchSafePointer& operator=(const SynchSafePointer&); T* GetDword_0x0(); void Release(); ~SynchSafePointer() { Release(); } }; }
namespace Graphics {
class MaterialShader; class MaterialVertexShader { int pad[0x74/4]; public: MaterialVertexShader(std::wstring*, int); };
bool IsValidResourceName(std::wstring*);
class MaterialShaderManager { public: int unk0; void* unk4; Multithreading::SynchSafePointer<MaterialShader> LoadVertexShader(std::wstring*, const Multithreading::SynchSafePointer<MaterialShader>*); void AddVertexShader(Multithreading::SynchSafePointer<MaterialShader>); };
}
template<class T> Multithreading::SynchSafePointer<T>& Multithreading::SynchSafePointer<T>::operator=(const SynchSafePointer& other) {
	if (ptr != other.ptr) {
		if (ptr != 0) {
			int* vbt = *(int**)((char*)ptr + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)ptr + 0x30 + vbt[1]);
			list->RemoveHolder(this, unk4);
		}
		ptr = other.ptr;
		unk4 = other.unk4;
		if (ptr != 0) {
			int* vbt = *(int**)((char*)ptr + 0x30);
			Multithreading::SynchSafePointerListBase* list =
				(Multithreading::SynchSafePointerListBase*)((char*)ptr + 0x30 + vbt[1]);
			list->AddHolder(this, unk4);
		}
	}
	return *this;
}

void Graphics::MaterialShaderManager::AddVertexShader(Multithreading::SynchSafePointer<MaterialShader> shader) { unk4 = shader.ptr; }
extern int DAT_00AF046C;
// FUNCTION: 0x004FE3D0
Multithreading::SynchSafePointer<Graphics::MaterialShader> Graphics::MaterialShaderManager::LoadVertexShader(std::wstring* name, const Multithreading::SynchSafePointer<MaterialShader>* existing)
{
    static ECBase::ECString s_vertexShaderExtension;
    std::wstring s(*name);
    s.append(s_vertexShaderExtension);
    Multithreading::SynchSafePointer<MaterialShader> result(0);
    if (s.mysize > 0x20 || !IsValidResourceName(&s))
        ((ECBase::ECString*)&s)->Assign(L"DefaultVertexShader.vsh.fxo");
    WorldDatabase::Get();
    Resources r(resource_ref(Resources::Find(&s, DAT_00AF046C)));
    if (r.resource) {
        if (existing) result = *existing;
        else {
            result = new MaterialVertexShader(name, 1);
            AddVertexShader(result);
        }
        result.GetDword_0x0()->vf14(r);
    }
    return result;
}


