struct GFxDisplayTransform { int x,y; double xscale,yscale,rotation; float m[6]; };
struct FUN_009966E0_owner { float* FUN_009966E0(); };
struct GFxCharacterX {
 char pad0[0x48]; float matrix[6]; char pad60[0x3c]; FUN_009966E0_owner* unk9C; char padA0[0x24]; unsigned short unkC4;
 GFxDisplayTransform* GetDisplayTransform(GFxDisplayTransform*) const;
 void FUN_0097C210(const GFxDisplayTransform&);
 GFxDisplayTransform* FUN_0092C6C0(GFxDisplayTransform*, bool);
};
// Updates the display transform using the transformed point when dirty.
// FUNCTION: 0x0092C6C0
GFxDisplayTransform* GFxCharacterX::FUN_0092C6C0(GFxDisplayTransform* out, bool force) {
 GetDisplayTransform(out);
 if (force || (unkC4 & 0x2000)) {
  float* p = unk9C->FUN_009966E0();
  float xy[2]; xy[0] = p[0]; xy[1] = p[1];
  float m[8];
  for (int i=0;i<6;++i) m[i+2]=matrix[i];
  double x = xy[0];
  double tx = x*((volatile float&)m[2]);
  double y = xy[1];
  tx += y*((volatile float&)m[3]); tx += ((volatile float&)m[4]);
  double ty = xy[0]*((volatile float&)m[5]); ty += xy[1]*((volatile float&)m[6]); ty += ((volatile float&)m[7]);
  out->x = (int)(tx > 0 ? tx + 0.5 : tx - 0.5);
  out->y = (int)(ty > 0 ? ty + 0.5 : ty - 0.5);
  FUN_0097C210(*out);
  unkC4 &= ~0x2000;
 }
 return out;
}








