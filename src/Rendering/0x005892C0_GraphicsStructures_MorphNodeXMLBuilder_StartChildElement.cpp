#include <windows.h>

extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace XMLParser3000 {
class XMLNodeBuilder { public: virtual ~XMLNodeBuilder(); virtual void ReadAttributes(void* attrs); };
}
namespace GraphicsStructures {
class XMLBuilder {
public:
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual void Finish() = 0;
    int unk4;
};

class StreamDataXMLBuilder : public XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    int pad0[22];
    StreamDataXMLBuilder(void* attributeMap);
    ~StreamDataXMLBuilder();
    virtual void ReadAttributes(const wchar_t** attributes);
    virtual void Finish();
    static void SetFullPrecisionPositions(bool enabled);
};

class TransformBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    char pad[0x9c];
    TransformBuilder(bool a, bool b);
};

class MaterialObjectInstancePropertiesBuilder : public XMLParser3000::XMLNodeBuilder {
public:
    char pad[0x10c];
    MaterialObjectInstancePropertiesBuilder(void* makeMaterialObject);
};

class MorphNodeXMLBuilder {
public:
    char pad0[0x60];
    void* owner;
    void* StartChildElement(const wchar_t* name, void* attributeMap);
};

}

// FUNCTION: 0x005892C0
void* GraphicsStructures::MorphNodeXMLBuilder::StartChildElement(const wchar_t* name, void* attributeMap)
{
    XMLParser3000::XMLNodeBuilder* obj = 0;
    if (_wcsicmp(name, L"Data") == 0) {
        StreamDataXMLBuilder::SetFullPrecisionPositions(true);
        StreamDataXMLBuilder* b = new StreamDataXMLBuilder(attributeMap);
        if (b) obj = (XMLParser3000::XMLNodeBuilder*)((char*)b + 8);
        if (!obj) return 0;
        obj->ReadAttributes(attributeMap);
        return obj;
    }
    if (_wcsicmp(name, L"Translation") == 0) {
        obj = new TransformBuilder(false, false);
        if (!obj) return 0;
        obj->ReadAttributes(attributeMap);
    } else if (_wcsicmp(name, L"MaterialObjectParameters") == 0) {
        obj = new MaterialObjectInstancePropertiesBuilder(owner);
        if (!obj) return 0;
        obj->ReadAttributes(attributeMap);
    }
    return obj;
}

