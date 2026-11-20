#include <intrin.h>
extern float DAT_ADEF1C;
extern float DAT_AE7104;
struct Record {
    int f0,f4,f8; float fc; int f10,f14; float f18,f1c,f20,f24,f28;
    int f2c,f30,f34,f38,f3c; unsigned char f40; int f44,f48,f4c,f50,f54,f58,f5c,f60,f64,f68;
    Record();
};
// Initializes a 0x6C-byte Scaleform data record.
// FUNCTION: 0x009D0E80
Record::Record() {
    fc=DAT_ADEF1C; f0=3; _ReadWriteBarrier(); f18=0.0f; f4=2; _ReadWriteBarrier(); f1c=0.0f; f8=2; _ReadWriteBarrier();
    f20=0.5f; f10=0; _ReadWriteBarrier(); f24=0.5f; f14=0; _ReadWriteBarrier(); f28=1.0f;
    f2c=0; f30=0; f34=0; f38=0; f3c=0x40; f40=0;
    f44=0; f48=0; f4c=0; f50=0; f54=0x40; f58=0; f5c=0; f60=0; f64=0; f68=0x40;
}




