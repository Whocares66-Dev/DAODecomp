#include <wchar.h>

namespace Renderer {

class SQProgramBuilderXML2 {
public:
    void EndElement(wchar_t* name);
    int GetCurrentState();
    int PopState();
private:
    char pad0[0xc];
    int unk0C;   // +0x0C
    int unk10;   // +0x10
};

}

// FUNCTION: 0x00472A80
void Renderer::SQProgramBuilderXML2::EndElement(wchar_t* name)
{
    int state = GetCurrentState();
    if (state != 3) {
        PopState();
        if (_wcsicmp(name, L"SubmissionGroup") == 0 || _wcsicmp(name, L"SubmissionClass") == 0) {
            unk10 = 0;
            unk0C = 0;
        }
    }
}
