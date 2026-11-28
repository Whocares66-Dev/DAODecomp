class FloatSink
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SetValue(float value);
};

class ClampedUnitFloat
{
  public:
    int unk0;
    FloatSink sink;
    int pad8[3];
    unsigned char unk14;
    void SetValue(float value);
};

// FUNCTION: 0x0069F8D0
void ClampedUnitFloat::SetValue(float value)
{
    if (value != 0.0f && value != 1.0f)
    {
        unk14 = 0;
    }
    float r;
    if (value > 0.0f && value < 1.0f)
        r = value;
    else if (!(value > 0.0f))
        r = 0.0f;
    else
        r = 1.0f;
    sink.SetValue(r);
}
