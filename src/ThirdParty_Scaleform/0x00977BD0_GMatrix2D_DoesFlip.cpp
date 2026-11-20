class GMatrix2D {
public:
    float M00;
    float unk4;
    float unk8;
    float M10;
    float unk10;
    float unk14;
    bool DoesFlip() const;
};

// FUNCTION: 0x00977BD0
bool GMatrix2D::DoesFlip() const
{
    float determinant = unk10 * M00 - M10 * unk4;
    return determinant < 0.0f;
}
