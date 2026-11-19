namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);  // 0x004D5230
};

class StructReader {
public:
    void* GetTemplateView(void* out);  // 0x004D54D0
    bool HasField(unsigned int fieldId);
};

}  // namespace Gff4

// FUNCTION: 0x004D5500
bool Gff4::StructReader::HasField(unsigned int fieldId) {
    int buf[4];
    void* field = ((TemplateView*)GetTemplateView(buf))->FindFieldById(fieldId);
    return field != 0;
}
