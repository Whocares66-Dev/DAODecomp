class GFxRenderConfig;
class GFxStateBag {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual GFxRenderConfig* GetState(int);
    GFxRenderConfig** GetRenderConfig(GFxRenderConfig** out);
};
// FUNCTION: 0x00510EE0
GFxRenderConfig** GFxStateBag::GetRenderConfig(GFxRenderConfig** out) {
    volatile int unused = 0;
    *out = GetState(1);
    return out;
}
