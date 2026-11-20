#include <string.h>
struct StrRef { const char* text; };
struct StrHolder { StrRef* ref; bool FUN_0092F920(StrRef* const* other) const; };
// Compares the strings referenced by two objects.
// FUNCTION: 0x0092F920
bool StrHolder::FUN_0092F920(StrRef* const* other) const
{
    return strcmp(ref->text, (*other)->text) < 0;
}
