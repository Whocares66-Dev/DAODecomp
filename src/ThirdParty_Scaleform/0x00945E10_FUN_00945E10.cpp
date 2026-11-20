// Candidate for 0x00945E10 FUN_00945E10. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Source {
    char pad0[0x2c];
    unsigned flags;
    char pad30[0x0c];
    unsigned value3c;
    unsigned value40;
    unsigned value44;
    unsigned value48;
};

struct Target {
    Source* source;
    unsigned value4;
    unsigned value8;
    unsigned valuec;
    unsigned value10;
    unsigned value14;
    unsigned value18;
    unsigned value1c;
    float value20;
    Target(Source* s);
};

// FUNCTION: 0x00945E10
Target::Target(Source* s) {
    source = s;
    value4 = s->value3c;
    value8 = s->value3c;
    valuec = s->value40;
    value10 = s->value44;
    value14 = s->value48;
    value18 = 0;
    value1c = s->value40;
    volatile float temp;
    if (s->flags & 2)
        temp = 0.05000000074505806f;
    else
        temp = 1.0f;
    value20 = temp;
}
