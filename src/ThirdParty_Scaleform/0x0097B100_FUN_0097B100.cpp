#include <string.h>
struct Unknown {
    char pad0[0x24];
    Unknown* child;
    float matrix[8];
    void FUN_0097B100(Unknown* out);
    void Update(float* p);
};
// FUNCTION: 0x0097B100
void Unknown::FUN_0097B100(Unknown* out)
{
    if (child) {
        child->FUN_0097B100(out);
        out->Update(matrix);
    } else {
        memcpy(out, matrix, 0x20);
    }
}
