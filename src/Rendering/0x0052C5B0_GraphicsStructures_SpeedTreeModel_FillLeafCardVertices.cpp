#include <windows.h>

namespace Math
{
void FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);
}

class CSpeedTreeRT
{
  public:
    unsigned int GetNumLeafLodLevels() const;
};

class CSpeedWind
{
  public:
    unsigned int GetNumLeafAngleMatrices() const;
};

// a leaf-card table entry: 0x24 bytes
struct LeafCard
{
    float width;
    float height;
    float pivotX;
    float pivotY;
    float angleX;
    float angleY;
    const float *texCoords;
    int unk1C;
    int isMesh;
};

// one leaf LOD level: 0x48 bytes
struct LeafLod
{
    int unk00;
    int unk04;
    unsigned int numLeaves;
    float leafRockScalar;
    float leafRustleScalar;
    int unk14;
    const unsigned char *cardIndices;
    const float *centerCoords;
    int unk20;
    const float *windWeights;
    const float *cornerCoords;
    int unk2C;
    int unk30;
    const float *windWeights1;
    const float *windWeights2;
    const unsigned char *windMatrices1;
    const unsigned char *windMatrices2;
    const LeafCard *cards;
};

namespace GraphicsStructures
{

class SpeedTreeModel : public CSpeedTreeRT
{
  public:
    int pad0[0xf8 / 4];
    CSpeedWind *library;
    int pad1[(0x570 - 0xfc) / 4];
    unsigned int leafCardVertexSize;
    int pad2[(0xaac - 0x574) / 4];
    unsigned int kindMask;
    float leafRockScalar;
    float leafRustleScalar;
    void FillLeafCardVertices(void *dest, const LeafLod *leaves);
};

// FUNCTION: 0x0052C5B0
void SpeedTreeModel::FillLeafCardVertices(void *dest, const LeafLod *leaves)
{
    if ((kindMask & 4) != 0)
    {
        unsigned int numLods = GetNumLeafLodLevels();
        unsigned int numAngles = ((CSpeedWind *)((char *)library + 4))->GetNumLeafAngleMatrices();
        leafRockScalar = leaves->leafRockScalar;
        leafRustleScalar = leaves->leafRustleScalar;
        unsigned int lodBase = 0;
        for (unsigned int lod = 0; lod < numLods; ++lod)
        {
            const LeafLod &leaf = leaves[lod];
            unsigned int lodSum = 0;
            unsigned int count = leaf.numLeaves;
            int tbl[6] = {0, 1, 2, 0, 2, 3};
            lodSum = tbl[0];
            for (unsigned int i = 0; i < count; ++i)
            {
                const LeafCard *card = &leaf.cards[leaf.cardIndices[i]];
                if (card->isMesh == 0)
                {
                    unsigned int groupOff = 0;
                    unsigned int k = 0;
                    do
                    {
                        unsigned short *d = (unsigned short *)((char *)dest + groupOff + lodSum + lodBase);
                        int v = tbl[k];
                        float a[4];
                        a[0] = leaf.centerCoords[i * 3];
                        a[1] = leaf.centerCoords[i * 3 + 1];
                        a[2] = leaf.centerCoords[i * 3 + 2];
                        a[3] = 1.0f;
                        Math::FloatsToHalfFloats(d, a, 4);
                        const float *nrm = &leaf.cornerCoords[(v + i * 4) * 3];
                        float b[4];
                        b[0] = nrm[0];
                        b[1] = nrm[1];
                        b[2] = nrm[2];
                        b[3] = 1.0f;
                        Math::FloatsToHalfFloats(d + 4, b, 4);
                        const float *uv = &card->texCoords[v * 2];
                        float c[4];
                        c[0] = uv[0];
                        c[1] = uv[1];
                        c[2] = (float)v;
                        c[3] = 1.0f;
                        Math::FloatsToHalfFloats(d + 8, c, 4);
                        float e[4];
                        e[0] = card->width;
                        e[1] = card->height;
                        e[2] = card->pivotX - 0.5;
                        e[3] = card->pivotY - 0.5;
                        Math::FloatsToHalfFloats(d + 12, e, 4);
                        float f[4];
                        f[0] = card->angleX * 0.01745328f;
                        f[1] = card->angleY * 0.01745328f;
                        f[2] = (float)(i % numAngles);
                        f[3] = leaf.windWeights[i];
                        Math::FloatsToHalfFloats(d + 16, f, 4);
                        float g[4];
                        g[0] = (float)leaf.windMatrices1[i];
                        g[1] = leaf.windWeights1[i];
                        g[2] = (float)leaf.windMatrices2[i];
                        g[3] = leaf.windWeights2[i];
                        Math::FloatsToHalfFloats(d + 20, g, 4);
                        groupOff += leafCardVertexSize;
                        ++k;
                    } while (k < 6);
                    lodSum += groupOff;
                }
            }
            lodBase += lodSum;
        }
    }
}

} // namespace GraphicsStructures
