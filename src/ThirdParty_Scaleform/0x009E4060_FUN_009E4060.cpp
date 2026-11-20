struct ScaleformData {
    int pad0[2];
    unsigned char flag;
    int pad0c[9];
    int value30;
    int pad34[4];
    int value44;
    int pad48[4];
    int value58;
    int pad5c[4];
    int value6c;
    int pad70[4];
    int value80;
    int pad84[2];
    int value8c;
    int pad90[24];
    int valuef0;
    int valuef4;
    float valuef8a;
    float valuefca;
    float value100a;
    float value104a;
    int pad108[5];
    int value11c;
    int pad120[22];
    int value178;
    int pad17c[4];
    int value18c;
    int pad190[4];
    int value1a0;
    int pad1a4[4];
    int value1b4;
};
// FUNCTION: 0x009E4060
void __fastcall FUN_009E4060(ScaleformData* p) {
    float first = 1.0000000150474662e30f;
    p->valuef8a = first;
    p->value30 = 0;
    p->valuefca = first;
    p->value44 = 0;
    p->value58 = 0;
    float second = -1.0000000150474662e30f;
    p->value100a = second;
    p->value6c = 0;
    p->value104a = second;
    p->value80 = 0;
    p->value8c = 0;
    p->value11c = 0;
    p->value178 = 0;
    p->value18c = 0;
    p->value1a0 = 0;
    p->value1b4 = 0;
    p->valuef0 = 0;
    p->valuef4 = 0;
    p->flag = 0;
}


