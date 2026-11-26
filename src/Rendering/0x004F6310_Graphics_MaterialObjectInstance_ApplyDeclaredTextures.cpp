#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObject.h"
#include "Graphics/MaterialParameterNames.h"
#include "Eclipse/IGraphicsInternal.h"
#include "ECBase/ECString.h"

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x004F6310
void Graphics::MaterialObjectInstance::ApplyDeclaredTextures(const ECBase::ECString& infix)
{
    MaterialObject* obj = materialObject.Get();
    ECBase::ECDynArray<MaterialTextureDeclaration>* decls = obj->GetDeclaredTextures();
    int count = (int)decls->size();
    bool useInfix = g_graphics->f_c6;
    ECBase::ECString name;
    for (int i = 0; i < count; ++i) {
        MaterialTextureDeclaration& d = (*decls)[i];
        if (infix.size() == 0 || !useInfix) {
            MaterialParameterNames* names = MaterialParameterNames::Get();
            name = *static_cast<ECBase::ECString*>(names->GetName(d.defaultNameId));
        } else {
            name = *reinterpret_cast<const ECBase::ECString*>(&d.prefix);
            name.append(infix);
            name.append(*reinterpret_cast<const ECBase::ECString*>(&d.suffix));
        }
        if (name.size() != 0) {
            MaterialParameterNames* names = MaterialParameterNames::Get();
            ECBase::ECString* key = static_cast<ECBase::ECString*>(names->GetName((unsigned int)d.parameterNameId));
            if (*key == L"lightmap") {
                SetTextureParameter(ECBase::ECString(L"mml_tLightmap"), name);
            } else {
                SetTextureParameter(*key, name);
            }
        }
    }
}
