class GFxSharedState {
public:
    virtual GFxSharedState* GetState();
    virtual void vf04();
    virtual void vf08();
    virtual int vf0C(int);
    int FUN_0090C2E0(int value);
};

// Calls slot 0x0c on the state returned by slot 0, if present.
// FUNCTION: 0x0090C2E0
int GFxSharedState::FUN_0090C2E0(int value)
{
    GFxSharedState* state = GetState();
    if (state)
        return state->vf0C(value);
    return 0;
}
