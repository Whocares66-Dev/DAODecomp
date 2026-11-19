// Candidate for 0x006A0180 CCCreature::GetCastRecord. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CastRecordHolder {
public:
    void Get();
};

class CCCreature {
public:
    int pad0[0xB54 / 4];         // 0x000 - 0xB53
    CastRecordHolder castRecord; // 0xB54
    void GetCastRecord();
};

// FUNCTION: 0x006A0180
void CCCreature::GetCastRecord()
{
    castRecord.Get();
}
