class CCObject {
public:
    void UpdateGlow();
};

class CCPlaceable : public CCObject {
public:
    int pad0[0x6e4 / 4];
    int roomSeenState;
    void SetRoomSeenState(int* state);
};

// FUNCTION: 0x0074BDE0
void CCPlaceable::SetRoomSeenState(int* state)
{
    if (roomSeenState != *state) {
        roomSeenState = *state;
        UpdateGlow();
    }
}
