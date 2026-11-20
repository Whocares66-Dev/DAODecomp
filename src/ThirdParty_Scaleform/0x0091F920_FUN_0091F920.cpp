#include <string.h>
struct TextRef {
    const char** value;
    bool FUN_0091F920(const char* other);
};
// Compares the referenced string with another string.
// FUNCTION: 0x0091F920
bool TextRef::FUN_0091F920(const char* other) {
    return strcmp(*value, other) == 0;
}
