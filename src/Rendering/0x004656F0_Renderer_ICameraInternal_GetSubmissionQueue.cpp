namespace Renderer {
class ICameraInternal {
public:
    char pad0[0x8];
    int unk8;
    int GetSubmissionQueue(int a0);
};
}
// FUNCTION: 0x004656F0
int Renderer::ICameraInternal::GetSubmissionQueue(int a0)
{
    return unk8;
}
