#include <string.h>
#pragma pack(push, 1)
class FeslObject {
public:
    char pad0[0xb9];
    unsigned data[9];
    unsigned char active;
    unsigned char FUN_00420B70(unsigned* out);
};
#pragma pack(pop)

// FUNCTION: 0x00420B70
unsigned char FeslObject::FUN_00420B70(unsigned* out) {
    if (out != 0 && active != 0) memcpy(out, data, 36);
    return active;
}
