namespace NXU {
class SchemaXML {
public:
    void load(unsigned int a, unsigned int b, unsigned int c);
};
unsigned int getElement(unsigned int element);
class SchemaStream {
public:
    void load(unsigned int param1, unsigned int param2, unsigned int param3);
    void read(unsigned int param);
private:
    char pad0[0x9c];
    unsigned char flag9c;
    unsigned char pad9d;
    unsigned char flag9e;
    char pad9f[0x215];
    SchemaXML* schema;
};
}

// FUNCTION: 0x008B7ED0
void NXU::SchemaStream::load(unsigned int param1, unsigned int param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e) {
        if (flag9c) {
            read(param1);
        } else if (schema) {
            return schema->load(param1, param2, param3);
        }
    }
}
