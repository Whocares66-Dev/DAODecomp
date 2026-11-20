#include <string.h>
namespace NXU {
const char* getElement(unsigned int);
class SchemaBlock { public: void FUN_008BA350(const char*, const char*, bool); };
class SchemaStream {
public:
 SchemaBlock* schema;
 char pad4[0x98];
 unsigned char flag9c, pad9d, flag9e;
 void FUN_008B7790(unsigned int);
 void writeMem(const void*, unsigned int);
 void store(const char*, unsigned int, bool);
};
}
// FUNCTION: 0x008BB5D0
void NXU::SchemaStream::store(const char* value, unsigned int element, bool attribute)
{
 const char* name = getElement(element);
 if (flag9e) {
  if (schema) { schema->FUN_008BA350(value, name, attribute); return; }
  if (flag9c) {
   unsigned int len = 0;
   if (value) { len = strlen(value); if (len >= 1024) len = 0; }
   FUN_008B7790(len);
   if (value && len) writeMem(value, len + 1);
  }
 }
}
