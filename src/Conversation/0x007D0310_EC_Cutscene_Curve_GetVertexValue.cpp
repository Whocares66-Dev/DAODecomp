// Candidate for 0x007D0310 EC::Cutscene::Curve::GetVertexValue.

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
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
    float GetVertexValue(unsigned int index);
private:
    int pad0;        // 0x00
    Gff4::ListReader unk04;      // 0x04
};
}
}

// FUNCTION: 0x007D0310
float EC::Cutscene::Curve::GetVertexValue(unsigned int index)
{
    float value = 0.0f;
    int buf1[4];
    int buf2[4];
    Gff4::StructReader* reader = unk04.GetStructElement(buf1, index);
    void* field = reader->GetTemplateView(buf2)->FindFieldById(0x14fb);
    return reader->ReadFloat(field, &value);
}
