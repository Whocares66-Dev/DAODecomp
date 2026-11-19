// Candidate for 0x007F6170 LookAt::ComputeLimitsInDegrees.
#include <math.h>

struct LookAt {
    static float s_limitsRadians[18];
    static void __cdecl ComputeLimitsInDegrees();
};

extern float DAT_00c3910c;
extern float DAT_00c39110;
extern float DAT_00c39114;
extern float DAT_00c39118;
extern float DAT_00c39104;
extern float DAT_00c39108;
extern float DAT_00c39140;
extern float DAT_00c39144;
extern float DAT_00c39148;
extern float DAT_00c3914C;
extern float DAT_00c39138;
extern float DAT_00c3913C;
extern float DAT_00c39174;
extern float DAT_00c39178;
extern float DAT_00c3917C;
extern float DAT_00c39180;
extern float DAT_00c3916C;
extern float DAT_00c39170;

extern double DAT_00af0e50;

// FUNCTION: 0x007F6170
void __cdecl LookAt::ComputeLimitsInDegrees()
{
    float t;
    LookAt::s_limitsRadians[0] = (float)(DAT_00c3910c * DAT_00af0e50);
    LookAt::s_limitsRadians[1] = (float)(DAT_00c39110 * DAT_00af0e50);
    t = (float)acos((double)DAT_00c39114);
    LookAt::s_limitsRadians[2] = (float)(t * DAT_00af0e50 * 2.0);
    t = (float)acos((double)DAT_00c39118);
    LookAt::s_limitsRadians[3] = (float)(t * DAT_00af0e50 * 2.0);
    LookAt::s_limitsRadians[4] = (float)(DAT_00c39104 * DAT_00af0e50);
    LookAt::s_limitsRadians[5] = (float)(DAT_00c39108 * DAT_00af0e50);
    LookAt::s_limitsRadians[6] = (float)(DAT_00c39140 * DAT_00af0e50);
    LookAt::s_limitsRadians[7] = (float)(DAT_00c39144 * DAT_00af0e50);
    t = (float)acos((double)DAT_00c39148);
    LookAt::s_limitsRadians[8] = (float)(t * DAT_00af0e50 * 2.0);
    t = (float)acos((double)DAT_00c3914C);
    LookAt::s_limitsRadians[9] = (float)(t * DAT_00af0e50 * 2.0);
    LookAt::s_limitsRadians[10] = (float)(DAT_00c39138 * DAT_00af0e50);
    LookAt::s_limitsRadians[11] = (float)(DAT_00c3913C * DAT_00af0e50);
    LookAt::s_limitsRadians[12] = (float)(DAT_00c39174 * DAT_00af0e50);
    LookAt::s_limitsRadians[13] = (float)(DAT_00c39178 * DAT_00af0e50);
    t = (float)acos((double)DAT_00c3917C);
    LookAt::s_limitsRadians[14] = (float)(t * DAT_00af0e50 * 2.0);
    t = (float)acos((double)DAT_00c39180);
    LookAt::s_limitsRadians[15] = (float)(t * DAT_00af0e50 * 2.0);
    LookAt::s_limitsRadians[16] = (float)(DAT_00c3916C * DAT_00af0e50);
    LookAt::s_limitsRadians[17] = (float)(DAT_00c39170 * DAT_00af0e50);
}
