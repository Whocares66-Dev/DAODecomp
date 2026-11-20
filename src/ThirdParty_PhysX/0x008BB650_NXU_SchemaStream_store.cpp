namespace NXU {
struct Array { unsigned int* first; unsigned int* last; };
class SchemaBlock { public: void FUN_008BA3D0(Array*, unsigned int, unsigned int); };
unsigned int getElement(unsigned int);
class SchemaStream {
public:
    SchemaBlock* schema;
    char pad4[0x98];
    unsigned char flag9c, pad9d, flag9e;
    void FUN_008B7790(unsigned int);
    void write(unsigned int*, unsigned int);
    void store(Array*, unsigned int, unsigned int);
};
}
// FUNCTION: 0x008BB650
void NXU::SchemaStream::store(Array* values, unsigned int type, unsigned int attribute)
{
    unsigned int element = getElement(type);
    if (flag9e) {
        if (schema) {
            schema->FUN_008BA3D0(values, element, attribute);
        } else if (flag9c) {
            unsigned int count = values->last - values->first;
            FUN_008B7790(count);
            if (count) write(values->first, count);
        }
    }
}
