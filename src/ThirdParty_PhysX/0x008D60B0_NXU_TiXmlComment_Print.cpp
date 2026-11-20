namespace NXU {
class TiXmlBase {
public:
    virtual ~TiXmlBase();
    virtual void Print() = 0;
    virtual void Parse() = 0;
    virtual void StreamOut() = 0;
};
class TiXmlNode : public TiXmlBase {
public:
    char pad0[0x20 - 4];
    char* value;
};
class TiXmlComment : public TiXmlNode {
public:
    virtual ~TiXmlComment();
    virtual void Print(void* file, int indent);
    virtual void Parse();
    virtual void StreamOut();
};
void nxu_fputs(const char* str, void* file);
void nxu_fprintf(void* file, const char* format, const char* text);
}
extern const char DAT_00B396D4[];
extern const char DAT_00AEEAA4[];
// FUNCTION: 0x008D60B0
void NXU::TiXmlComment::Print(void* file, int indent)
{
    if (indent > 0) {
        do {
            NXU::nxu_fputs(DAT_00B396D4, file);
            --indent;
        } while (indent != 0);
    }
    NXU::nxu_fprintf(file, DAT_00AEEAA4, this->value + 8);
}
