#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"

extern Eclipse::IGraphicsInternal* g_graphics;
extern ECBase::ECString g_defaultMissingTextureName;

// FUNCTION: 0x00500DF0
void Graphics::MaterialObject::AddTextureRequest(const ECBase::ECString& name, const ECBase::ECString& resource_name)
{
    MaterialTextureDeclaration decl;
    MaterialParameterNames* names = MaterialParameterNames::Get();
    decl.parameterNameId = names->GetOrAddId(name);
    if (resource_name.ToLowerAscii() == L"lm.dds") {
        const wchar_t* defaultName;
        if (g_graphics != 0 && g_graphics->IsGameRenderingEnabled()) {
            defaultName = g_defaultMissingTextureName.c_str();
        } else {
            defaultName = L"Default_Black";
        }
        decl.defaultNameId = names->GetOrAddId(defaultName);
    }
    ECBase::ECString::size_type dot = resource_name.find(L'.', 0);
    if (dot == ECBase::ECString::npos) {
        decl.prefix = resource_name;
    } else {
        decl.prefix = resource_name.CheckedSubstring(0, dot);
        decl.suffix = resource_name.CheckedSubstring(dot, ECBase::ECString::npos);
    }
    declaredTextures.push_back(decl);
}
