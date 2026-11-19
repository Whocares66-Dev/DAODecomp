namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0x114];
    bool unk114;
    bool IsGameRenderingEnabled();
};
}
// FUNCTION: 0x0052AE50
bool Eclipse::IGraphicsInternal::IsGameRenderingEnabled()
{
    return unk114;
}
