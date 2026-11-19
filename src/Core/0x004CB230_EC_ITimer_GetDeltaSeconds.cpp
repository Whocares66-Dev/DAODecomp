namespace EC {
class ITimer {
public:
    char pad0[0x10];
    float unk10;
    float GetDeltaSeconds();
};
}
// FUNCTION: 0x004CB230
float EC::ITimer::GetDeltaSeconds()
{
    return unk10;
}
