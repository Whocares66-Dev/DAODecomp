#include <wchar.h>
#include "XMLParser3000/XMLNodeBuilder.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/XMLBuilder.h"  // verified class header (tools/adopt.py)

namespace GraphicsStructures {

}

namespace XMLParser3000 {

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
