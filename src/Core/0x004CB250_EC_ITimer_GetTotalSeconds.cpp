namespace EC {
class ITimer {
public:
    char pad0[0x18];
    double unk18;
    double GetTotalSeconds();
};
}
// FUNCTION: 0x004CB250
double EC::ITimer::GetTotalSeconds()
{
    return unk18;
}
