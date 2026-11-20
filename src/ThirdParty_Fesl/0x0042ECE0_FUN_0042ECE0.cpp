#include <string.h>
struct Wrapper {
    void FUN_0042E6E0(const char*, const char*);
    void FUN_0042ECE0(const char*);
};
// Scans the string and forwards its bounds.
// FUNCTION: 0x0042ECE0
void Wrapper::FUN_0042ECE0(const char* s) {
    FUN_0042E6E0(s, s + strlen(s));
}
