// Candidate for 0x008112E0 Animation::GetNeutralRotation. Check: python tools/daocheck.py <this file>

#include <stdlib.h>

class Animation {
public:
    static float* GetNeutralRotation();
};

void __cdecl FUN_00AD8980(void);

// FUNCTION: 0x008112E0
float* __cdecl Animation::GetNeutralRotation()
{
    static unsigned int s_guard;
    static float s_identity[4];
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_identity[0] = 0.0f;
        s_identity[1] = 0.0f;
        s_identity[2] = 0.0f;
        s_identity[3] = 1.0f;
        atexit(FUN_00AD8980);
    }
    return s_identity;
}
