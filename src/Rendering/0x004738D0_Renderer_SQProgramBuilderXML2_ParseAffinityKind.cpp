#include <wchar.h>

namespace std {
template<class T>
class list {
public:
    void push_back(const T& v);
    int unk[3];
};
}

namespace Renderer {

class SQProgramBuilderXML2 {
public:
    void ParseAffinityKind(wchar_t* token, int* out);
private:
    char pad0[0x14];
    std::list<int> items;     // +0x14
    char pad1[0x40 - 0x14 - sizeof(std::list<int>)];
    int field_0x40;           // +0x40
};

}

// FUNCTION: 0x004738D0
void Renderer::SQProgramBuilderXML2::ParseAffinityKind(wchar_t* token, int* out)
{
    if (_wcsicmp(token, L"class") == 0) {
        *out = 1;
        return;
    }
    if (_wcsicmp(token, L"material") == 0) {
        *out = 3;
        return;
    }
    if (_wcsicmp(token, L"semantic") == 0) {
        *out = 4;
        return;
    }
    if (_wcsicmp(token, L"attribute") == 0) {
        *out = 2;
        return;
    }
    if (_wcsicmp(token, L"shadowcaster") == 0) {
        *out = 7;
        return;
    }
    if (_wcsicmp(token, L"invisibleshadowcaster") == 0) {
        *out = 8;
        return;
    }
    if (_wcsicmp(token, L"supportsmultipass") == 0) {
        *out = 9;
        return;
    }
    int v = 3;
    items.push_back(v);
    field_0x40 = 4;
    *out = 10;
}
