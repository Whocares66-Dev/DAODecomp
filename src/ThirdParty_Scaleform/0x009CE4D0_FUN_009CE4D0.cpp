#include <math.h>
#include <stdlib.h>
#include "GFxGradientData.h"  // verified class header (tools/adopt.py)
struct GradientStop { unsigned char position, unk1, unk2, unk3, unk4, unk5, unk6, unk7; };
extern int DAT_00B54ED8[];
#include <string.h>
// Computes a sampling value from the gradient's consecutive stops.
// FUNCTION: 0x009CE4D0
int __fastcall FUN_009CE4D0(GFxGradientData* self, void*, const void* options) {
 if(options && !*((const unsigned char*)options + 0x18)) { int size=*(const int*)((const unsigned char*)options + 0x14); if(!size) { size=64; } if(size != *((const unsigned char*)options + 0x18)) return size; }
 float maximum = 0.0f;
 for (unsigned int i = 1; i < self->field_12; ++i) {
   GradientStop &a = ((GradientStop*)self->data)[i-1], &b = ((GradientStop*)self->data)[i];
   float delta = (float)b.position - (float)a.position;
   if (delta > 0.0f) {
     float v = (float)abs((int)a.unk6 - (int)b.unk6) / delta; if (v > maximum) maximum = v;
     v = (float)abs((int)a.unk5 - (int)b.unk5) / delta; if (v > maximum) maximum = v;
     v = (float)abs((int)a.unk4 - (int)b.unk4) / delta; if (v > maximum) maximum = v;
     v = (float)abs((int)a.unk7 - (int)b.unk7) / delta; if (v > maximum) maximum = v;
   }
 }
 if (maximum == 0.0f) return 64;
 if (self->field_10) maximum = (float)(maximum * 1.5);
 if (self->field_11 == 19) { float a = (float)fabs(self->field_18); if (a > 0.5f) maximum = (float)(maximum / (1.0099999904632568 - a)); }
 if (maximum < 0.0f) maximum = 0.0f;
 maximum = (float)((maximum + 0.18000000715255737) * 5.0);
 unsigned int n = (unsigned int)sqrt(maximum);
 if (n >= 18) n = 17;
 return DAT_00B54ED8[n];
}
