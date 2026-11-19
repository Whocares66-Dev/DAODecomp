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
    GDynamicVertexStream();
};
}

// FUNCTION: 0x00A26520
Renderer::GDynamicVertexStream::GDynamicVertexStream()
{
    unk98 = 0;
    unk9C = 0;
    unkA0 = 0;
    unkA4 = 0;
    unkA8 = 0;
    unk08 = 0;
    unk0C = 0;
    unk10 = 0;
    unk18 = 0;
    unk1C = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    unk89 = 0;
    unk8C = 0;
    unk90 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    unk00 = 0;
    unk04 = 0;
}
