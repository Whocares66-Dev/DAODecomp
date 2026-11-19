// Candidate for 0x00596AA0 GraphicsStructures::ParseEmitterType. Check: python tools/daocheck.py <this file>

namespace ECBase {
class ECString {
public:
    char EqualsNoCase(const wchar_t* s);
};
}

namespace GraphicsStructures {
// FUNCTION: 0x00596AA0
int __stdcall ParseEmitterType(void* name)
{
    return ((ECBase::ECString*)name)->EqualsNoCase(L"Explosion") != 0;
}
}
