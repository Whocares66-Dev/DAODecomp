#include "Graphics/MaterialObjectBuilderXML2.h"
#include <wchar.h>
#include <stdlib.h>
#include "Math/VectorUA4f.h"
#include "WideStringStream.h"
#include "Stub.h"
#include "Graphics/Material.h"

int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);
void __cdecl XML_SetUserData(void *, void *);
void __cdecl XML_SetElementHandler(void *, void *, void *);
void __cdecl XML_SetCharacterDataHandler(void *, void *);
bool __cdecl XML_ParserReset(void *, void *);
namespace Core
{
class WideIostream
{
  public:
    void *WideIostreamClearAndWrite(wchar_t *);
};
} // namespace Core

namespace Graphics
{
class MaterialObject
{
  public:
    int pad[0x158 / 4];
    MaterialObject(void *, int);
    bool ApplyMaterialDefaults();
    void AddTextureRequest(void *, void *);
    void SetTextureParameterByName(void *, void *);
    void SetVector4Parameter(void *, void *);
    void SetVector4ArrayParameter(void *, void *);
    void SetMatrixParameter(void *, void *);
    void SetMaterial(void *);
    void SetSemantic(void *);
    void SetSoundTypeParameter(void *, unsigned);
    void SetOverride(const ECBase::ECString &);
    void SetFloatParameter(void *, float);
    void *GetResourceContext();
    void *AssignWString_0x1C(const void *);
};
} // namespace Graphics

// From
// src/Rendering/0x00507700_Graphics_MaterialObjectBuilderXML2_TakeMaterialObject.cpp
// FUNCTION: 0x00507700
Graphics::MaterialObject *Graphics::MaterialObjectBuilderXML2::TakeMaterialObject()
{
    if (!this->hasObject)
    {
        return 0;
    }
    Graphics::MaterialObject *obj = this->materialObject;
    if (obj != 0)
    {
        obj->ApplyMaterialDefaults();
    }
    Graphics::MaterialObject *result = this->materialObject;
    this->hasObject = false;
    this->materialObject = 0;
    return result;
}

// From
// src/Rendering/0x005077F0_Graphics_MaterialObjectBuilderXML2_EndElement.cpp
// FUNCTION: 0x005077F0
void Graphics::MaterialObjectBuilderXML2::EndElement(unsigned short *rawName)
{
    const wchar_t *name = (const wchar_t *)rawName;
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
    ECBase::ECString *p = &v08.Back();
    if (p->EqualsNoCase(&ECBase::ECString(L"Texture")))
    {
        if (f20 && f21)
        {
            if (f28 == 1)
                materialObject->AddTextureRequest(&s2c, &s48);
            else
                materialObject->SetTextureParameterByName(&s2c, &s48);
        }
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"Vector4f")))
    {
        if (f20 && f24)
            materialObject->SetVector4Parameter(&s2c, vec);
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"Vector4fArray")))
    {
        if (f20 && f25)
            materialObject->SetVector4ArrayParameter(&s2c, &v0c0);
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"Matrix4x4f")))
    {
        if (f20 && f26)
            materialObject->SetMatrixParameter(&s2c, matrix);
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"Material")))
    {
        if (f20)
            materialObject->SetMaterial(&s2c);
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"DefaultSemantic")))
    {
        if (f20)
            s64 = s2c;
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"SoundType")))
    {
        if (f20 && f23)
            materialObject->SetSoundTypeParameter(&s2c, fE4);
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"Override")))
    {
        if (f20)
            materialObject->SetOverride(s2c);
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"Float")))
    {
        if (f20 && f22)
            materialObject->SetFloatParameter(&s2c, value);
    }
    else if (p->EqualsNoCase(&ECBase::ECString(L"MaterialObject")))
    {
        if (s64.length() > 0)
        {
            materialObject->SetSemantic(
                ((Graphics::Material *)((Stub *)((Stub *)materialObject)->GetAddress_0x8())->GetDword_0x0())
                    ->FindSemanticByName(&s64));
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
    hasObject = 1;
    f28 = 0;
}

// From
// src/Rendering/0x00507C30_Graphics_MaterialObjectBuilderXML2_MaterialObjectBuilderXML2.cpp
// FUNCTION: 0x00507C30
Graphics::MaterialObjectBuilderXML2::~MaterialObjectBuilderXML2()
{
}

// From
// src/Rendering/0x00507E00_Graphics_MaterialObjectBuilderXML2_StartElement.cpp
// FUNCTION: 0x00507E00
void Graphics::MaterialObjectBuilderXML2::StartElement(unsigned short *rawName, unsigned short **rawAttrs)
{
    const wchar_t *name = (const wchar_t *)rawName;
    const wchar_t **attributes = (const wchar_t **)rawAttrs;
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
        materialObject = new MaterialObject(device1c, 1);
    }
    ReadAttributes(attributes);
}

