// Candidate for 0x0079C370 CreatureProperty::SetLimits.

class CreatureProperty {
public:
    int pad0[11];   // +0x00..+0x2B
    float minimum;  // +0x2C
    int unk30;      // +0x30
    float maximum;  // +0x34

    void SetLimits(float maximum, float minimum);
};

// FUNCTION: 0x0079C370
void CreatureProperty::SetLimits(float maximum, float minimum)
{
    this->maximum = maximum;
    this->minimum = minimum;
}
