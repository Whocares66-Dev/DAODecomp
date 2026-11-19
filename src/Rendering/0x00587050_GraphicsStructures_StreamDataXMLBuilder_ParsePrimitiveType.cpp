// Candidate for 0x00587050 GraphicsStructures::StreamDataXMLBuilder::ParsePrimitiveType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <wchar.h>

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    int ParsePrimitiveType(const wchar_t* name);
};
}

// FUNCTION: 0x00587050
int GraphicsStructures::StreamDataXMLBuilder::ParsePrimitiveType(const wchar_t* name)
{
    return (_wcsicmp(name, L"TRIANGLES") != 0) ? -1 : 0;
}
