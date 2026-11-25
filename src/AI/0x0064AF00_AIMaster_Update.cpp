#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)

#include "CClientExoApp.h"



class AIMaster {
public:
    void UpdateState(unsigned int b, int a, unsigned char flag);
    void Update(unsigned char param_1);
};

// FUNCTION: 0x0064AF00
void AIMaster::Update(unsigned char param_1)
{
    int b = 0;
    unsigned int a = 0;
    g_clientExoApp->worldTimer->WorldTime(&b, &a);
    UpdateState(b, a, param_1);
}
