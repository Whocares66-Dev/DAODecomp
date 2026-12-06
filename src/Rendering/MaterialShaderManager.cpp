// The original translation unit of the object 0x004FD420..0x004FD470 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Graphics/MaterialShaderManager.h"
#include "Graphics.h"
#include "Graphics/MaterialPixelShader.h"
#include "Graphics/MaterialVertexShader.h"
#include "Resources.h"
#include "WorldDatabase.h"
#pragma hdrstop

typedef Multithreading::SynchSafePointer<Graphics::MaterialShader> ShaderPointer;

typedef ECBase::ECDynArray<ShaderPointer> ShaderArray;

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

static __forceinline ShaderPointer &ShaderAtOrDefault(ShaderArray &shaders, unsigned index, ShaderPointer &fallback)
{
    if (index < shaders.InlineSize())
    {
        return shaders.CheckedAt(index);
    }
    return fallback;
}

extern bool g_forceSimplePixelShader;

// FUNCTION: 0x004FD420
void Graphics::SetForceSimplePixelShader(bool enable)
{
    g_forceSimplePixelShader = enable;
}

// The vertex loader copies the lookup result before the temporary is released.
static __forceinline const Resources &ResourceReference(const Resources &resource)
{
    return resource;
}

ECBase::ECString Graphics::MaterialShaderManager::s_vertexShaderExtension(L".fxo");

ECBase::ECString Graphics::MaterialShaderManager::s_pixelShaderExtension(L".fxo");

Multithreading::SynchSafePointer<Graphics::MaterialShader> Graphics::MaterialShaderManager::s_defaultPixelShader(0);

Multithreading::SynchSafePointer<Graphics::MaterialShader> Graphics::MaterialShaderManager::s_defaultVertexShader(0);
