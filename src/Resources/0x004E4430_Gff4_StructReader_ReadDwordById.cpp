// Candidate for 0x004E4430 Gff4::StructReader::ReadDwordById.

namespace Gff4 {

class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);  // 0x004D5230
};

class StructReader {
public:
    void* GetTemplateView(void* out);  // 0x004D54D0
    void ReadDword(void* field, unsigned int value);  // 0x004E4300
    void ReadDwordById(unsigned int fieldId, unsigned int value);
};

}  // namespace Gff4

// FUNCTION: 0x004E4430
void Gff4::StructReader::ReadDwordById(unsigned int fieldId, unsigned int value) {
    int buf[4];
    void* field = ((TemplateView*)GetTemplateView(buf))->FindFieldById(fieldId);
    ReadDword(field, value);
}
