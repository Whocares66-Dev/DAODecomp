namespace NXU {
class SchemaXML {
public:
    void FUN_008BA160(unsigned int param1, unsigned int param2, unsigned int param3);
};
unsigned int getElement(unsigned int element);
class SchemaStream {
public:
    void store(unsigned int param1, unsigned int param2, unsigned int param3);
    void write(unsigned int value);
private:
    SchemaXML* schema;
    char pad0[0x98];
    unsigned char flag9c;
    unsigned char pad9d;
    unsigned char flag9e;
    char pad9f[0x215];
};
}

// FUNCTION: 0x008BB4D0
void NXU::SchemaStream::store(unsigned int param1, unsigned int param2, unsigned int param3)
{
    param2 = getElement(param2);
    if (flag9e) {
        if (schema) {
            return schema->FUN_008BA160(param1, param2, param3);
        }
        if (flag9c) {
            write(param1);
        }
    }
}
