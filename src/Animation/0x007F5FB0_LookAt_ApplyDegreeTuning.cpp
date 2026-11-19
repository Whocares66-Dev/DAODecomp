#include <math.h>

extern float DAT_00c390a0;
extern float DAT_00c390a4;
extern float DAT_00c390a8;
extern float DAT_00c390ac;
extern float DAT_00c390b0;
extern float DAT_00c390b4;
extern float DAT_00c390b8;
extern float DAT_00c390bc;
extern float DAT_00c390c0;
extern float DAT_00c390c4;
extern float DAT_00c390c8;
extern float DAT_00c390cc;
extern float DAT_00c390d0;
extern float DAT_00c390d4;
extern float DAT_00c390d8;
extern float DAT_00c390dc;
extern float DAT_00c390e0;
extern float DAT_00c39104;
extern float DAT_00c39108;
extern float DAT_00c3910c;
extern float DAT_00c39110;
extern float DAT_00c39114;
extern float DAT_00c39118;
extern float DAT_00c39138;
extern float DAT_00c3913c;
extern float DAT_00c39140;
extern float DAT_00c39144;
extern float DAT_00c39148;
extern float DAT_00c3914c;
extern float DAT_00c3916c;
extern float DAT_00c39170;
extern float DAT_00c39174;
extern float DAT_00c39178;
extern float DAT_00c3917c;
extern float DAT_00c39180;

struct LookAt {
    static unsigned char s_degreeTuningEnabled;
    static float s_limitsRadians[18];
    static void __cdecl ApplyDegreeTuning();
};

// FUNCTION: 0x007F5FB0
void __cdecl LookAt::ApplyDegreeTuning()
{
    if (LookAt::s_degreeTuningEnabled != 0) {
        DAT_00c3910c = LookAt::s_limitsRadians[0] * 0.017453279346227646;
        DAT_00c39110 = DAT_00c390a0 * 0.017453279346227646;
        DAT_00c39114 = cos((float)(DAT_00c390a4 * 0.017453279346227646 * 0.5));
        DAT_00c39118 = cos((float)(DAT_00c390a8 * 0.017453279346227646 * 0.5));
        DAT_00c39104 = DAT_00c390ac * 0.017453279346227646;
        DAT_00c39108 = DAT_00c390b0 * 0.017453279346227646;
        DAT_00c39140 = DAT_00c390b4 * 0.017453279346227646;
        DAT_00c39144 = DAT_00c390b8 * 0.017453279346227646;
        DAT_00c39148 = cos((float)(DAT_00c390bc * 0.017453279346227646 * 0.5));
        DAT_00c3914c = cos((float)(DAT_00c390c0 * 0.017453279346227646 * 0.5));
        DAT_00c39138 = DAT_00c390c4 * 0.017453279346227646;
        DAT_00c3913c = DAT_00c390c8 * 0.017453279346227646;
        DAT_00c39174 = DAT_00c390cc * 0.017453279346227646;
        DAT_00c39178 = DAT_00c390d0 * 0.017453279346227646;
        DAT_00c3917c = cos((float)(DAT_00c390d4 * 0.017453279346227646 * 0.5));
        DAT_00c39180 = cos((float)(DAT_00c390d8 * 0.017453279346227646 * 0.5));
        DAT_00c3916c = DAT_00c390dc * 0.017453279346227646;
        DAT_00c39170 = DAT_00c390e0 * 0.017453279346227646;
    }
}
