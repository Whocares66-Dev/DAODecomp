int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
int __cdecl swscanf(const wchar_t* buffer, const wchar_t* format, ...);

namespace Renderer {
class FBVector4fResource {
public:
    void SetAttribute(wchar_t* name, wchar_t* value);
    int pad0[2];
    int exposeMode;
    int pad10[7];
    unsigned char dirty;
    unsigned char exposed;
    unsigned char animatable;
    unsigned char pad2b;
    int vecRaw[4];
};
}

// FUNCTION: 0x0045EE20
void Renderer::FBVector4fResource::SetAttribute(wchar_t* name, wchar_t* value)
{
    if (_wcsicmp(name, L"value") == 0) {
        int r = swscanf(value, L"%f %f %f %f", &vecRaw[0], &vecRaw[1], &vecRaw[2], &vecRaw[3]);
        dirty = r == 4;
        return;
    }
    if (_wcsicmp(name, L"expose") == 0) {
        if (_wcsicmp(value, L"true") == 0) {
            exposed = 1;
            exposeMode = 0;
            return;
        }
        exposed = 0;
        return;
    }
    if (_wcsicmp(name, L"animatable") == 0) {
        animatable = _wcsicmp(value, L"true") == 0;
    }
}
