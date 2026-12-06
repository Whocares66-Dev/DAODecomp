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

template <>
ShaderPointer &ShaderPointer::operator=(const ShaderPointer &other); // defined in src/Core/ECDynArray_Graphics.cpp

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
