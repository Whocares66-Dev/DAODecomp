namespace EC {
class WorldTimer {
public:
    char pad0[0x28];
    __int64 unk28;
    __int64 TotalMicroseconds();
};
}
// FUNCTION: 0x00A35A70
__int64 EC::WorldTimer::TotalMicroseconds()
{
    return unk28;
}
