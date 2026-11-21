extern const float DAT_00B55020;
struct ScaleformState { char pad[12]; volatile float scale; float inverse; };
__forceinline float absval(float x) { return x >= 0.0f ? x : -x; }
__forceinline float maxval(float x, float y) { return x < y ? y : x; }
// Computes scale and inverse from four magnitudes and a margin.
// FUNCTION: 0x009D0B40
void __fastcall FUN_009D0B40(ScaleformState* self, void*, float* p, float margin) {
 float a=absval(p[3]); float b=absval(p[1]); float c=maxval(a,b); float d=absval(p[2]); float e=absval(p[0]); float f=maxval(d,e); float z=maxval(c,f);
 if (z < 0.01f) { self->scale = 1.0f; self->inverse = 1.0f / self->scale; return; }
 float m = (float)(margin + margin + 50.0 + 20.0);
 m = (float)(m < 2000.0 ? (double)DAT_00B55020 : (double)m);
 z += m;
 self->scale = (float)(32766.0 / z);
 self->inverse = 1.0f / self->scale;
}





