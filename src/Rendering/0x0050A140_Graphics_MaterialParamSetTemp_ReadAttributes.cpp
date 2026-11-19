extern "C" int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace Graphics {
class MaterialParamSetTemp {
public:
    int pad0[0x34 / 4];
    void ReadAttributes(wchar_t** attributes);
};
}

// FUNCTION: 0x0050A140
void Graphics::MaterialParamSetTemp::ReadAttributes(wchar_t** attributes)
{
    int i = 0;
    while (attributes[i] != 0) {
        if (_wcsicmp(attributes[i], L"Name") == 0) {
            ((ECBase::ECString*)((char*)this + 8))->Assign(attributes[i + 1]);
        }
        i += 2;
    }
}
