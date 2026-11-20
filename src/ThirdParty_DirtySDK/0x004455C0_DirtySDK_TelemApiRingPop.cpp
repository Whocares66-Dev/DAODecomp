namespace DirtySDK {
struct Record { int data[7]; };
struct Ring {
    char pad[0x658];
    void (*callback)(Ring*, void*);
    void* context;
    char pad660[0xc];
    int capacity;
    int head;
    int tail;
    unsigned flags;
    char pad67c[8];
    Record* records;
};
// FUNCTION: 0x004455C0
Record* TelemApiRingPop(Ring* ring, Record* out) {
    if (!ring) return 0;
    if (ring->flags & 1) return 0;
    ring->flags &= ~2;
    Record* entry = &ring->records[ring->head];
    if (out) *out = *entry;
    if (ring->tail == ring->head) {
        *(volatile unsigned*)&ring->flags |= 1;
        if (ring->callback) ring->callback(ring, ring->context);
    } else {
        ++ring->head;
        if (ring->head == ring->capacity) ring->head = 0;
    }
    return out;
}
}



