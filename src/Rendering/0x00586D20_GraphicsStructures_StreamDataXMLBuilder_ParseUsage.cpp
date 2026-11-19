#include <wchar.h>

namespace GraphicsStructures {
class XMLBuilder {
public:
    virtual ~XMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes) = 0;
    virtual void Finish() = 0;
    int unk4;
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
};
}

namespace GraphicsStructures {
class StreamDataXMLBuilder : public GraphicsStructures::XMLBuilder, public XMLParser3000::XMLNodeBuilder {
public:
    virtual ~StreamDataXMLBuilder();
    virtual void ReadAttributes(const wchar_t **attributes);
    virtual void Finish();
    int ParseUsage(const wchar_t* name);
    int unk4;
};
}

// FUNCTION: 0x00586D20
int GraphicsStructures::StreamDataXMLBuilder::ParseUsage(const wchar_t* name)
{
    if (_wcsicmp(name, L"POSITION") == 0) {
        return 0;
    }
    if (_wcsicmp(name, L"BLENDWEIGHT") == 0) {
        return 1;
    }
    if (_wcsicmp(name, L"BLENDINDICES") == 0) {
        return 2;
    }
    if (_wcsicmp(name, L"NORMAL") == 0) {
        return 3;
    }
    if (_wcsicmp(name, L"PSIZE") == 0) {
        return 4;
    }
    if (_wcsicmp(name, L"TEXCOORD") == 0) {
        return 5;
    }
    if (_wcsicmp(name, L"TANGENT") == 0) {
        return 6;
    }
    if (_wcsicmp(name, L"BINORMAL") == 0) {
        return 7;
    }
    if (_wcsicmp(name, L"TESSFACTOR") == 0) {
        return 8;
    }
    if (_wcsicmp(name, L"POSITIONT") == 0) {
        return 9;
    }
    if (_wcsicmp(name, L"COLOR") == 0) {
        return 10;
    }
    if (_wcsicmp(name, L"FOG") == 0) {
        return 11;
    }
    if (_wcsicmp(name, L"DEPTH") == 0) {
        return 12;
    }
    return _wcsicmp(name, L"SAMPLE") == 0 ? 13 : -1;
}
