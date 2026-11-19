#include <wchar.h>

namespace Renderer {

class SQProgramBuilderXML2 {
public:
    static int __stdcall ParseRenderMode(unsigned short* text);
};

}

// FUNCTION: 0x004725F0
int __stdcall Renderer::SQProgramBuilderXML2::ParseRenderMode(unsigned short* text)
{
    int mode = 4;
    if (text != 0) {
        if (_wcsicmp((const wchar_t*)text, L"multipass") == 0) {
            mode = 0;
        } else if (_wcsicmp((const wchar_t*)text, L"disabled") == 0) {
            mode = 1;
        } else if (_wcsicmp((const wchar_t*)text, L"batched") == 0) {
            mode = 3;
        } else if (_wcsicmp((const wchar_t*)text, L"pass") == 0) {
            mode = 2;
        }
    }
    return mode;
}
