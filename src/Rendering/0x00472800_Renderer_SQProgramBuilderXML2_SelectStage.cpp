// Candidate for 0x00472800 Renderer::SQProgramBuilderXML2::SelectStage.

namespace ECBase {
class ECString {
public:
    void Assign(unsigned short* s);
};
}

namespace Renderer {

class SubmissionStage {
public:
    char pad0[0x50];
    ECBase::ECString name;     // +0x50
};

class SubmissionGroup {
public:
    SubmissionStage* FindClass(unsigned short* name);
    SubmissionStage* AddClass();
};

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
            SubmissionStage* found = group->FindClass(name);
            if (found == 0) {
                SubmissionStage* added = group->AddClass();
                stage = added;
                added->name.Assign(name);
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
