namespace Graphics {
class MaterialArtTexture {
public:
    int pad0[4];
    unsigned short stage;
    int HasSameStage(void* other);
};
}

// FUNCTION: 0x0050F130
int Graphics::MaterialArtTexture::HasSameStage(void* other)
{
    if (this->stage != 0xffff && this->stage == ((Graphics::MaterialArtTexture*)other)->stage) {
        return 1;
    }
    return 0;
}
