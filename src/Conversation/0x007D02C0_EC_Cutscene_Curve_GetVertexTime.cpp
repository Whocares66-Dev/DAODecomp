// Candidate for 0x007D02C0 EC::Cutscene::Curve::GetVertexTime

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
};
class ListReader {
public:
    StructReader* GetStructElement(void* out, unsigned int index);
};
}

namespace EC {
namespace Cutscene {
class Curve {
public:
    float GetVertexTime(unsigned int index);
private:
    int pad0;                 // 0x00
    Gff4::ListReader unk04;   // 0x04
};
}
}

// FUNCTION: 0x007D02C0
float EC::Cutscene::Curve::GetVertexTime(unsigned int index)
{
    float value = 0.0f;
    int buf1[4];
    int buf2[4];
    Gff4::StructReader* reader = unk04.GetStructElement(buf1, index);
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(buf2))->FindFieldById(0x14fa);
    return reader->ReadFloat(field, &value);
}
