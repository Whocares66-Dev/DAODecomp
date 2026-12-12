// The original translation unit of the object 0x004FD420..0x004FE900 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialShaderManager.h"
#include "Graphics.h"
#include "Resources.h"
#include "WorldDatabase.h"
#include "Graphics/MaterialShaderPointer.h"

typedef Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> VertexShaderPointer;

typedef Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> PixelShaderPointer;

typedef ECBase::ECDynArray<VertexShaderPointer> VertexShaderArray;

typedef ECBase::ECDynArray<PixelShaderPointer> PixelShaderArray;

extern const unsigned int DAT_00AF046C;

template <> inline __declspec(noinline) void ECBase::ECDynArray<VertexShaderPointer>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

bool g_forceSimplePixelShader;

ECBase::ECString Graphics::MaterialShaderManager::s_vertexShaderExtension(L".fxo");

ECBase::ECString Graphics::MaterialShaderManager::s_pixelShaderExtension(L".fxo");

// FUNCTION: 0x00ACF130 `dynamic initializer for 'Graphics::MaterialShaderManager::s_vertexShaderExtension''

// FUNCTION: 0x00AD5A60 `dynamic atexit destructor for 'Graphics::MaterialShaderManager::s_vertexShaderExtension''

// FUNCTION: 0x00ACF150 `dynamic initializer for 'Graphics::MaterialShaderManager::s_pixelShaderExtension''

// FUNCTION: 0x00AD5A70 `dynamic atexit destructor for 'Graphics::MaterialShaderManager::s_pixelShaderExtension''

// FUNCTION: 0x00ACF170 `dynamic initializer for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> >::s_default''

// FUNCTION: 0x00AD5A90 `dynamic atexit destructor for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> >::s_default''

// FUNCTION: 0x00ACF190 `dynamic initializer for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> >::s_default''

// FUNCTION: 0x00AD5A80 `dynamic atexit destructor for 'ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> >::s_default''

// FUNCTION: 0x004FD420
void Graphics::SetForceSimplePixelShader(bool enable)
{
    g_forceSimplePixelShader = enable;
}

// FUNCTION: 0x004FD430 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak

// FUNCTION: 0x004FD450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong

// FUNCTION: 0x004FD470
void Graphics::MaterialShaderManager::GetMemoryFootprint(int *total, int *video)
{
    *total = 0;
    *video = 0;
    *total += sizeof(*this);
    *total += s_vertexShaderExtension.size() * sizeof(wchar_t);
    *total += s_pixelShaderExtension.size() * sizeof(wchar_t);

    unsigned count = vertexShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        VertexShaderPointer *shader = &vertexShaders[i];
        if (shader->IsValid())
        {
            int shaderTotal, shaderVideo;
            shader->Get()->GetMemoryFootprint(&shaderTotal, &shaderVideo);
            *total += shaderTotal;
            *video += shaderVideo;
        }
    }

    count = pixelShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        PixelShaderPointer *shader = &pixelShaders[i];
        if (shader->IsValid())
        {
            int shaderTotal, shaderVideo;
            shader->Get()->GetMemoryFootprint(&shaderTotal, &shaderVideo);
            *total += shaderTotal;
            *video += shaderVideo;
        }
    }
}

// FUNCTION: 0x00AD5AA0 `Graphics::MaterialShaderManager::Get'::`2'::`dynamic atexit destructor for 's_instance''

// FUNCTION: 0x004FD610 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom

// FUNCTION: 0x004FD650
Graphics::MaterialShaderManager::~MaterialShaderManager()
{
}

// The vertex loader copies the lookup result before the temporary is released.
static inline const Resources &ResourceReference(const Resources &resource)
{
    return resource;
}

// FUNCTION: 0x004FD940
template <> inline __declspec(noinline) void ECBase::ECDynArray<PixelShaderPointer>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

// FUNCTION: 0x004FDA20
void Graphics::MaterialShaderManager::PurgeReleased()
{
    PixelShaderArray *pShaders = &pixelShaders;
    unsigned count = pShaders->InlineSize();
    _ReadWriteBarrier();
    while (count != 0)
    {
        --count;
        PixelShaderPointer &shader = (*pShaders)[count];
        if (!shader.IsValid())
        {
            pShaders->RemoveAt(count);
        }
    }

    VertexShaderArray *vShaders = &vertexShaders;
    count = vShaders->InlineSize();
    _ReadWriteBarrier();
    while (count != 0)
    {
        --count;
        VertexShaderPointer &shader = (*vShaders)[count];
        if (!shader.IsValid())
        {
            vShaders->RemoveAt(count);
        }
    }
}

template ECBase::ECDynArray<PixelShaderPointer>::ECDynArray(unsigned int);

// FUNCTION: 0x004FDFB0 ECBase::ECDynArray<Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> >::ECDynArray
template ECBase::ECDynArray<VertexShaderPointer>::ECDynArray(unsigned int);

