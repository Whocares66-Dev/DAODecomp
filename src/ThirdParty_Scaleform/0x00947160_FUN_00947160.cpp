extern float DAT_00B4C0F4;

struct ScaleformSettings00947160 {

    volatile float value0;
    volatile float value4;
    volatile unsigned value8;
    volatile unsigned valueC;
    volatile unsigned value10;
    volatile unsigned value14;
    volatile unsigned value18;
    volatile unsigned value1C;
    volatile unsigned value20;
    volatile unsigned value24;
    volatile unsigned value28;
    volatile unsigned value2C;
    volatile unsigned value30;
    volatile unsigned value34;
    volatile unsigned value38;
    volatile float value3C;
    volatile float value40;
    volatile float value44;
    volatile float value48;
    volatile unsigned char value4C;
};

// Initializes the 0x4d-byte Scaleform settings record with defaults.
// FUNCTION: 0x00947160
ScaleformSettings00947160* __fastcall FUN_00947160(ScaleformSettings00947160* p)
{
    p->value0 = 1.0f;
    p->value4 = DAT_00B4C0F4;
    p->value8 = 0;
    p->valueC = 0;
    p->value10 = 0;
    p->value14 = 0;
    p->value18 = 0x100;
    p->value1C = 0;
    p->value20 = 0;
    p->value24 = 0;
    p->value28 = 0;
    p->value2C = 0x40;
    p->value3C = 1.0f;
    p->value40 = 1.0f;
    p->value30 = 0;
    p->value34 = 0x7fffffff;
    p->value44 = 0.0f;
    p->value38 = 0x80000001;
    p->value48 = 0.0f;
    p->value4C = 0;
    return p;
}




