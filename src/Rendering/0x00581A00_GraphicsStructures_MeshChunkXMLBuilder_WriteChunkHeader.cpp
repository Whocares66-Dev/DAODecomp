namespace Gff4 {

class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class FlatRef {
public:
    void SetStringField(unsigned int fieldId, void* text);
    TemplateView* GetTemplateView(void* out);
    void SetDwordField(void* field, const unsigned int* v);
};

}

namespace GraphicsStructures {

class MeshChunkXMLBuilder {
public:
    int pad0[6];      // +0x00 .. +0x17
    void* meshChunk;  // +0x18
    int pad1[7];      // +0x1c .. +0x37
    unsigned int unk38;  // +0x38
    int pad2[4];      // +0x3c .. +0x4b
    unsigned int unk4C;  // +0x4c
    unsigned int unk50;  // +0x50
    int pad3[3];      // +0x54 .. +0x5f
    unsigned int unk60;  // +0x60
    void WriteChunkHeader();
};

}

__forceinline void WriteDwordField(Gff4::FlatRef* fr, unsigned int id, const unsigned int* v)
{
    int out[4];
    fr->SetDwordField(fr->GetTemplateView(out)->FindFieldById(id), v);
}

// FUNCTION: 0x00581A00
void GraphicsStructures::MeshChunkXMLBuilder::WriteChunkHeader()
{
    Gff4::FlatRef* fr = (Gff4::FlatRef*)((char*)this + 0x78);
    fr->SetStringField(2, (char*)meshChunk + 4);

    unsigned int value;

    WriteDwordField(fr, 0x1f40, (const unsigned int*)((char*)meshChunk + 0x24));
    WriteDwordField(fr, 0x1f41, &unk50);
    WriteDwordField(fr, 0x1f42, &unk4C);

    value = unk60;
    WriteDwordField(fr, 0x1f43, &value);

    value = unk38;
    WriteDwordField(fr, 0x1f44, &value);

    value = 0;
    WriteDwordField(fr, 0x1f45, &value);

    WriteDwordField(fr, 0x1f46, (const unsigned int*)((char*)meshChunk + 0x44));
    WriteDwordField(fr, 0x1f47, (const unsigned int*)((char*)meshChunk + 0x48));
    WriteDwordField(fr, 0x1f48, (const unsigned int*)((char*)meshChunk + 0x4c));
    WriteDwordField(fr, 0x1f49, (const unsigned int*)((char*)meshChunk + 0x50));

    value = *(unsigned int*)((char*)meshChunk + 0x54);
    WriteDwordField(fr, 0x1f62, &value);
}
