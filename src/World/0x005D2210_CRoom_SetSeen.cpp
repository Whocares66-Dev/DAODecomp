// Candidate for 0x005D2210 CRoom::SetSeen. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CRoom {
public:
    virtual ~CRoom() {}
    virtual void SetSeen(int seen, bool immediate);
    void StartDarknessFade(int seen, bool immediate);
    int pad0[0xFC / 4];    // +0x04 .. +0xFF (vftable pointer at +0 is implicit)
    int seenState;         // +0x100
};

// FUNCTION: 0x005D2210
void CRoom::SetSeen(int seen, bool immediate)
{
    seenState = seen;
    StartDarknessFade(seen, immediate);
}
