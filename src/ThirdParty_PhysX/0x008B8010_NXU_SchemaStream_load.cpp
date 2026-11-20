#include <string.h>
namespace NXU {
const char* getElement(const char*);
const char* getGlobalString(const char*);
class SchemaXML { public: void load(const char**, const char*, unsigned int); };
class SchemaStream {
public:
 void load(const char**, const char*, unsigned int);
 void FUN_008B7AB0(unsigned int*);
 void readMem(const void*, unsigned int);
 char pad0[0x9c]; unsigned char flag9c, pad9d, flag9e; char pad9f[0x215]; SchemaXML* schema_2B4;
};
}
// FUNCTION: 0x008B8010
void NXU::SchemaStream::load(const char** value, const char* element, unsigned int attribute)
{
 const char* e = getElement(element);
 if (flag9e) {
  if (flag9c) {
   *value = 0;
   unsigned int size = 0;
   FUN_008B7AB0(&size);
   if (size < 1024 && size) {
    char buffer[1024];
    unsigned int count = size + 1;
    memset(buffer, 0, count);
    readMem(buffer, count);
    *value = getGlobalString(buffer);
   }
  } else if (schema_2B4) schema_2B4->load(value, e, attribute);
 }
}

