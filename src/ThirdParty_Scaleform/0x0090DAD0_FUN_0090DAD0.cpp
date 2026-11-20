#include <windows.h>
struct Ref { int pad[2]; LONG count; };
struct Item { Ref* ref; float value; int extra; };
struct Input { Ref** first; Item* second; };
typedef struct {
    Ref* first;
    Ref* second;
    float value;
    int extra;
    void* FUN_0090DAD0(Input* input);
} Output;
// Copies two references and the associated values, incrementing both reference counts.
// FUNCTION: 0x0090DAD0
void* Output::FUN_0090DAD0(Input* input) {
    first = *input->first;
    InterlockedExchangeAdd(&first->count, 1);
    Item* item = input->second;
    second = item->ref;
    InterlockedExchangeAdd(&second->count, 1);
    value = item->value;
    extra = item->extra;
    return this;
}
