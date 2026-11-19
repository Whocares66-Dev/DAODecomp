namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xf0];
    int unkF0;
    int GetScaleformRenderer();
};
}
// FUNCTION: 0x0052AE20
int Eclipse::IGraphicsInternal::GetScaleformRenderer()
{
    return unkF0;
}
