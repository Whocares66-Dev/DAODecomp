#include <string>

struct Elem {
    std::string text;
    int unk1C;
    int unk20;
    int unk24;
    unsigned char unk28;
};

// Copies a string and trailing fields from one record to each destination record.
// FUNCTION: 0x00871EC0
void FUN_00871EC0(Elem* first, Elem* last, const Elem* source) {
    for (; first != last; ++first) {
        first->text.assign(source->text, 0, 0xffffffff);
        first->unk1C = source->unk1C;
        first->unk20 = source->unk20;
        first->unk24 = source->unk24;
        first->unk28 = source->unk28;
    }
}
