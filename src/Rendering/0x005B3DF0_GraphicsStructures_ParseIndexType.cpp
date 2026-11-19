namespace ECBase {
class ECString {
public:
    char EqualsNoCase(const wchar_t* other);
};
}

namespace GraphicsStructures {
int ParseIndexType(void* indexType);
}

// FUNCTION: 0x005B3DF0
int GraphicsStructures::ParseIndexType(void* indexType)
{
    ECBase::ECString* s = (ECBase::ECString*)indexType;
    if (s->EqualsNoCase(L"Index32") != 0) {
        return 1;
    }
    char r = s->EqualsNoCase(L"Index16");
    return (r != 0) - 1;
}