// FUNCTION: 0x004FE020
Graphics::MaterialShaderManager::MaterialShaderManager() : vertexShaders(0), pixelShaders(0)
{
}

// FUNCTION: 0x004FE090
Graphics::MaterialShaderManager *Graphics::MaterialShaderManager::Get()
{
    static Graphics::MaterialShaderManager s_instance;
    return &s_instance;
}

// FUNCTION: 0x004FE100
void Graphics::MaterialShaderManager::AddVertexShader(VertexShaderPointer shader)
{
    VertexShaderArray *shaders = &vertexShaders;
    shaders->push_back(shader);
    unsigned index = shaders->InlineSize() - 1;
    (*shaders)[index].MakeWeak();
}

// FUNCTION: 0x004FE1A0
void Graphics::MaterialShaderManager::AddPixelShader(PixelShaderPointer shader)
{
    PixelShaderArray *shaders = &pixelShaders;
    shaders->push_back(shader);
    unsigned index = shaders->InlineSize() - 1;
    (*shaders)[index].MakeWeak();
}

// FUNCTION: 0x004FE240
PixelShaderPointer Graphics::MaterialShaderManager::LoadPixelShader(const ECBase::ECString &name,
                                                                    const PixelShaderPointer *existing)
{
    ECBase::ECString fileName(name);
    fileName.append(s_pixelShaderExtension);
    Multithreading::SynchSafePointer<MaterialPixelShader> result(0);
    if (fileName.size() > 0x20 || !Graphics::IsValidResourceName(fileName))
    {
        fileName.Assign(L"DefaultPixelShader.psh.fxo");
    }
    Resources res = Resources::Find(fileName, DAT_00AF046C);
    if (res.resource != 0)
    {
        if (existing != 0)
        {
            result = *existing;
        }
        else
        {
            result = new MaterialPixelShader(&name);
            AddPixelShader(result);
        }
        result.Get()->Create(res);
    }
    result.MakeStrong();
    return result;
}

// FUNCTION: 0x004FE3D0
VertexShaderPointer Graphics::MaterialShaderManager::LoadVertexShader(const ECBase::ECString &name,
                                                                      const VertexShaderPointer *existing)
{
    ECBase::ECString fileName(name);
    fileName.append(s_vertexShaderExtension);
    VertexShaderPointer result(0);
    if (fileName.size() > 0x20 || !Graphics::IsValidResourceName(fileName))
    {
        fileName.Assign(L"DefaultVertexShader.vsh.fxo");
    }
    WorldDatabase::Get();
    Resources resource(ResourceReference(Resources::Find(fileName, DAT_00AF046C)));
    if (resource.resource != 0)
    {
        if (existing != 0)
        {
            result = *existing;
        }
        else
        {
            result = new MaterialVertexShader(&name);
            AddVertexShader(result);
        }
        result.Get()->Create(resource);
    }
    return result;
}

// FUNCTION: 0x004FE580
void Graphics::MaterialShaderManager::ReloadPixelShaders()
{
    unsigned count = pixelShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        PixelShaderPointer &shader = pixelShaders[i];
        if (shader.IsValid())
        {
            __declspec(align(8)) PixelShaderPointer reloaded = LoadPixelShader(*shader.Get()->GetName(), &shader);
        }
    }
}

// FUNCTION: 0x004FE600
void Graphics::MaterialShaderManager::ReloadVertexShaders()
{
    unsigned count = vertexShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        VertexShaderPointer &shader = vertexShaders[i];
        if (shader.IsValid())
        {
            __declspec(align(8)) VertexShaderPointer reloaded = LoadVertexShader(*shader.Get()->GetName(), &shader);
        }
    }
}

// FUNCTION: 0x004FE680
PixelShaderPointer Graphics::MaterialShaderManager::GetPixelShader(const ECBase::ECString &name)
{
    ECBase::ECString local(name);
    if (g_forceSimplePixelShader == 1)
        local.Assign(L"SimplePixelShader.psh");

    unsigned count = pixelShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        PixelShaderPointer &shader = pixelShaders[i];
        if (shader.IsValid() && shader.Get()->GetName()->EqualsNoCase(local))
        {
            PixelShaderPointer result(shader);
            result.MakeStrong();
            return result;
        }
    }
    return LoadPixelShader(local, 0);
}

// FUNCTION: 0x004FE7F0
VertexShaderPointer Graphics::MaterialShaderManager::GetVertexShader(const ECBase::ECString &shaderName)
{
    unsigned count = vertexShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        VertexShaderPointer &shader = vertexShaders[i];
        if (shader.IsValid() && shader.Get()->GetName()->EqualsNoCase(shaderName))
        {
            VertexShaderPointer result(shader);
            result.MakeStrong();
            return result;
        }
    }
    return LoadVertexShader(shaderName, 0);
}
