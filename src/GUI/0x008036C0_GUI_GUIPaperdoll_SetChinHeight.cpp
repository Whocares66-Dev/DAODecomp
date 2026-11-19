namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x240];
    float chinHeight;
    void SliderWeightFromValue(int id, float *value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetChinHeight(float value);
};
}

// FUNCTION: 0x008036C0
void GUI::GUIPaperdoll::SetChinHeight(float value)
{
    SliderWeightFromValue(0x12, &value, false, true);
    chinHeight = value;
    QueueMorphUpdate();
}
