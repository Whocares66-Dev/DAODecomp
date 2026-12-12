#pragma once

#include <stddef.h>

namespace GraphicsStructures
{
// The leaf-card mesh fields read by FillLeafMeshVertices (0x0052C8E0).
struct LeafMesh
{
    unsigned int vertexCount;
    const float (*positions)[3];
    const float (*texCoords)[2];
    const float (*normals)[3];
    unsigned int pad10[2];
    int indexCount;
    const int *indices;
};

// 0x0052C66F..0x0052C679 indexes this table with stride 0x24 and tests
// the optional mesh at +0x20.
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
    const LeafMesh *mesh;
};

// 0x0052C8C2 advances the leaf LOD pointer by 0x48 bytes.
struct LeafLod
{
    char pad00[8];
    unsigned int numLeaves;
    float leafRockScalar;
    float leafRustleScalar;
    int unk14;
    const unsigned char *cardIndices;
    const float *centerCoords;
    int unk20;
    const float *windWeights;
    const float *cornerCoords;
    const float *binormals;
    const float *tangents;
    const float *windWeights1;
    const float *windWeights2;
    const unsigned char *windMatrices1;
    const unsigned char *windMatrices2;
    const LeafCard *cards;
};

// The D3DDECLTYPE_FLOAT16_4 layouts built by SpeedTreeModel::BuildLeafVertexElements.
struct LeafCardVertex
{
    unsigned short position[4];
    unsigned short normal[4];
    unsigned short texture[4];
    unsigned short dimensions[4];
    unsigned short angles[4];
    unsigned short wind[4];
};

struct LeafMeshVertex
{
    unsigned short position[4];
    unsigned short normal[4];
    unsigned short tangentFrameX[4];
    unsigned short tangentFrameY[4];
    unsigned short tangentFrameZ[4];
    unsigned short center[4];
    unsigned short texAndAngle[4];
    unsigned short wind[4];
};
} // namespace GraphicsStructures
