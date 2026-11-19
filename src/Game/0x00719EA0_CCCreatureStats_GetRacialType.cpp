namespace SmartData {
    class Attribute {
    public:
        int Get();
    };
}

class CCCreatureStats {
public:
    char pad0[0xb0];
    int GetRacialType();
};

// FUNCTION: 0x00719EA0
int CCCreatureStats::GetRacialType() {
    return ((SmartData::Attribute*)((char*)this + 0xb0))->Get();
}
