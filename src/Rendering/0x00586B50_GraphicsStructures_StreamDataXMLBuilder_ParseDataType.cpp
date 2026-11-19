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
    int ParseDataType(const wchar_t* name);
    int unk4;
};
}

// FUNCTION: 0x00586B50
int GraphicsStructures::StreamDataXMLBuilder::ParseDataType(const wchar_t* name)
{
    if (_wcsicmp(name, L"FLOAT1") == 0) {
        return 0;
    }
    if (_wcsicmp(name, L"FLOAT2") == 0) {
        return 1;
    }
    if (_wcsicmp(name, L"FLOAT3") == 0) {
        return 2;
    }
    if (_wcsicmp(name, L"FLOAT4") == 0) {
        return 3;
    }
    if (_wcsicmp(name, L"COLOR") == 0) {
        return 4;
    }
    if (_wcsicmp(name, L"UBYTE4") == 0) {
        return 5;
    }
    if (_wcsicmp(name, L"SHORT2") == 0) {
        return 6;
    }
    if (_wcsicmp(name, L"SHORT4") == 0) {
        return 7;
    }
    if (_wcsicmp(name, L"UBYTE4N") == 0) {
        return 8;
    }
    if (_wcsicmp(name, L"SHORT2N") == 0) {
        return 9;
    }
    if (_wcsicmp(name, L"SHORT4N") == 0) {
        return 10;
    }
    if (_wcsicmp(name, L"USHORT2N") == 0) {
        return 11;
    }
    if (_wcsicmp(name, L"USHORT4N") == 0) {
        return 12;
    }
    if (_wcsicmp(name, L"UDEC3") == 0) {
        return 13;
    }
    if (_wcsicmp(name, L"DEC3N") == 0) {
        return 14;
    }
    if (_wcsicmp(name, L"FLOAT16_2") == 0) {
        return 15;
    }
    return _wcsicmp(name, L"FLOAT16_4") == 0 ? 16 : -1;
}
