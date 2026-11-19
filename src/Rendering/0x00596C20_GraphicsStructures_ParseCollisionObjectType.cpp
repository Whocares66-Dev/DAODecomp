// Candidate for 0x00596C20 GraphicsStructures::ParseCollisionObjectType. Check: python tools/daocheck.py <this file>

namespace ECBase {
class ECString {
public:
    char EqualsNoCase(const wchar_t* other);
};
}

namespace GraphicsStructures {
int __stdcall ParseCollisionObjectType(void* staticValue, void* kinematicValue);
}

// FUNCTION: 0x00596C20
int __stdcall GraphicsStructures::ParseCollisionObjectType(void* staticValue, void* kinematicValue)
{
    ECBase::ECString* s = (ECBase::ECString*)staticValue;
    if (s->EqualsNoCase(L"true") != 0) {
        return 2;
    }
    ECBase::ECString* k = (ECBase::ECString*)kinematicValue;
    char r = k->EqualsNoCase(L"true");
    return (r != 0) ? 1 : 0;
}
