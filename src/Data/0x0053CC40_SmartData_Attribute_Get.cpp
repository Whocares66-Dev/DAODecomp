namespace SmartData {
class Attribute {
public:
    char pad0[0xc];
    int unkC;
    int Get();
};
}
// FUNCTION: 0x0053CC40
int SmartData::Attribute::Get()
{
    return unkC;
}
