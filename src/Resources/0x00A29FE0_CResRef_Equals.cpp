#include <string.h>
class CResRef {
public:
 int pad0[8]; char unk20; char unk21[0x20];
 int Equals(void* other);
};
// FUNCTION: 0x00A29FE0
int CResRef::Equals(void* other) {
 return memcmp(((CResRef*)other)->unk21, unk21, 0x20) == 0;
}
