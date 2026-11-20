struct FUN_00927540_t { FUN_00927540_t* next; };
struct FUN_00956780_t {
    struct Bucket { FUN_00927540_t* head; FUN_00927540_t* tail; int count; } buckets[7];
    int generation;
    void FUN_00956780(FUN_00927540_t*);
};
struct FUN_00956830_t {
    int generation;
    FUN_00956780_t* owner;
    FUN_00927540_t* previous;
    int index;
    FUN_00927540_t* FUN_00956830();
};
// Removes the next item from the current nonempty bucket.
// FUNCTION: 0x00956830
FUN_00927540_t* FUN_00956830_t::FUN_00956830() {
    FUN_00956780_t* p = owner;
    if (p->generation != generation) { index = 0; generation = p->generation; }
    FUN_00927540_t* item = p->buckets[index].head;
    while (!item) {
        ++index;
        if (index >= 7) break;
        item = p->buckets[index].head;
    }
    if (item) {
        if (item == p->buckets[index].tail) p->buckets[index].tail = item->next;
        owner->buckets[index].head = item->next;
        item->next = 0;
    }
    if (!owner->buckets[index].head) {
        owner->buckets[index].tail = 0;
        owner->buckets[index].count = 0;
    }
    if (previous) owner->FUN_00956780(previous);
    previous = item;
    return item;
}
