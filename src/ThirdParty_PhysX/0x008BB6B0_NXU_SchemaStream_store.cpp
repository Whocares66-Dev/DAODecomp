namespace NXU {
struct Array { unsigned int* first; unsigned int* last; };
const char* getElement(unsigned int);
class SchemaBlock { public: void FUN_008BA510(Array*, const char*, unsigned int); };
class SchemaStream {
public:
    SchemaBlock* schema;
    char pad4[0x98];
    unsigned char flag9c, pad9d, flag9e;
    void FUN_008B7790(unsigned int);
    void write(const unsigned int*, unsigned int);
    void store(Array*, unsigned int, unsigned int);
};
}
// FUNCTION: 0x008BB6B0
void NXU::SchemaStream::store(Array* values, unsigned int element, unsigned int attribute)
{
    const char* name = getElement(element);
    if (flag9e) {
        if (schema) {
            schema->FUN_008BA510(values, name, attribute);
        } else if (flag9c) {
            unsigned int count = values->last - values->first;
            FUN_008B7790(count);
            if (count) write(values->first, count);
        }
    }
}
