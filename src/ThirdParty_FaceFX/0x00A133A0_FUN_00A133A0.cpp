namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
struct Entry { void* data; int size; int capacity; };
// FUNCTION: 0x00A133A0
void FUN_00A133A0(Entry* first, Entry* last) {
    for (; first != last; first++) {
        if (first != 0) {
            OC3Ent::Face::FxFree(first->data, first->size);
            first->data = 0;
            first->capacity = 0;
            first->size = 0;
        }
    }
}
