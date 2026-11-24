#include "../../include/Math/Matrix4x4f.h"

// FUNCTION: 0x004662D0
void __stdcall Math::Matrix4x4f::Inverse(float* out, float* in)
{

float fVar2;

float fVar4;

float fVar6;

float fVar8;

float fVar10;

float fVar12;

float fVar14;

float fVar16;

float fVar18;

float fVar20;

float fVar22;

float fVar24;

float fVar26;

float fVar28;

float fVar30;

  

  float fVar1_0 = in[12];

  float fVar2_0 = in[13];

  float fVar3_0 = in[14];

  float fVar4_0 = in[15];

  float fVar5_0 = *in;

  float fVar6_0 = in[1];

  float fVar7_0 = in[2];

  float fVar8_0 = in[3];

  float fVar9_0 = in[4];

  float fVar10_0 = in[5];

  float fVar11_0 = in[6];

  float fVar12_0 = in[7];

  float fVar13_0 = in[8];

  float fVar14_0 = in[9];

  float fVar15_0 = in[10];

  float fVar16_0 = in[11];

  float fVar22_0 = fVar2_0 * fVar13_0 - fVar1_0 * fVar14_0;

  float fVar18_0 = fVar3_0 * fVar13_0 - fVar15_0 * fVar1_0;

  float fVar17_0 = fVar4_0 * fVar13_0 - fVar16_0 * fVar1_0;

  float fVar21_0 = fVar14_0 * fVar3_0 - fVar15_0 * fVar2_0;

  float fVar20_0 = fVar4_0 * fVar14_0 - fVar16_0 * fVar2_0;

  float fVar19_0 = fVar15_0 * fVar4_0 - fVar3_0 * fVar16_0;

  *out = (fVar10_0 * fVar19_0 - fVar11_0 * fVar20_0) + fVar12_0 * fVar21_0;

  out[4] = -(fVar18_0 * fVar12_0 + (fVar19_0 * fVar9_0 - fVar17_0 * fVar11_0));

  out[8] = (fVar20_0 * fVar9_0 - fVar17_0 * fVar10_0) + fVar22_0 * fVar12_0;

  out[12] = -((fVar21_0 * fVar9_0 - fVar18_0 * fVar10_0) + fVar22_0 * fVar11_0);

  float fVar24_0 = -((fVar6_0 * fVar19_0 - fVar7_0 * fVar20_0) + fVar8_0 * fVar21_0);

  out[1] = fVar24_0;

  float fVar29_0 = fVar18_0 * fVar8_0 + (fVar5_0 * fVar19_0 - fVar17_0 * fVar7_0);

  out[5] = fVar29_0;

  float fVar28_0 = -(fVar22_0 * fVar8_0 + (fVar20_0 * fVar5_0 - fVar17_0 * fVar6_0));

  out[9] = fVar28_0;

  float fVar21_1 = fVar22_0 * fVar7_0 + (fVar21_0 * fVar5_0 - fVar18_0 * fVar6_0);

  out[13] = fVar21_1;

  float fVar19_1 = fVar9_0 * fVar4_0 - fVar12_0 * fVar1_0;

  float fVar18_1 = fVar9_0 * fVar2_0 - fVar10_0 * fVar1_0;

  float fVar30_0 = fVar9_0 * fVar3_0 - fVar11_0 * fVar1_0;

  float fVar17_1 = fVar10_0 * fVar3_0 - fVar11_0 * fVar2_0;

  float fVar1_1 = fVar10_0 * fVar4_0 - fVar12_0 * fVar2_0;

  float fVar2_1 = fVar11_0 * fVar4_0 - fVar12_0 * fVar3_0;

  float fVar22_1 = fVar17_1 * fVar8_0 + (fVar2_1 * fVar6_0 - fVar1_1 * fVar7_0);

  out[2] = fVar22_1;

  float fVar20_1 = -(fVar30_0 * fVar8_0 + (fVar2_1 * fVar5_0 - fVar19_1 * fVar7_0));

  out[6] = fVar20_1;

  float fVar19_2 = fVar18_1 * fVar8_0 + (fVar1_1 * fVar5_0 - fVar19_1 * fVar6_0);

  out[10] = fVar19_2;

  float fVar17_2 = -(fVar18_1 * fVar7_0 + (fVar17_1 * fVar5_0 - fVar30_0 * fVar6_0));

  out[14] = fVar17_2;

  float fVar4_1 = fVar14_0 * fVar9_0 - fVar13_0 * fVar10_0;

  float fVar18_2 = fVar15_0 * fVar9_0 - fVar13_0 * fVar11_0;

  float fVar13_1 = fVar16_0 * fVar9_0 - fVar13_0 * fVar12_0;

  float fVar3_1 = fVar15_0 * fVar10_0 - fVar14_0 * fVar11_0;

  float fVar1_2 = fVar16_0 * fVar10_0 - fVar14_0 * fVar12_0;

  float fVar2_2 = fVar11_0 * fVar16_0 - fVar15_0 * fVar12_0;

  float fVar10_1 = -(fVar3_1 * fVar8_0 + (fVar2_2 * fVar6_0 - fVar1_2 * fVar7_0));

  out[3] = fVar10_1;

  float fVar9_1 = fVar18_2 * fVar8_0 + (fVar2_2 * fVar5_0 - fVar13_1 * fVar7_0);

  out[7] = fVar9_1;

  float fVar2_3 = -(fVar4_1 * fVar8_0 + (fVar1_2 * fVar5_0 - fVar6_0 * fVar13_1));

  out[11] = fVar2_3;

  float fVar3_2 = (fVar3_1 * fVar5_0 - fVar18_2 * fVar6_0) + fVar7_0 * fVar4_1;

  out[15] = fVar3_2;

  float fVar1_3 = (out[4]) * fVar6_0 + (*out) * fVar5_0 + (out[8]) * fVar7_0 + (out[12]) * fVar8_0;

  if (!(fVar1_3 == 1.0f)) {

    fVar1_3 = 1.0 / fVar1_3;

    *out = fVar1_3 * (*out);

    out[1] = fVar1_3 * fVar24_0;

    out[2] = fVar1_3 * fVar22_1;

    out[3] = fVar1_3 * fVar10_1;

    out[4] = fVar1_3 * (out[4]);

    out[5] = fVar1_3 * fVar29_0;

    out[6] = fVar1_3 * fVar20_1;

    out[7] = fVar1_3 * fVar9_1;

    out[8] = (out[8]) * fVar1_3;

    out[9] = fVar1_3 * fVar28_0;

    out[10] = fVar1_3 * fVar19_2;

    out[11] *= fVar1_3;

    out[12] = fVar1_3 * (out[12]);

    out[13] = fVar1_3 * fVar21_1;

    out[14] = fVar1_3 * fVar17_2;

    out[15] = fVar3_2 * fVar1_3;

    return;

  }

  return;

}
