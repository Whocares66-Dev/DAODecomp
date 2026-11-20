struct InnerState {
    int pad[11];
    unsigned char flags;
};

struct OuterState {
    int pad[4];
    InnerState* state;
    void SetEnabled(bool enabled);
};

// FUNCTION: 0x009DB950
void OuterState::SetEnabled(bool enabled)
{
    if (enabled)
        state->flags |= 8;
    else
        state->flags &= 0xf7;
}
