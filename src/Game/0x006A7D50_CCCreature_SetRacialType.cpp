namespace SmartData {
template <class T>
struct Attribute {
    T Get();
};
}

class CCCreatureStats {
public:
    void SetRacialType(int race);
};

class Stub {
public:
    void SetDword_0x54(int value);
};

class CAppearance {
public:
    int pad0[1];
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;
    int pad1[(0x7C4 - 0x7B4) / 4];
    SmartData::Attribute<CCCreatureStats*> stats;
    void SetRacialType(int race);
};

// FUNCTION: 0x006A7D50
void CCCreature::SetRacialType(int race)
{
    if (stats.Get() != 0)
    {
        stats.Get()->SetRacialType(race);
    }
    if (appearance != 0)
    {
        ((Stub*)appearance)->SetDword_0x54(race);
    }
}
