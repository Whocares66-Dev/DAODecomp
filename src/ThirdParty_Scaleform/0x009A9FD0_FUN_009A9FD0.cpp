class FUN_009A02A0_Class { public: void FUN_009A02A0(unsigned char); };
struct Item { int type; const char* text; unsigned length; };
struct Items { Item* data; unsigned count; };
struct Targets { FUN_009A02A0_Class** data; unsigned count; };
int FUN_00985740(const char*, const char*, int);
// Applies a parsed boolean value to each target.
// FUNCTION: 0x009A9FD0
void __stdcall FUN_009A9FD0(Targets* targets, Items* items) {
    unsigned index = 0;
    if (items->data[0].type == 2) {
        index = 1;
        if (items->count < 2) return;
    }
    Item* item = &items->data[index];
    int type = item->type;
    if (type == 0 || (type == 1 && item->length > 2)) {
        unsigned length = item->length;
        const char* text = item->text;
        if (type == 1) { text++; length -= 2; }
        unsigned n = length < 4 ? length : 4;
        if (!FUN_00985740(text, "true", n)) {
            for (unsigned i = 0; i < targets->count; ++i) targets->data[i]->FUN_009A02A0(1);
        } else {
            n = length < 5 ? length : 5;
            if (!FUN_00985740(text, "false", n))
                for (unsigned i = 0; i < targets->count; ++i) targets->data[i]->FUN_009A02A0(0);
        }
    }
}
