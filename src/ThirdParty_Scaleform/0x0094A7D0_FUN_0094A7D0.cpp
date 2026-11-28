struct Source
{
    int pad0[0x2c / 4];
    unsigned flags;
    int pad30[3];
    unsigned value3c, value40, value44, value48;
    unsigned char resultFlag;
    void FUN_009D5810(float);
};
struct ScaleformValue;
struct Target
{
    int pad0[6];
    unsigned value18, value1c;
    unsigned tail;
    Target(ScaleformValue *);
    void FUN_0094A320(Source *);
};
struct ScaleformValue
{
    float value, squaredQuarter;
    int pad8[0x24 / 4];
    unsigned char flags;
    int pad30[0x1c / 4];
    unsigned char resultFlag;
    void FUN_0094A7D0(Source *, float);
};
void __fastcall FUN_009D5830(void *);

// FUNCTION: 0x0094A7D0
void ScaleformValue::FUN_0094A7D0(Source *source, float value)
{
    FUN_009D5830(source);
    source->FUN_009D5810(value);
    source->resultFlag = (unsigned char)((this->flags >> 3) & 1);
    Target target(this);
    while (target.value18 < target.value1c)
        target.FUN_0094A320(source);
}
