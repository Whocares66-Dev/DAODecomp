#include "Graphics/MaterialManager.h"
#include "Graphics/MaterialBuilderXML2.h"
#include "Resources.h"
#include "XMLParser2/IXMLParser.h"

namespace Graphics {
bool __cdecl IsValidResourceName(const ECBase::ECString& name);
}

namespace XMLParser2 {
IXMLParser* __cdecl CreateXMLParser(void* buffer, unsigned int length);
void __cdecl DestroyXMLParser(IXMLParser* parser);
}

extern unsigned int DAT_00AF046C;

// Same translation unit (src/Rendering/MaterialManager.cpp, 0x004F80F0):
void Graphics::MaterialManager::AddMaterial(MaterialHandle handle)
{
    materials.push_back(handle);
}

// FUNCTION: 0x004F8150
Graphics::MaterialHandle Graphics::MaterialManager::LoadMaterial(ECBase::ECString* name, void* resourceContext)
{
    ECBase::ECString path = *name + L".xml";
    if (path.length() > 0x20) {
        path = s_defaultMaterialName + L".xml";
    } else if (!IsValidResourceName(path)) {
        path = s_defaultMaterialName + L".xml";
    }

    MaterialHandle result(0);
    Resources res = Resources::Find(&path, DAT_00AF046C);
    if (res.resource) {
        XMLParser2::IXMLParser* parser = XMLParser2::CreateXMLParser(res.Data(), res.Size());
        MaterialBuilderXML2* builder = new MaterialBuilderXML2(parser);
        parser->Parse();
        result = builder->TakeResult();
        delete builder;
        XMLParser2::DestroyXMLParser(parser);
    }

    if (result.IsValid()) {
        if (*result.Get()->vf08() != name) {
            result.Get()->SetName(*name);
        }
        AddMaterial(result);
    }

    return result;
}
