namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x278];
    float unk278;
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);
    void QueueMorphUpdate();
    void SetEarSize(float value);
};
}

// FUNCTION: 0x00803950
void GUI::GUIPaperdoll::SetEarSize(float value)
{
    SliderWeightFromValue(0x20, &value, false, false);
    unk278 = value;
    QueueMorphUpdate();
}
