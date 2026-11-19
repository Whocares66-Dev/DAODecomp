// Candidate for 0x005B3DD0 GraphicsStructures::ParsePrimitiveType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
class ECString {
public:
    char EqualsNoCase(const wchar_t* other);
};
}

namespace GraphicsStructures {
int ParsePrimitiveType(void* primitiveType);
}

// FUNCTION: 0x005B3DD0
int GraphicsStructures::ParsePrimitiveType(void* primitiveType)
{
    ECBase::ECString* s = (ECBase::ECString*)primitiveType;
    char r = s->EqualsNoCase(L"TRIANGLES");
    return (r != 0) - 1;
}
