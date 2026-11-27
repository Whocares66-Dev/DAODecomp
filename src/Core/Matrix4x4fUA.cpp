#include <math.h>
#include <dao_x87.h>
#include "Math/Matrix4x4fUA.h"

// From src/Core/0x00A55F00_Math_Matrix4x4f_Matrix4x4f.cpp
// FUNCTION: 0x00A55F00
Math::Matrix4x4fUA::Matrix4x4fUA() {
  row0.x = 1.0f;
  row0.y = 0.0f;
  row0.z = 0.0f;
  row0.w = 0.0f;
  row1.x = 0.0f;
  row1.z = 0.0f;
  row1.w = 0.0f;
  row2.x = 0.0f;
  row2.y = 0.0f;
  row1.y = 1.0f;
  row2.z = 1.1f;
  row2.w = 0.0f;
  row3.x = 0.0f;
  row3.y = 0.0f;
  row3.z = 0.0f;
  row3.w = 1.0f;
}

// From src/Core/0x00A55F40_Math_Matrix4x4f_RotateAxis.cpp
// FUNCTION: 0x00A55F40
void Math::Matrix4x4fUA::RotateAxis(float angleDegrees, float x, float y,
                                    float z) {
  float c;
  DAO_SinCos((float)(angleDegrees / 57.295780181884766), &angleDegrees, &c);
  float s = angleDegrees;
  float t = (float)(1.0 - c);
  Floats()[0] = t * x * x + c;
  Floats()[1] = t * x * y + s * z;
  Floats()[2] = t * x * z - s * y;
  Floats()[3] = 0.0f;
  Floats()[4] = t * x * y - s * z;
  Floats()[5] = t * y * y + c;
  Floats()[6] = t * y * z + s * x;
  Floats()[7] = 0.0f;
  Floats()[8] = t * x * z + s * y;
  Floats()[9] = t * y * z - s * x;
  Floats()[10] = t * z * z + c;
  Floats()[11] = 0.0f;
  Floats()[12] = 0.0f;
  Floats()[13] = 0.0f;
  Floats()[14] = 0.0f;
  Floats()[15] = 1.0f;
}

// From src/Core/0x00A56050_Math_Matrix4x4f_Multiply3x3.cpp
// FUNCTION: 0x00A56050
Math::Matrix4x4fUA
Math::Matrix4x4fUA::Multiply3x3(const Matrix4x4fUA &right) const {
  Matrix4x4fUA r;
  r.Floats()[0] = right.Floats()[0] * Floats()[0] +
                  right.Floats()[4] * Floats()[1] +
                  right.Floats()[8] * Floats()[2];
  r.Floats()[1] = right.Floats()[1] * Floats()[0] +
                  right.Floats()[5] * Floats()[1] +
                  Floats()[2] * right.Floats()[9];
  r.Floats()[2] = right.Floats()[2] * Floats()[0] +
                  right.Floats()[6] * Floats()[1] +
                  Floats()[2] * right.Floats()[10];
  r.Floats()[4] = Floats()[5] * right.Floats()[4] +
                  Floats()[4] * right.Floats()[0] +
                  right.Floats()[8] * Floats()[6];
  r.Floats()[5] = right.Floats()[5] * Floats()[5] +
                  right.Floats()[1] * Floats()[4] +
                  right.Floats()[9] * Floats()[6];
  r.Floats()[6] = right.Floats()[6] * Floats()[5] +
                  right.Floats()[2] * Floats()[4] +
                  right.Floats()[10] * Floats()[6];
  r.Floats()[8] = Floats()[9] * right.Floats()[4] +
                  Floats()[8] * right.Floats()[0] +
                  right.Floats()[8] * Floats()[10];
  r.Floats()[9] = Floats()[9] * right.Floats()[5] +
                  Floats()[8] * right.Floats()[1] +
                  right.Floats()[9] * Floats()[10];
  r.Floats()[10] = right.Floats()[6] * Floats()[9] +
                   Floats()[8] * right.Floats()[2] +
                   right.Floats()[10] * Floats()[10];
  return r;
}

// From src/Core/0x00A56900_Math_Matrix4x4f_RotateX.cpp
// FUNCTION: 0x00A56900
void Math::Matrix4x4fUA::RotateX(float degrees) {
  Matrix4x4fUA m;
  float s, c;
  DAO_SinCos(degrees / 57.295780181884766, &s, &c);
  m.Floats()[0] = 1.0f;
  m.Floats()[1] = 0.0f;
  m.Floats()[2] = 0.0f;
  m.Floats()[4] = 0.0f;
  m.Floats()[5] = c;
  m.Floats()[6] = s;
  m.Floats()[8] = 0.0f;
  m.Floats()[9] = -s;
  m.Floats()[10] = c;
  struct Mat4 {
    float v[16];
  };
  *(Mat4 *)this = *(Mat4 *)&m.Multiply3x3(*this);
}

// From src/Core/0x00A569B0_Math_Matrix4x4f_RotateY.cpp
// FUNCTION: 0x00A569B0
void Math::Matrix4x4fUA::RotateY(float degrees) {
  Matrix4x4fUA m;
  float s, c;
  DAO_SinCos(degrees / 57.295780181884766, &s, &c);
  m.Floats()[0] = c;
  m.Floats()[1] = 0.0f;
  m.Floats()[2] = -s;
  m.Floats()[4] = 0.0f;
  m.Floats()[5] = 1.0f;
  m.Floats()[6] = 0.0f;
  m.Floats()[8] = s;
  m.Floats()[9] = 0.0f;
  m.Floats()[10] = c;
  struct Mat4 {
    float v[16];
  };
  *(Mat4 *)this = *(Mat4 *)&m.Multiply3x3(*this);
}

// From src/Core/0x00A56A60_Math_Matrix4x4f_RotateZ.cpp
// FUNCTION: 0x00A56A60
void Math::Matrix4x4fUA::RotateZ(float degrees) {
  Matrix4x4fUA m;
  float rad = degrees / 57.295780181884766;
  float s, c;
  DAO_SinCos(rad, &s, &c);
  m.Floats()[0] = c;
  m.Floats()[1] = s;
  m.Floats()[2] = 0.0f;
  m.Floats()[4] = -s;
  m.Floats()[5] = c;
  m.Floats()[6] = 0.0f;
  m.Floats()[8] = 0.0f;
  m.Floats()[9] = 0.0f;
  m.Floats()[10] = 1.0f;
  struct Mat4 {
    float v[16];
  };
  *(Mat4 *)this = *(Mat4 *)&m.Multiply3x3(*this);
}
