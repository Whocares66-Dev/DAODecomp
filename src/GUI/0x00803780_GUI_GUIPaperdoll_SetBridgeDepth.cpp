namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x250];
    float bridgeDepth;   // +0x250
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetBridgeDepth(float value);
};
}

// FUNCTION: 0x00803780
void GUI::GUIPaperdoll::SetBridgeDepth(float value)
{
    SliderWeightFromValue(0x16, &value, false, true);
    bridgeDepth = value;
    QueueMorphUpdate();
}
