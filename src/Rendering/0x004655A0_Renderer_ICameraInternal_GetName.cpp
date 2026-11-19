namespace Renderer {
class ICameraInternal {
public:
    char pad0[0x100];
    int unk100;
    int* GetName();
};
}
// FUNCTION: 0x004655A0
int* Renderer::ICameraInternal::GetName()
{
    return &unk100;
}
