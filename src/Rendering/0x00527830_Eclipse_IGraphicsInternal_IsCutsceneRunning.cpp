namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xc9];
    bool unkC9;
    bool IsCutsceneRunning();
};
}
// FUNCTION: 0x00527830
bool Eclipse::IGraphicsInternal::IsCutsceneRunning()
{
    return unkC9;
}
