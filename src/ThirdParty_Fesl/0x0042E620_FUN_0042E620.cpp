struct Pair12 { unsigned a; int b; Pair12* next; };
struct Result { Pair12* node; Pair12** bucket; bool inserted; Result() {} Result(Pair12* n, Pair12** b, bool i) { node=n; inserted=i; bucket=b; } };
struct Growth { bool changed; unsigned count; };
struct Policy { void FUN_0042E400(Growth*, unsigned, unsigned, unsigned); };
struct Table {
    int unk0; Pair12** buckets; unsigned count; unsigned size; Policy policy;
    Pair12* FUN_00425990(const Pair12*);
    void FUN_004259F0(unsigned);
    Result FUN_0042E620(const Pair12*, int);
};


// Inserts a node if its key is absent and returns the node and bucket.
// FUNCTION: 0x0042E620
Result Table::FUN_0042E620(const Pair12* value, int unused)
{
    unsigned key = value->a;
    unsigned bucket = key % count;
    Pair12** slot = &buckets[bucket];
    Pair12* node = *slot;
    while (node) {
        if (key == node->a) {
            return Result(node, slot, false);
        }
        node = node->next;
    }
    Growth growth;
    policy.FUN_0042E400(&growth, count, size, 1);
    node = FUN_00425990(value);
    if (growth.changed) {
        bucket = key % growth.count;
        FUN_004259F0(growth.count);
    }
    node->next = buckets[bucket];
    buckets[bucket] = node;
    ++size;
    return Result(node, &buckets[bucket], true);
}








