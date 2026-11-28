#include "LookAt/PartConfig.h"

// From src/Animation/0x007F5C40_LookAt_PartConfig_Load.cpp
// FUNCTION: 0x007F5C40
void LookAt::PartConfig::Load(C2DASource *gdaTable, unsigned int rowId)
{
    gdaTable->GetIntByRowId(rowId, 0xe7e6a1ac, &centreRow);
    gdaTable->GetIntByRowId(rowId, 0xbdcc8db6, &upRow);
    gdaTable->GetIntByRowId(rowId, 0x351a7c8, &downRow);
    float *p0 = &minSpeed;
    gdaTable->GetFloatByRowId(rowId, 0xdb26d384, p0);
    float *p1 = &maxSpeed;
    gdaTable->GetFloatByRowId(rowId, 0xb5a85ae, p1);
    float *p2 = &slowCos;
    gdaTable->GetFloatByRowId(rowId, 0xd7c2bef0, p2);
    float *p3 = &fastCos;
    gdaTable->GetFloatByRowId(rowId, 0x2f08bee7, p3);
    float *p4 = &maxAllowedYaw;
    gdaTable->GetFloatByRowId(rowId, 0x7e06fd39, p4);
    float *p5 = &maxAllowedPitch;
    gdaTable->GetFloatByRowId(rowId, 0xdd4f889a, p5);
    float *p6 = &minAnimYaw;
    gdaTable->GetFloatByRowId(rowId, 0x926b199e, p6);
    float *p7 = &maxAnimYaw;
    gdaTable->GetFloatByRowId(rowId, 0xa4877bf, p7);
    float *p8 = &minAnimPitch;
    gdaTable->GetFloatByRowId(rowId, 0xdaf76ae3, p8);
    float *p9 = &maxAnimPitch;
    gdaTable->GetFloatByRowId(rowId, 0xc04d2885, p9);

    const double k = 0.017453279346227646;
    *p0 = (float)(*p0 * k);
    *p1 = (float)(*p1 * k);
    float y = (float)(*p4 * k);
    *p4 = y;
    float p = (float)(*p5 * k);
    *p5 = p;
    float ymin = (float)(*p6 * k);
    *p6 = ymin;
    float ymax = (float)(*p7 * k);
    *p7 = ymax;
    float pmin = (float)(*p8 * k);
    *p8 = pmin;
    float pmax = (float)(*p9 * k);
    *p9 = pmax;
    *p2 = (float)cos((float)((float)(*p2 * k) * 0.5));
    *p3 = (float)cos((float)((float)(*p3 * k) * 0.5));
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
    *p4 = MIN(MAX(y, 0.0f), ymax);
    *p4 = MIN(MAX(*p4, 0.0f), -ymin);
    *p5 = MIN(MAX(p, 0.0f), pmax);
    *p5 = MIN(MAX(*p5, 0.0f), -pmin);
}
