namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xc4];
    bool unkC4;
    bool IsFullScreen();
};
}
// FUNCTION: 0x0052AE70
bool Eclipse::IGraphicsInternal::IsFullScreen()
{
    return unkC4;
}
