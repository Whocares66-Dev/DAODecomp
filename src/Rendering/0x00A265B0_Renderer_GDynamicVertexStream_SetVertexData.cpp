namespace Renderer {
class GDynamicVertexStream {
public:
    int unk00;
    int unk04;
    int unk08;
    void* unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    char pad0[0x80 - 0x34];
    int unk80;
    int unk84;
    unsigned char unk88;
    unsigned char unk89;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    void SetVertexData(void* vertices, int count, int format);
};
}

// FUNCTION: 0x00A265B0
void Renderer::GDynamicVertexStream::SetVertexData(void* vertices, int count, int format)
{
    unk08 = (int)vertices;
    unk18 = count;
    unk10 = format;
    unk88 = 0;
    unk14 = 4;
    switch (format) {
    case 0:
        unk14 = 0;
        break;
    case 3:
        unk14 = 8;
        break;
    case 4:
        unk14 = 0xc;
        break;
    }
}
