#include <windows.h>

class CSpeedTreeRT
{
  public:
    unsigned int GetNumLeafLodLevels();
};

class CSpeedWind
{
  public:
    unsigned int GetNumLeafAngleMatrices();
};

namespace SpeedTree
{
void __cdecl PackVec3ToHalf4(void *dst, void *src, int count);
}

namespace Math
{
void __cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);
}

namespace GraphicsStructures
{

class SpeedTreeModel
{
  public:
    int pad0[0xf8 / 4];
    void *library;
    int pad1a[(0x730 - 0xfc) / 4];
    unsigned int vertexSize;
    int pad1[(0xaac - 0x734) / 4];
    unsigned int kindMask;
    int pad2[(0xab8 - 0xab0) / 4];
    int unusedAB8;
    int *field_0xABC;
    int *field_0xAC0;
    void FillLeafMeshVertices(void *dest, void *geometry);
};

// FUNCTION: 0x0052C8E0
void SpeedTreeModel::FillLeafMeshVertices(void *dest, void *geometry)
{
    SpeedTreeModel *self = this;
    if ((self->kindMask & 8) == 0)
    {
        return;
    }
    unsigned int numLod = ((CSpeedTreeRT *)self)->GetNumLeafLodLevels();
    int vtxBase = 0;
    unsigned int numAngles = ((CSpeedWind *)((char *)self->library + 4))->GetNumLeafAngleMatrices();
    int destOff = 0;
    unsigned int lod = 0;
    if (numLod > 0)
    {
        int *g = (int *)((char *)geometry + 8);
        do
        {
            field_0xAC0[lod] = vtxBase;
            int base = 0;
            int i = 0;
            if (0 < g[0])
            {
                do
                {
                    int *puVar1 = *(int **)((char *)g[0xf] + 0x20 +
                                            (unsigned int)(*(unsigned char *volatile *)(g + 4))[i] * 0x24);
                    if (puVar1 != 0 && 2 < puVar1[6])
                    {
                        int vOff = 0;
                        unsigned int j = 0;
                        int iVar10 = base;
                        if ((unsigned int)*puVar1 > 0)
                        {
                            do
                            {
                                char *dst = (char *)dest + vOff + base + destOff;
                                SpeedTree::PackVec3ToHalf4(dst, (char *)puVar1[1] + j * 12, 1);
                                SpeedTree::PackVec3ToHalf4(dst + 8, (char *)puVar1[3] + j * 12, 1);
                                float p0[4];
                                p0[0] = *(float *)((char *)g[10] + i * 0x30);
                                p0[1] = *(float *)((char *)g[9] + i * 0x30);
                                p0[2] = *(float *)((char *)g[8] + i * 0x30);
                                p0[3] = 1.0f;
                                Math::FloatsToHalfFloats((unsigned short *)(dst + 0x10), (const float *)p0, 4);
                                float p1[4];
                                p1[0] = *(float *)(*(char *volatile *)(g + 10) + i * 0x30 + 4);
                                p1[1] = *(float *)((char *)g[9] + i * 0x30 + 4);
                                p1[2] = *(float *)(*(char *volatile *)(g + 8) + i * 0x30 + 4);
                                p1[3] = 1.0f;
                                Math::FloatsToHalfFloats((unsigned short *)(dst + 0x18), (const float *)p1, 4);
                                float p2[4];
                                p2[0] = *(float *)(*(char *volatile *)(g + 10) + i * 0x30 + 8);
                                p2[1] = *(float *)((char *)g[9] + i * 0x30 + 8);
                                p2[2] = *(float *)(*(char *volatile *)(g + 8) + i * 0x30 + 8);
                                p2[3] = 1.0f;
                                Math::FloatsToHalfFloats((unsigned short *)(dst + 0x20), (const float *)p2, 4);
                                SpeedTree::PackVec3ToHalf4(dst + 0x28, (char *)g[5] + i * 12, 1);
                                float p3[4];
                                p3[0] = *(float *)((char *)puVar1[2] + j * 8);
                                p3[1] = *(float *)((char *)puVar1[2] + j * 8 + 4);
                                p3[2] = (float)(i % (int)numAngles);
                                p3[3] = *(float *)(*(char *volatile *)(g + 7) + i * 4);
                                Math::FloatsToHalfFloats((unsigned short *)(dst + 0x30), (const float *)p3, 4);
                                float p4[4];
                                p4[0] = (float)((unsigned char *)g[0xd])[i];
                                p4[1] = *(float *)((char *)g[0xb] + i * 4);
                                p4[2] = (float)((unsigned char *)g[0xe])[i];
                                p4[3] = *(float *)((char *)g[0xc] + i * 4);
                                Math::FloatsToHalfFloats((unsigned short *)(dst + 0x38), (const float *)p4, 4);
                                vOff = vOff + vertexSize;
                                j = j + 1;
                                iVar10 = base;
                            } while (j < (unsigned int)*puVar1);
                        }
                        unsigned int indexBase = (unsigned int)(destOff + iVar10) / vertexSize;
                        int k = 0;
                        if (0 < puVar1[6])
                        {
                            int iVar5 = vtxBase * 4;
                            do
                            {
                                *(unsigned int *)((char *)field_0xABC + iVar5) =
                                    *(int *)((char *)puVar1[7] + k * 4) + indexBase;
                                k = k + 1;
                                iVar5 = iVar5 + 4;
                            } while (k < puVar1[6]);
                        }
                        vtxBase = vtxBase + puVar1[6];
                        base = base + vOff;
                    }
                    i = i + 1;
                } while (i < g[0]);
            }
            destOff = destOff + base;
            lod = lod + 1;
            g = g + 0x12;
        } while (lod < numLod);
    }
}

} // namespace GraphicsStructures
