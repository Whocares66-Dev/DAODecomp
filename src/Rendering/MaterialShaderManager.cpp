// The original translation unit of the object 0x004FD420..0x004FE900 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialShaderManager.h"
#include "Graphics.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialVertexShader.h"
#include "Resources.h"
#include "WorldDatabase.h"

typedef Multithreading::SynchSafePointer<Graphics::MaterialShader> ShaderPointer;

typedef Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> VertexShaderPointer;

typedef Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> PixelShaderPointer;

typedef ECBase::ECDynArray<VertexShaderPointer> VertexShaderArray;

typedef ECBase::ECDynArray<PixelShaderPointer> PixelShaderArray;

template <> ShaderPointer &ShaderPointer::operator=(const ShaderPointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
        {
            static_cast<Graphics::MaterialVertexShader *>(target)->RemoveHolder(reinterpret_cast<unsigned int>(this),
                                                                                weak);
        }
        target = other.target;
        // Writing weak through a reference keeps LoadPixelShader/LoadVertexShader's
        // `existing` argument in its stack slot, as in the exe. This body is 83 bytes;
        // the exe's (folded into 0x004D74A0) is 80: a plain `weak = other.weak` gives
        // those 80, but then both loaders hold `existing` in ebp and differ.
        bool &weakFlag = weak;
        weakFlag = other.weak;
        if (target != 0)
        {
            static_cast<Graphics::MaterialVertexShader *>(target)->AddHolder(this, weak);
        }
    }
    return *this;
}

extern const unsigned int DAT_00AF046C;

template <class T>
static __forceinline Multithreading::SynchSafePointer<T> &ShaderAtOrDefault(
    ECBase::ECDynArray<Multithreading::SynchSafePointer<T> > &shaders, unsigned index)
{
    if (index < shaders.InlineSize())
    {
        return shaders.CheckedAt(index);
    }
    return ECBase::ECDynArray<Multithreading::SynchSafePointer<T> >::s_default;
}

extern bool g_forceSimplePixelShader;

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

template <> void ECBase::ECDynArray<PixelShaderPointer>::RemoveAt(unsigned int index);

template <> inline __declspec(noinline) void ECBase::ECDynArray<VertexShaderPointer>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

// FUNCTION: 0x004D7310 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release
template <> void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::Release()
{
    Graphics::MaterialVertexShader *t = target;
    if (t != 0)
        t->RemoveHolder((unsigned int)this, weak);
    target = 0;
}

template <> Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::~SynchSafePointer()
{
    Graphics::MaterialVertexShader *t = target;
    if (t != 0)
        t->RemoveHolder((unsigned int)this, weak);
    target = 0;
}

// FUNCTION: 0x004D7420 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer
template <> Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::SynchSafePointer(void *object)
{
    target = static_cast<Graphics::MaterialVertexShader *>(object);
    weak = false;
    if (target != 0)
        target->AddHolder(this, false);
}

template <> Multithreading::SynchSafePointer<Graphics::MaterialPixelShader>::SynchSafePointer(void *object)
{
    target = static_cast<Graphics::MaterialPixelShader *>(object);
    weak = false;
    if (target != 0)
        target->AddHolder(this, false);
}

// FUNCTION: 0x004D7450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::operator=
template <>
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(Graphics::MaterialVertexShader *object)
{
    if (target != object)
    {
        if (target != 0)
            target->RemoveHolder((unsigned int)this, weak);
        target = object;
        weak = false;
        if (object != 0)
            object->AddHolder(this, false);
    }
    return *this;
}

// FUNCTION: 0x004D74A0
template <>
Multithreading::SynchSafePointer<Graphics::MaterialVertexShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialVertexShader>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
        {
            target->RemoveHolder((unsigned int)this, weak);
        }
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            target->AddHolder(this, weak);
        }
    }
    return *this;
}

// FUNCTION: 0x004FD420
void Graphics::SetForceSimplePixelShader(bool enable)
{
    g_forceSimplePixelShader = enable;
}

template <>
Multithreading::SynchSafePointer<Graphics::MaterialPixelShader> &Multithreading::SynchSafePointer<
    Graphics::MaterialPixelShader>::operator=(const SynchSafePointer &other)
{
    if (target != other.target)
    {
        if (target != 0)
        {
            target->RemoveHolder((unsigned int)this, weak);
        }
        target = other.target;
        weak = other.weak;
        if (target != 0)
        {
            target->AddHolder(this, weak);
        }
    }
    return *this;
}

// FUNCTION: 0x004FD430 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak
template <> void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeWeak()
{
    if (!weak)
    {
        weak = true;
        if (target != 0)
            target->ReleaseStrong();
    }
}

// FUNCTION: 0x004FD450 Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong
template <> void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::MakeStrong()
{
    if (weak == true)
    {
        Graphics::MaterialVertexShader *t = target;
        weak = false;
        if (t != 0)
            t->AcquireStrong();
    }
}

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
        VertexShaderPointer *shader;
        if (i < vertexShaders.InlineSize())
        {
            shader = &vertexShaders.RawFirst()[i];
            _ReadWriteBarrier();
        }
        else
        {
            shader = &VertexShaderArray::s_default;
        }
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
        PixelShaderPointer *shader;
        if (i < pixelShaders.InlineSize())
        {
            shader = &pixelShaders.RawFirst()[i];
        }
        else
        {
            shader = &PixelShaderArray::s_default;
        }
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
template <>
void Multithreading::SynchSafePointer<Graphics::MaterialVertexShader>::CopyFrom(const SynchSafePointer &other)
{
    if (this != &other)
    {
        target = other.target;
        weak = other.weak;
        if (target != 0)
            target->AddHolder(this, weak);
    }
}

