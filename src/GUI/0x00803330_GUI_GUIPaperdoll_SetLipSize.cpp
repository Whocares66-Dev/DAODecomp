namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x1fc];
    float lipSize;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetLipSize(float value);
};
}

// FUNCTION: 0x00803330
void GUI::GUIPaperdoll::SetLipSize(float value)
{
    SliderWeightFromValue(1, &value, false, true);
    lipSize = value;
    QueueMorphUpdate();
}
