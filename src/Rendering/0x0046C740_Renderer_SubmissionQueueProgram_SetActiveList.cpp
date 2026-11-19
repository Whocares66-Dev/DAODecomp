namespace Renderer {
class SubmissionQueueProgram {
public:
    int pad0[0xf];
    int unk3C;
    int pad1[5];
    void* activeList;
    void SetActiveList(unsigned which);
};
}

// FUNCTION: 0x0046C740
void Renderer::SubmissionQueueProgram::SetActiveList(unsigned which)
{
    unk3C = which;
    switch (which) {
    case 1:
        activeList = (char*)this + 0x44;
        return;
    default:
        activeList = (char*)this + 8;
        return;
    }
}
