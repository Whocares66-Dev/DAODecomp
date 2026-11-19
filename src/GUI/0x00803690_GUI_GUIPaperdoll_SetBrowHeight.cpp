namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x23C];
    float browHeight;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetBrowHeight(float value);
};
}

// FUNCTION: 0x00803690
void GUI::GUIPaperdoll::SetBrowHeight(float value)
{
    SliderWeightFromValue(0x11, &value, false, true);
    browHeight = value;
    QueueMorphUpdate();
}
