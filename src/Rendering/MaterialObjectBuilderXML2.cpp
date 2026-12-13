#include "PCH/GraphicsPCH.h"
#include "Graphics/MaterialObjectBuilderXML2.h"
#include <wchar.h>
#include <stdlib.h>
#include "Math/VectorUA4f.h"
#include "WideStringStream.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialObject.h"
#include "XMLParser2/ExpatApi.h"

// FUNCTION: 0x005076E0
void XMLCALL XMLParser2::XMLBuilderBase::EndElementCallback(void *userData, const XML_Char *name)
{
    static_cast<IBuilder *>(userData)->EndElement(name);
}

// From
// src/Rendering/0x00507700_Graphics_MaterialObjectBuilderXML2_TakeMaterialObject.cpp
// FUNCTION: 0x00507700
Graphics::MaterialObject *Graphics::MaterialObjectBuilderXML2::TakeMaterialObject()
{
    if (!hasObject)
    {
        return 0;
    }
    Graphics::MaterialObject *obj = materialObject;
    if (obj != 0)
    {
        obj->ApplyMaterialDefaults();
    }
    Graphics::MaterialObject *result = materialObject;
    hasObject = false;
    materialObject = 0;
    return result;
}

// From
// src/Rendering/0x005077F0_Graphics_MaterialObjectBuilderXML2_EndElement.cpp
// FUNCTION: 0x005077F0
void Graphics::MaterialObjectBuilderXML2::EndElement(const wchar_t *name)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        fEC = 0;
        return;
    }
    if (!materialObject)
    {
        v08.pop_back();
        return;
    }
    const ECBase::ECString &element = v08.Back();
    if (element.EqualsNoCase(ECBase::ECString(L"Texture")))
    {
        if (f20 && f21)
        {
            if (f28 == 1)
                materialObject->AddTextureRequest(s2c, s48);
            else
                materialObject->SetTextureParameterByName(&s2c, &s48);
        }
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"Vector4f")))
    {
        if (f20 && f24)
            materialObject->SetVector4Parameter(&s2c, vec);
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"Vector4fArray")))
    {
        if (f20 && f25)
            materialObject->SetVector4ArrayParameter(&s2c, &v0c0);
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"Matrix4x4f")))
    {
        if (f20 && f26)
            materialObject->SetMatrixParameter(&s2c, matrix);
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"Material")))
    {
        if (f20)
            materialObject->SetMaterial(s2c);
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"DefaultSemantic")))
    {
        if (f20)
            s64 = s2c;
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"SoundType")))
    {
        if (f20 && f23)
            materialObject->SetSoundTypeParameter(&s2c, fE4);
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"Override")))
    {
        if (f20)
            materialObject->SetOverride(s2c);
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"Float")))
    {
        if (f20 && f22)
            materialObject->SetFloatParameter(&s2c, value);
    }
    else if (element.EqualsNoCase(ECBase::ECString(L"MaterialObject")))
    {
        if (s64.length() > 0)
        {
            materialObject->SetSemantic(materialObject->GetMaterialHandle()->Get()->FindSemanticByName(&s64));
            s64.Assign(L"");
        }
    }
    v08.pop_back();
    f20 = 0;
    f21 = 0;
    f22 = 0;
    f23 = 0;
    f24 = 0;
    f25 = 0;
    f26 = 0;
    hasObject = true;
    f28 = 0;
}

// From
// src/Rendering/0x00507C30_Graphics_MaterialObjectBuilderXML2_MaterialObjectBuilderXML2.cpp
// FUNCTION: 0x00507C30
Graphics::MaterialObjectBuilderXML2::~MaterialObjectBuilderXML2()
{
}

// FUNCTION: 0x00507CE0 std::vector<Math::VectorUA4f>::insert
// FUNCTION: 0x00507D70 std::vector<Math::VectorUA4f>::push_back

// From
// src/Rendering/0x00507E00_Graphics_MaterialObjectBuilderXML2_StartElement.cpp
// FUNCTION: 0x00507E00
void Graphics::MaterialObjectBuilderXML2::StartElement(const wchar_t *name, const wchar_t **attributes)
{
    if (_wcsicmp(name, L"Meta") == 0)
    {
        fEC = 1;
        return;
    }
    v08.push_back(name);
    if (_wcsicmp(name, L"MaterialObject") == 0 && f27 == 0)
    {
        if (materialObject != 0)
        {
            return;
        }
        materialObject = new MaterialObject(device1c);
    }
    ReadAttributes(attributes);
}

// FUNCTION: 0x00507F00 ECBase::ECDynArray<Math::VectorUA4f>::Clear

// From
// src/Rendering/0x00507FE0_Graphics_MaterialObjectBuilderXML2_MaterialObjectBuilderXML2.cpp
// FUNCTION: 0x00507FE0
Graphics::MaterialObjectBuilderXML2::MaterialObjectBuilderXML2(XMLParser2::IXMLParser *parser,
                                                               Graphics::MaterialObject *mo)
{
    fEC = 0;
    Graphics::GraphicsDriver *ctx;
    if (mo == 0)
    {
        ctx = 0;
    }
    else
    {
        ctx = mo->GetResourceContext();
    }
    device1c = ctx;
    materialObject = mo;
    f20 = 0;
    f21 = 0;
    f22 = 0;
    f24 = 0;
    f25 = 0;
    f26 = 0;
    hasObject = false;
    f27 = 1;
    f28 = 0;
    fE4 = 0;
    if (parser != 0)
    {
        parserHandle = parser->GetExpatParser();
        XML_ParserReset(parserHandle, 0);
        XML_SetUserData(parserHandle, this);
        XML_SetElementHandler(parserHandle, XMLParser2::XMLBuilderBase::StartElementCallback,
                              XMLParser2::XMLBuilderBase::EndElementCallback);
        XML_SetCharacterDataHandler(parserHandle, XMLParser2::XMLBuilderBase::CharacterDataCallback);
    }
    else
    {
        parserHandle = 0;
    }
}

