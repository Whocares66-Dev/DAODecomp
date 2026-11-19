namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x58];
    int unk58;
    int GetCurrentScene();
};
}
// FUNCTION: 0x0052AE60
int Eclipse::IGraphicsInternal::GetCurrentScene()
{
    return unk58;
}