// FUNCTION: 0x004FD650
Graphics::MaterialShaderManager::~MaterialShaderManager()
{
}

// FUNCTION: 0x004FD940
template <> inline __declspec(noinline) void ECBase::ECDynArray<PixelShaderPointer>::RemoveAt(unsigned int index)
{
    if (index < size())
    {
        erase(begin() + index, begin() + index + 1);
    }
}

template ECBase::ECDynArray<PixelShaderPointer>::ECDynArray(unsigned int);

// The vertex loader copies the lookup result before the temporary is released.
static __forceinline const Resources &ResourceReference(const Resources &resource)
{
    return resource;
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
        PixelShaderPointer &shader = ShaderAtOrDefault(*pShaders, count);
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
        VertexShaderPointer &shader = ShaderAtOrDefault(*vShaders, count);
        if (!shader.IsValid())
        {
            vShaders->RemoveAt(count);
        }
    }
}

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
void Graphics::MaterialShaderManager::AddVertexShader(ShaderPointer shader)
{
    VertexShaderArray *shaders = &vertexShaders;
    shaders->push_back(*reinterpret_cast<VertexShaderPointer *>(&shader));
    unsigned index = shaders->InlineSize() - 1;
    ShaderAtOrDefault(*shaders, index).MakeWeak();
}

// FUNCTION: 0x004FE1A0
void Graphics::MaterialShaderManager::AddPixelShader(ShaderPointer shader)
{
    PixelShaderArray *shaders = &pixelShaders;
    shaders->push_back(*reinterpret_cast<PixelShaderPointer *>(&shader));
    unsigned index = shaders->InlineSize() - 1;
    ShaderAtOrDefault(*shaders, index).MakeWeak();
}

// FUNCTION: 0x004FE240
ShaderPointer Graphics::MaterialShaderManager::LoadPixelShader(const ECBase::ECString &name,
                                                               const ShaderPointer *existing)
{
    ECBase::ECString fileName(name);
    fileName.append(s_pixelShaderExtension);
    Multithreading::SynchSafePointer<MaterialShader> result(0);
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
        static_cast<MaterialPixelShader *>(result.Get())->Create(res);
    }
    result.MakeStrong();
    return result;
}

// FUNCTION: 0x004FE3D0
ShaderPointer Graphics::MaterialShaderManager::LoadVertexShader(const ECBase::ECString &name,
                                                                const ShaderPointer *existing)
{
    ECBase::ECString fileName(name);
    fileName.append(s_vertexShaderExtension);
    ShaderPointer result(0);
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
        static_cast<MaterialVertexShader *>(result.Get())->Create(resource);
    }
    return result;
}

// FUNCTION: 0x004FE580
void Graphics::MaterialShaderManager::ReloadPixelShaders()
{
    unsigned count = pixelShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        PixelShaderPointer &shader = ShaderAtOrDefault(pixelShaders, i);
        if (shader.IsValid())
        {
            __declspec(align(8)) ShaderPointer reloaded =
                LoadPixelShader(*shader.Get()->GetName(), reinterpret_cast<const ShaderPointer *>(&shader));
        }
    }
}

// FUNCTION: 0x004FE600
void Graphics::MaterialShaderManager::ReloadVertexShaders()
{
    unsigned count = vertexShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        VertexShaderPointer &shader = ShaderAtOrDefault(vertexShaders, i);
        if (shader.IsValid())
        {
            __declspec(align(8)) ShaderPointer reloaded =
                LoadVertexShader(*shader.Get()->GetName(), reinterpret_cast<const ShaderPointer *>(&shader));
        }
    }
}

// FUNCTION: 0x004FE680
ShaderPointer Graphics::MaterialShaderManager::GetPixelShader(const ECBase::ECString &name)
{
    ECBase::ECString local(name);
    if (g_forceSimplePixelShader == 1)
        local.Assign(L"SimplePixelShader.psh");

    unsigned count = pixelShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        PixelShaderPointer &shader = ShaderAtOrDefault(pixelShaders, i);
        if (shader.IsValid() && shader.Get()->GetName()->EqualsNoCase(local))
        {
            ShaderPointer result(*reinterpret_cast<const ShaderPointer *>(&shader));
            result.MakeStrong();
            return result;
        }
    }
    return LoadPixelShader(local, 0);
}

// FUNCTION: 0x004FE7F0
ShaderPointer Graphics::MaterialShaderManager::GetVertexShader(const ECBase::ECString &shaderName)
{
    unsigned count = vertexShaders.InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        VertexShaderPointer &shader = ShaderAtOrDefault(vertexShaders, i);
        if (shader.IsValid() && shader.Get()->GetName()->EqualsNoCase(shaderName))
        {
            ShaderPointer result(*reinterpret_cast<const ShaderPointer *>(&shader));
            result.MakeStrong();
            return result;
        }
    }
    return LoadVertexShader(shaderName, 0);
}
