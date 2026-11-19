namespace Renderer {
class SubmissionStage;
class SubmissionGroup {
public:
    SubmissionStage* AddClass();
};
class SubmissionStage {
public:
    void AddAffinityDirective(void* directive);
};
class SubmissionQueueProgram {
public:
    void Clear(bool keep);
    SubmissionGroup* AddGroup();
    void MakeDefault();
};
void* CreateAffinityDirective(int a, void* b);
}

// FUNCTION: 0x0046CE60
void Renderer::SubmissionQueueProgram::MakeDefault()
{
    Clear(false);
    SubmissionGroup* group = AddGroup();
    SubmissionStage* stage = group->AddClass();
    void* directive = CreateAffinityDirective(0, (void*)0);
    stage->AddAffinityDirective(directive);
}
