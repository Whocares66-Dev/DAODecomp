namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct Entry { void* data; unsigned size; unsigned unk08; unsigned unk0C; };
// FUNCTION: 0x00A1AB10
void FUN_00A1AB10(Entry* first, Entry* end)
{
    for (; first != end; first = (Entry*)((char*)first + 0x10)) {
        if (first != 0) {
            OC3Ent::Face::FxFree(first->data, first->size);
            first->data = 0;
            first->unk08 = 0;
            first->size = 0;
        }
    }
}
