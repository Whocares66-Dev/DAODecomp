#include <string.h>
struct Owner {
    void FUN_009A0C20(const char* text, unsigned length);
    void FUN_009A0DC0(const char* text, unsigned length);
};
// Computes an omitted length and forwards the text and length.
// FUNCTION: 0x009A0DC0
void Owner::FUN_009A0DC0(const char* text, unsigned length) {
    if (length == 0xffffffffu) length = strlen(text);
    FUN_009A0C20(text, length);
}
