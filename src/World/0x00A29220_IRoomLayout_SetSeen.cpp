// Candidate for 0x00A29220 IRoomLayout::SetSeen.

class IRoomLayout {
public:
    void SetSeen(int state, int immediate);
    int pad0[0x100 / 4];   // +0x00 .. +0xFF
    int seenState;         // +0x100
};

// FUNCTION: 0x00A29220
void IRoomLayout::SetSeen(int state, int immediate)
{
    seenState = state;
}