// From
// src/Rendering/0x00508110_Graphics_MaterialObjectBuilderXML2_MaterialObjectBuilderXML2.cpp
// FUNCTION: 0x00508110
Graphics::MaterialObjectBuilderXML2::MaterialObjectBuilderXML2(XMLParser2::IXMLParser *parser,
                                                               Graphics::GraphicsDriver *device)
{
    device1c = device;
    fEC = 0;
    materialObject = 0;
    f20 = 0;
    f21 = 0;
    f22 = 0;
    f24 = 0;
    f25 = 0;
    f26 = 0;
    hasObject = false;
    f27 = 0;
    f28 = 0;
    parserHandle = parser->GetExpatParser();
    XML_ParserReset(parserHandle, 0);
    XML_SetUserData(parserHandle, this);
    XML_SetElementHandler(parserHandle, XMLParser2::XMLBuilderBase::StartElementCallback,
                          XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(parserHandle, XMLParser2::XMLBuilderBase::CharacterDataCallback);
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void Graphics::MaterialObjectBuilderXML2::CharacterData(wchar_t const *, int)
{
}

// From
// src/Rendering/0x00508220_Graphics_MaterialObjectBuilderXML2_ReadAttributes.cpp
// FUNCTION: 0x00508220
void Graphics::MaterialObjectBuilderXML2::ReadAttributes(const wchar_t **attributes)
{
    int i = 0;
    if (!attributes[0])
        return;
    do
    {
        if (!materialObject)
            break;
        const ECBase::ECString &element = v08.Back();
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            if (element.EqualsNoCase(ECBase::ECString(L"MaterialObject")))
                materialObject->SetName(ECBase::ECString(attributes[i + 1]));
            else if (element.EqualsNoCase(ECBase::ECString(L"Texture")) ||
                     element.EqualsNoCase(ECBase::ECString(L"Vector4f")) ||
                     element.EqualsNoCase(ECBase::ECString(L"Vector4fArray")) ||
                     element.EqualsNoCase(ECBase::ECString(L"Matrix4x4f")) ||
                     element.EqualsNoCase(ECBase::ECString(L"Float")) ||
                     element.EqualsNoCase(ECBase::ECString(L"Material")) ||
                     element.EqualsNoCase(ECBase::ECString(L"Override")) ||
                     element.EqualsNoCase(ECBase::ECString(L"SoundType")) ||
                     element.EqualsNoCase(ECBase::ECString(L"DefaultSemantic")))
            {
                s2c = ECBase::ECString(attributes[i + 1]);
                f20 = 1;
            }
        }
        else if (_wcsicmp(attributes[i], L"ResName") == 0)
        {
            if (element.EqualsNoCase(ECBase::ECString(L"Texture")))
            {
                s48 = ECBase::ECString(attributes[i + 1]);
                f21 = 1;
            }
        }
        else if (_wcsicmp(attributes[i], L"RequiresID") == 0)
        {
            if (element.EqualsNoCase(ECBase::ECString(L"Texture")))
            {
                if (ECBase::ECString(attributes[i + 1]).EqualsNoCase(L"true") == true)
                    f28 = 1;
            }
        }
        else if (_wcsicmp(attributes[i], L"Value") == 0)
        {
            if (element.EqualsNoCase(ECBase::ECString(L"Vector4fArray")))
            {
                WideStringStream stream;
                stream.WideIostreamClearAndWrite(attributes[i + 1]);
                v0c0.Clear(false);
                while (stream.AtEnd() != 1)
                {
                    Math::VectorUA4f v(0, 0, 0, 0);
                    std::wistream &in = stream.stream;
                    in >> v.x;
                    in >> v.y;
                    in >> v.z;
                    in >> v.w;
                    v0c0.push_back(v);
                }
                f25 = 1;
            }
            else if (element.EqualsNoCase(ECBase::ECString(L"Vector4f")))
            {
                WideStringStream stream;
                stream.WideIostreamClearAndWrite(attributes[i + 1]);
                std::wistream &in = stream.stream;
                in >> vec.x;
                in >> vec.y;
                in >> vec.z;
                in >> vec.w;
                f24 = 1;
            }
            else if (element.EqualsNoCase(ECBase::ECString(L"Matrix4x4f")))
            {
                WideStringStream stream;
                stream.WideIostreamClearAndWrite(attributes[i + 1]);
                std::wistream &in = stream.stream;
                in >> matrix[0];
                in >> matrix[1];
                in >> matrix[2];
                in >> matrix[3];
                in >> matrix[4];
                in >> matrix[5];
                in >> matrix[6];
                in >> matrix[7];
                in >> matrix[8];
                in >> matrix[9];
                in >> matrix[10];
                in >> matrix[11];
                in >> matrix[12];
                in >> matrix[13];
                in >> matrix[14];
                in >> matrix[15];
                f26 = 1;
            }
            else if (element.EqualsNoCase(ECBase::ECString(L"SoundType")))
            {
                fE4 = _wtoi(attributes[i + 1]);
                f23 = 1;
            }
            else if (element.EqualsNoCase(ECBase::ECString(L"Float")))
            {
                value = (float)_wtof(attributes[i + 1]);
                f22 = 1;
            }
        }
        i += 2;
    } while (attributes[i]);
}
