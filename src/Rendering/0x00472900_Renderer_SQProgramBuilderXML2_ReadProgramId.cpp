namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

namespace Renderer {

class SQProgramBuilderXML2Data {
public:
    char pad0[0x18];
    std::wstring text;         // +0x18
};

class SQProgramBuilderXML2 {
public:
    void ReadProgramId(wchar_t** attrs);
    int GetCurrentState();
private:
    char pad0[8];
    SQProgramBuilderXML2Data* data;   // +0x08
};

}

// FUNCTION: 0x00472900
void Renderer::SQProgramBuilderXML2::ReadProgramId(wchar_t** attrs)
{
    int state = GetCurrentState();
    if (state != 3) {
        switch (state) {
        case 1:
            if (_wcsicmp(attrs[0], L"id") == 0) {
                data->text = std::wstring(attrs[1]);
            }
            break;
        }
    }
}
