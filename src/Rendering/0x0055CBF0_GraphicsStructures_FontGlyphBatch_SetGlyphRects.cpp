namespace GraphicsStructures {
class FontGlyphBatch {
public:
    void SetGlyphRects(float *rects);
    int pad0[0x38 / 4];
    float glyphRects[0x800 / 4];
    unsigned int unk838;
};
}

// FUNCTION: 0x0055CBF0
void GraphicsStructures::FontGlyphBatch::SetGlyphRects(float *rects)
{
    unsigned int counter = 0;
    int o = 0;
    do {
        int j = 0;
        do {
            glyphRects[o * 4 + j] = rects[(unsigned short)counter++];
            j++;
        } while (j < 4);
        o++;
    } while (o < 0x80);
}