// From
// src/Rendering/0x00507FE0_Graphics_MaterialObjectBuilderXML2_MaterialObjectBuilderXML2.cpp
// FUNCTION: 0x00507FE0
Graphics::MaterialObjectBuilderXML2::MaterialObjectBuilderXML2(void *parser, void *mo)
{
    this->fEC = 0;
    void *ctx;
    if (mo == 0)
    {
        ctx = 0;
    }
    else
    {
        ctx = ((Graphics::MaterialObject *)mo)->GetResourceContext();
    }
    this->device1c = ctx;
    this->materialObject = (Graphics::MaterialObject *)mo;
    this->f20 = 0;
    this->f21 = 0;
    this->f22 = 0;
    this->f24 = 0;
    this->f25 = 0;
    this->f26 = 0;
    this->f18 = 0;
    this->f27 = 1;
    this->f28 = 0;
    this->fE4 = 0;
    if (parser != 0)
    {
        void *p = (void *)((XMLParser2::IXMLParser *)parser)->GetExpatParser();
        this->parserHandle = p;
        XML_ParserReset(this->parserHandle, 0);
        XML_SetUserData(this->parserHandle, this);
        XML_SetElementHandler(this->parserHandle, (void *)XMLParser2::XMLBuilderBase::StartElementCallback,
                              (void *)XMLParser2::XMLBuilderBase::EndElementCallback);
        XML_SetCharacterDataHandler(this->parserHandle, (void *)XMLParser2::XMLBuilderBase::CharacterDataCallback);
    }
    else
    {
        this->parserHandle = 0;
    }
}

// From
// src/Rendering/0x00508110_Graphics_MaterialObjectBuilderXML2_MaterialObjectBuilderXML2.cpp
// FUNCTION: 0x00508110
Graphics::MaterialObjectBuilderXML2::MaterialObjectBuilderXML2(XMLParser2::IXMLParser *parser, void *device)
{
    this->device1c = device;
    this->fEC = 0;
    this->materialObject = 0;
    this->f20 = 0;
    this->f21 = 0;
    this->f22 = 0;
    this->f24 = 0;
    this->f25 = 0;
    this->f26 = 0;
    this->f18 = 0;
    this->f27 = 0;
    this->f28 = 0;
    void *p = (void *)parser->GetExpatParser();
    this->parserHandle = p;
    XML_ParserReset(p, 0);
    XML_SetUserData(this->parserHandle, this);
    XML_SetElementHandler(this->parserHandle, (void *)XMLParser2::XMLBuilderBase::StartElementCallback,
                          (void *)XMLParser2::XMLBuilderBase::EndElementCallback);
    XML_SetCharacterDataHandler(this->parserHandle, (void *)XMLParser2::XMLBuilderBase::CharacterDataCallback);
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
        ECBase::ECString *p = &v08.Back();
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0)
        {
            if (p->EqualsNoCase(&ECBase::ECString(L"MaterialObject")))
                materialObject->AssignWString_0x1C(&ECBase::ECString(attributes[i + 1]));
            else if (p->EqualsNoCase(&ECBase::ECString(L"Texture")) ||
                     p->EqualsNoCase(&ECBase::ECString(L"Vector4f")) ||
                     p->EqualsNoCase(&ECBase::ECString(L"Vector4fArray")) ||
                     p->EqualsNoCase(&ECBase::ECString(L"Matrix4x4f")) ||
                     p->EqualsNoCase(&ECBase::ECString(L"Float")) || p->EqualsNoCase(&ECBase::ECString(L"Material")) ||
                     p->EqualsNoCase(&ECBase::ECString(L"Override")) ||
                     p->EqualsNoCase(&ECBase::ECString(L"SoundType")) ||
                     p->EqualsNoCase(&ECBase::ECString(L"DefaultSemantic")))
            {
                s2c = ECBase::ECString(attributes[i + 1]);
                f20 = 1;
            }
        }
        else if (_wcsicmp(attributes[i], L"ResName") == 0)
        {
            if (p->EqualsNoCase(&ECBase::ECString(L"Texture")))
            {
                s48 = ECBase::ECString(attributes[i + 1]);
                f21 = 1;
            }
        }
        else if (_wcsicmp(attributes[i], L"RequiresID") == 0)
        {
            if (p->EqualsNoCase(&ECBase::ECString(L"Texture")))
            {
                if (ECBase::ECString(attributes[i + 1]).EqualsNoCase(L"true") == true)
                    f28 = 1;
            }
        }
        else if (_wcsicmp(attributes[i], L"Value") == 0)
        {
            if (p->EqualsNoCase(&ECBase::ECString(L"Vector4fArray")))
            {
                WideStringStream stream;
                ((Core::WideIostream *)&stream)->WideIostreamClearAndWrite((wchar_t *)attributes[i + 1]);
                v0c0.Clear(false);
                while (stream.AtEnd() != 1)
                {
                    Math::VectorUA4f v(0, 0, 0, 0);
                    std::basic_istream<wchar_t> &in = stream.stream;
                    in >> v.x;
                    in >> v.y;
                    in >> v.z;
                    in >> v.w;
                    v0c0.push_back(*(Math::Float4 *)&v);
                }
                f25 = 1;
            }
            else if (p->EqualsNoCase(&ECBase::ECString(L"Vector4f")))
            {
                WideStringStream stream;
                ((Core::WideIostream *)&stream)->WideIostreamClearAndWrite((wchar_t *)attributes[i + 1]);
                std::basic_istream<wchar_t> &in = stream.stream;
                in >> vec[0];
                in >> vec[1];
                in >> vec[2];
                in >> vec[3];
                f24 = 1;
            }
            else if (p->EqualsNoCase(&ECBase::ECString(L"Matrix4x4f")))
            {
                WideStringStream stream;
                ((Core::WideIostream *)&stream)->WideIostreamClearAndWrite((wchar_t *)attributes[i + 1]);
                std::basic_istream<wchar_t> &in = stream.stream;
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
            else if (p->EqualsNoCase(&ECBase::ECString(L"SoundType")))
            {
                fE4 = _wtoi(attributes[i + 1]);
                f23 = 1;
            }
            else if (p->EqualsNoCase(&ECBase::ECString(L"Float")))
            {
                value = (float)_wtof(attributes[i + 1]);
                f22 = 1;
            }
        }
        i += 2;
    } while (attributes[i]);
}
