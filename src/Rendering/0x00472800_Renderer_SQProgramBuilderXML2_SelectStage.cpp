// Candidate for 0x00472800 Renderer::SQProgramBuilderXML2::SelectStage.

#define _interlockedbittestandset sdk_bittestandset
#define _interlockedbittestandreset sdk_bittestandreset
#define protected public
#include "ECBase/ECString.h"
#undef protected
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// SubmissionGroup declares primary-template string specializations, while
// ECString supplies a complete wchar_t specialization. Isolate the unused
// constructor declarations without changing std::wstring or either layout.
namespace std {
template<class T> class SubmissionStringDeclarations {
public:
    SubmissionStringDeclarations();
    ~SubmissionStringDeclarations();
};
}
#define basic_string SubmissionStringDeclarations
#include "Renderer/SubmissionGroup.h"
#undef basic_string
namespace Renderer {

class SQProgramBuilderXML2 {
public:
    void SelectStage(unsigned short* name);
private:
    char pad0[0xc];
    SubmissionGroup* group;    // +0x0c
    SubmissionStage* stage;    // +0x10
};

}

// FUNCTION: 0x00472800
void Renderer::SQProgramBuilderXML2::SelectStage(unsigned short* name)
{
    if (group != 0) {
        if (name != 0) {
            SubmissionStage* found = static_cast<SubmissionStage*>(group->FindClass((const wchar_t*)name));
            if (found == 0) {
                SubmissionStage* added = group->AddClass();
                stage = added;
                ((ECBase::ECString*)((char*)added + 0x50))->Assign((const wchar_t*)name);
                return;
            }
            stage = found;
        } else {
            if (stage != 0)
                return;
            stage = group->AddClass();
        }
    }
}
