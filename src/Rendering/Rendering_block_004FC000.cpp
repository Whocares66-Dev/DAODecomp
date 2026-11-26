#include <intrin.h>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include <map>
#include <string>
#include <utility>

#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo(void);

extern unsigned int DAT_00c31060;
extern unsigned int DAT_00c3107c;

namespace Graphics { class IMemoryFootprint; }

namespace General {
template <class T> struct SafePointer {
    int unk0; int unk4;
    Graphics::IMemoryFootprint* GetDword_0x0();
};
}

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
};
}

namespace Graphics {
class MaterialShaderManager : public IMemoryFootprint {
public:
    MaterialShaderManager();
    virtual void PurgeReleased();
    virtual ~MaterialShaderManager();
    virtual void GetMemoryFootprint(int* total, int* video);
    static General::SafePointer<int> s_defaultPixelShader;
    static General::SafePointer<int> s_defaultVertexShader;
    ECBase::ECDynArray<General::SafePointer<int> > vertexShaders;
    ECBase::ECDynArray<General::SafePointer<int> > pixelShaders;
};
}

typedef std::map<std::wstring, std::wstring> WMap;

struct FindResult {
    WMap::iterator it;
    bool found;
};

struct WMapEx : WMap {
    FindResult* find_pair(FindResult* out, const std::wstring& key);
};

struct RefHandle;
template<class K, class V> struct Map {
    void* GetOrDefault(K* key);
};

namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int FindId(unsigned int name);
};
typedef Map<unsigned int, RefHandle> TextureParameterMap;
struct MaterialObject {
    char pad0[0x78];
    TextureParameterMap textureDefaults;
    void* GetTextureParameter(unsigned int name);
};
}

// From src/Rendering/0x004FD470_Graphics_MaterialShaderManager_GetMemoryFootprint.cpp
// FUNCTION: 0x004FD470
void Graphics::MaterialShaderManager::GetMemoryFootprint(int* total, int* video)
{
    *total = 0;
    *video = 0;
    *total += 0x24;
    *total += DAT_00c31060 * 2;
    *total += DAT_00c3107c * 2;

    unsigned int n = vertexShaders.size();
    for (unsigned int i = 0; i < n; ++i) {
        General::SafePointer<int>* e;
        if (i < vertexShaders.size())
            { e = &vertexShaders.first[i]; _ReadWriteBarrier(); }
        else
            e = &s_defaultVertexShader;
        if (e->unk0 != 0) {
            int a, b;
            e->GetDword_0x0()->GetMemoryFootprint(&a, &b);
            *total += a;
            *video += b;
        }
    }

    n = pixelShaders.size();
    for (unsigned int i = 0; i < n; ++i) {
        General::SafePointer<int>* e;
        if (i < pixelShaders.size())
            e = &pixelShaders.first[i];
        else
            e = &s_defaultPixelShader;
        if (e->unk0 != 0) {
            int a, b;
            e->GetDword_0x0()->GetMemoryFootprint(&a, &b);
            *total += a;
            *video += b;
        }
    }
}

// From src/Rendering/0x004FF140_Map_Find.cpp
// FUNCTION: 0x004FF140
FindResult* WMapEx::find_pair(FindResult* out, const std::wstring& key)
{
    *(int*)&out->it = 0;
    ((int*)&out->it)[1] = 0;
    out->found = false;
    WMap::iterator i = find(key);
    if (i != end()) {
        out->found = true;
        out->it = i;
    }
    return out;
}

// From src/Rendering/0x004FF220_Graphics_MaterialObject_GetTextureParameter.cpp
// FUNCTION: 0x004FF220
void* Graphics::MaterialObject::GetTextureParameter(unsigned int name)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = names->FindId(name);
    return textureDefaults.GetOrDefault(&name);
}
