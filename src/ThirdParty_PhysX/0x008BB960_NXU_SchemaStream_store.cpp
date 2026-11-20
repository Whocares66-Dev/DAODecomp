#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace NXU {
struct Array { NxVec3* first; NxVec3* last; };
unsigned int getElement(unsigned int);
class SchemaBlock { public: void FUN_008BAF70(Array*, unsigned int, unsigned int); };
class SchemaStream {
public:
    SchemaBlock* schema;
    char pad4[0x98];
    unsigned char flag9c, pad9d, flag9e;
    void FUN_008B7790(unsigned int);
    void write(const NxVec3*, unsigned int);
    void store(Array*, unsigned int, unsigned int);
};
}
// FUNCTION: 0x008BB960
void NXU::SchemaStream::store(Array* values, unsigned int element, unsigned int attribute)
{
    element = getElement(element);
    if (flag9e) {
        if (schema) {
            schema->FUN_008BAF70(values, element, attribute);
        } else if (flag9c) {
            unsigned int count = values->last - values->first;
            FUN_008B7790(count);
            if (count) write(values->first, count);
        }
    }
}
