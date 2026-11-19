class CGameEffect {
public:
    int pad0[0x0b];
    int duration;
    int elapsed;
    void AddElapsed(int delta);
};

// FUNCTION: 0x0079F2A0
void CGameEffect::AddElapsed(int delta)
{
    elapsed = (duration < elapsed + delta) ? duration : elapsed + delta;
}
