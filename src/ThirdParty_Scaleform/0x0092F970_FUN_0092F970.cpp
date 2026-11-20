#include <string.h>
struct StringNode { const char* text; };
struct StringRef { StringNode* node; };
struct FUN_0092F970_Type {
    StringNode* ref;
    bool FUN_0092F970(const StringRef* other) const;
};
// Compares the wrapped byte strings lexicographically.
// FUNCTION: 0x0092F970
bool FUN_0092F970_Type::FUN_0092F970(const StringRef* other) const {
    return strcmp(ref->text, other->node->text) > 0;
}

