namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
struct ListReader {
    int a, b, c, d;
    ListReader() : a(0), b(0), c(0), d(0) {}
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
    void* ReadList(void* out, void* field);
};
}

namespace EC {
namespace Cutscene {
class Curve {
public:
    Curve(void* gff4Struct);
private:
    float baseValue;              // 0x00
    Gff4::ListReader vertices;    // 0x04
    Gff4::ListReader transitions; // 0x14
    unsigned char unk24;          // 0x24
    float unk28;                  // 0x28
};
}
}

// FUNCTION: 0x007D2350
EC::Cutscene::Curve::Curve(void* gff4Struct)
{
    Gff4::StructReader* reader = (Gff4::StructReader*)gff4Struct;
    float def = 0.0f;
    int a[4];
    int b[4];
    void* f0 = ((Gff4::TemplateView*)reader->GetTemplateView(a))->FindFieldById(0x14e6);
    baseValue = reader->ReadFloat(f0, &def);
    reader->ReadList(a, ((Gff4::TemplateView*)reader->GetTemplateView(b))->FindFieldById(0x14e7));
    vertices = *(Gff4::ListReader*)a;
    reader->ReadList(a, ((Gff4::TemplateView*)reader->GetTemplateView(b))->FindFieldById(0x14e8));
    unk28 = 0.0f;
    unk24 = 0;
    transitions = *(Gff4::ListReader*)a;
}
