namespace Renderer {
class ICameraInternal {
public:
    char pad0[0x120];
    int unk120;
    int* GetVec120();
};
}
// FUNCTION: 0x00465870
int* Renderer::ICameraInternal::GetVec120()
{
    return &unk120;
}
