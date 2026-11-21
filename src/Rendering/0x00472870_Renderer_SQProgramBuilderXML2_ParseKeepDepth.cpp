// Candidate for 0x00472870 Renderer::SQProgramBuilderXML2::ParseKeepDepth.

#include <windows.h>
#include "Renderer/SubmissionClass.h"  // verified class header (tools/adopt.py)

extern "C" wchar_t * __cdecl wcstok(wchar_t *string, const wchar_t *delimiters);
int __cdecl _wcsicmp(const wchar_t *string1, const wchar_t *string2);

namespace Renderer {



class SQProgramBuilderXML2 {
public:
    void ParseKeepDepth();
    void SelectStage(unsigned short* name);
private:
    char pad0[0x10];
    SubmissionClass* submission;   // +0x10
};

}

// FUNCTION: 0x00472870
void Renderer::SQProgramBuilderXML2::ParseKeepDepth()
{
    wchar_t* token = wcstok(0, L" \t");
    if (token != 0) {
        SelectStage(0);
        if (_wcsicmp(token, L"copy") == 0) {
            submission->SetKeepCopy(true);
            return;
        }
        if (_wcsicmp(token, L"original") == 0) {
            submission->SetKeepCopy(false);
        }
    }
}
