namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x270];
    float unk270;
    float GetNoseShape();
};
}
// FUNCTION: 0x007FDB80
float GUI::GUIPaperdoll::GetNoseShape()
{
    return unk270;
}
