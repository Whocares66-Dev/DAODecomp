// Candidate for 0x00472850 Renderer::SQProgramBuilderXML2::ParseForceDraw.

#include "Renderer/SubmissionClass.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    wstring& operator=(const wchar_t* s);
};
}

extern wchar_t g_emptyString[];

namespace Renderer {



class SQProgramBuilderXML2 {
public:
    void ParseForceDraw();
private:
    char pad0[0x10];
    SubmissionClass* submission;   // +0x10
    char pad1[0x10];
    std::wstring text;             // +0x24
};

}

// FUNCTION: 0x00472850
void Renderer::SQProgramBuilderXML2::ParseForceDraw()
{
    submission->SetForceDraw(true);
    text = g_emptyString;
}
