namespace Eclipse {
class IGraphicsInternal {
public:
    char pad0[0xcb];
    bool unkCB;
    bool GetFlag_0xCB();
};
}
// FUNCTION: 0x0052AE30
bool Eclipse::IGraphicsInternal::GetFlag_0xCB()
{
    return unkCB;
}
