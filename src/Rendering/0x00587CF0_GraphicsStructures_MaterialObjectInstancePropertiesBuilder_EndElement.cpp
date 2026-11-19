#include <wchar.h>

namespace Graphics {
class MaterialObjectBuilderXML2 {
public:
    virtual ~MaterialObjectBuilderXML2();
    virtual void unk4();
    virtual void unk8(const wchar_t* name);
    int pad[5];
};
}

namespace XMLParser3000 {
class XMLNodeBuilder {
public:
    virtual ~XMLNodeBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(void* name, void* child, unsigned char* handled);
    virtual void AppendText(void* text, int count);
    virtual void EndElement(const wchar_t* name);
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
};
}

namespace GraphicsStructures {
class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~MaterialObjectInstancePropertiesBuilder();
    virtual void ReadAttributes(void* attributeMap);
    virtual void StartChildElement(const wchar_t* name, void* attributeMap);
    virtual bool EndChildElement(const wchar_t* name, void* child, bool* done);
    virtual void EndElement(const wchar_t* name);
    Graphics::MaterialObjectBuilderXML2 builder;
};
}

extern "C" int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

// FUNCTION: 0x00587CF0
void GraphicsStructures::MaterialObjectInstancePropertiesBuilder::EndElement(const wchar_t* name)
{
    if (unk10 != 0) {
        if (_wcsicmp(name, L"MaterialObjectParameters") == 0) {
            builder.unk8(L"MaterialObject");
            return;
        }
        builder.unk8(name);
    }
}
