struct ScaleformInitData {
    volatile unsigned f0, f1; unsigned pad[3]; volatile unsigned f5,f6,f7,f8,f9,f10,f11,f12,f13,f14,f15,f16,f17,f18,f19,f20,f21,f22,f23,f24,f25,f26,f27,f28,f29;
    ScaleformInitData();
};
// FUNCTION: 0x009E2DA0
ScaleformInitData::ScaleformInitData() : f0(0x400), f1(0x400)
{
    f5=0; f6=0; f7=0; f8=0; f9=0x100;
    f10=0; f11=0; f12=0; f13=0; f14=0x100;
    f15=0; f16=0; f17=0; f18=0; f19=0x10;
    f20=0; f21=0; f22=0; f23=0; f24=0x100;
    f25=0; f26=0; f27=0; f28=0; f29=0x40;
}

