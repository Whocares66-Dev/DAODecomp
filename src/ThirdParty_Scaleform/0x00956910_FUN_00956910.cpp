struct FUN_00927540_t { FUN_00927540_t* next; char pad[0x38]; int unk3C; };
struct FUN_00956780_t {
    struct Bucket { FUN_00927540_t* head; FUN_00927540_t* current; FUN_00927540_t* tail; } buckets[7];
    int unk54;
    void FUN_00956780(FUN_00927540_t*);
};
struct FUN_00956910_t {
    int unk0; FUN_00956780_t* unk4; FUN_00927540_t* unk8; int unkC; int unk10;
    FUN_00927540_t* FUN_00956910();
};
// Removes the next matching entry from the buckets and releases the previous entry.
// FUNCTION: 0x00956910
FUN_00927540_t* FUN_00956910_t::FUN_00956910() {
    FUN_00956780_t* list = unk4;
    if (list->unk54 != unk0) { unkC = 0; unk0 = list->unk54; }
    FUN_00927540_t* node = 0;
    while (unkC < 7) {
        int& index = unkC;
        node = list->buckets[index].head;
        FUN_00927540_t* prev = 0;
        while (node) {
            if (node->unk3C == unk10) {
                if (!prev) list->buckets[index].head = node->next;
                else prev->next = node->next;
                if (!node->next) unk4->buckets[unkC].tail = prev;
                FUN_00927540_t** current = &unk4->buckets[unkC].current;
                if (node == *current) {
                    if (!node->next) *current = prev;
                    else *current = node->next;
                }
                node->next = 0;
                goto done;
            }
            prev = node; node = node->next;
        }
        unkC = index + 1;
    }
done:
    if (unk8) unk4->FUN_00956780(unk8);
    unk8 = node;
    return node;
}
