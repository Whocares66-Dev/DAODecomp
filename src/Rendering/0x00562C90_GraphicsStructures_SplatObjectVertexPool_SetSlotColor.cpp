#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "dao_x87.h"
#include <string.h>

struct SplatVertex {
    float position[3];
    float u, v, u2, v2;
    unsigned int color;
};

// FUNCTION: 0x00562C90
void GraphicsStructures::SplatObjectVertexPool::SetSlotColor(unsigned int id, unsigned int argb, float frame)
{
    if (!unk30)
        return;

    void*& slot = unk4C[id];
    unsigned int bytes = unk2C * unk34;
    unsigned int offset = (unsigned int)slot * bytes;
    unsigned char* dst = (unsigned char*)unk30 + offset;
    memcpy(dst, unk64 + offset, bytes);

    float red = (float)((argb >> 16) & 0xFF);
    float green = (float)((argb >> 8) & 0xFF);
    float blue = (float)(argb & 0xFF);
    float alpha = (float)(argb >> 24);

    SplatVertex* verts = (SplatVertex*)dst;
    for (unsigned int i = 0; i < unk34; ++i) {
        float scaledAlpha = verts[i].v2 * alpha;
        unsigned int a = (unsigned int)DAO_FloatToInt(scaledAlpha);
        unsigned int r = (unsigned int)DAO_FloatToInt(red);
        unsigned int g = (unsigned int)DAO_FloatToInt(green);
        unsigned int b = (unsigned int)DAO_FloatToInt(blue);
        verts[i].color = (((((a << 8) | (r & 0xFF)) << 8) | (g & 0xFF)) << 8) | (b & 0xFF);
        verts[i].u2 = frame;
    }
}
