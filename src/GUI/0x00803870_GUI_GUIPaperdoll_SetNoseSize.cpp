namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x264];
    float noseSize;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetNoseSize(float value);
};
}

// FUNCTION: 0x00803870
void GUI::GUIPaperdoll::SetNoseSize(float value)
{
    SliderWeightFromValue(0x1b, &value, false, true);
    noseSize = value;
    QueueMorphUpdate();
}
