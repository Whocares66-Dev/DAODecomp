namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Graphics {
class MaterialEffectStageTemp {
public:
    void ReadAttributes(const wchar_t** attributes);
    int pad0[2];
    ECBase::ECString name;
};
}

// FUNCTION: 0x005092F0
void Graphics::MaterialEffectStageTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"id") == 0)
            name.Assign(attributes[i + 1]);
        i += 2;
    } while (attributes[i] != 0);
}
