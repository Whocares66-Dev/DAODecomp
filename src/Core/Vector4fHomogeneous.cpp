#include "Math/Vector4f.h"
#include <math.h>

// FUNCTION: 0x004D4650
Math::Vector4f *Math::Vector4f::NormalizeW() {
  float s = (-fabsf(w) >= 0.0f) ? 1.0f : w;
  float r = 1.0f / s;
  __declspec(align(16)) float t[4];
  t[0] = r;
  t[1] = r;
  t[2] = r;
  t[3] = r;
  __m128 b = _mm_load_ps(t);
  __m128 v = _mm_load_ps(&x);
  v = _mm_mul_ps(v, b);
  _mm_store_ps(&x, v);
  return this;
}

// FUNCTION: 0x004D46C0
Math::Vector4f *__cdecl Math::Vector4f::AddHomogeneous(Vector4f *out,
                                                       const Vector4f *a,
                                                       const Vector4f *b) {
  Math::Vector4f *o = out;
  const Math::Vector4f *pa = a;
  const Math::Vector4f *pb = b;
  o->x = pa->x;
  o->y = pa->y;
  o->z = pa->z;
  o->w = pa->w;
  Math::Vector4f tmp(pb->x, pb->y, pb->z, pb->w);
  o->NormalizeW();
  tmp.NormalizeW();
  float m = (o->w > tmp.w) ? o->w : tmp.w;
  __m128 v = _mm_add_ps(_mm_load_ps(&o->x), _mm_load_ps(&tmp.x));
  _mm_store_ps(&o->x, v);
  o->w = m;
  return out;
}

// FUNCTION: 0x004D4750
Math::Vector4f *__cdecl Math::Vector4f::SubHomogeneous(Vector4f *out,
                                                       const Vector4f *a,
                                                       const Vector4f *b) {
  Math::Vector4f *o = out;
  const float *fa = &a->x;
  const float *fb = &b->x;
  o->x = fa[0];
  o->y = fa[1];
  o->z = fa[2];
  o->w = fa[3];
  Math::Vector4f tmp(fb[0], fb[1], fb[2], fb[3]);
  o->NormalizeW();
  tmp.NormalizeW();
  float m = (o->w > tmp.w) ? o->w : tmp.w;
  *(__m128 *)o = _mm_sub_ps(*(__m128 *)o, *(__m128 *)&tmp);
  o->w = m;
  return out;
}
