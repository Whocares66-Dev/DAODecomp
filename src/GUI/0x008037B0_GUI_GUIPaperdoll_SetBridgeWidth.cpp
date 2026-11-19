namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x254];
    float bridgeWidth;   // +0x254
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetBridgeWidth(float value);
};
}

// FUNCTION: 0x008037B0
void GUI::GUIPaperdoll::SetBridgeWidth(float value)
{
    SliderWeightFromValue(0x17, &value, false, true);
    bridgeWidth = value;
    QueueMorphUpdate();
}
