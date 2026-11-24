struct Point {
    float x, y;
    Point() {}
    Point(float x, float y) : x(x), y(y) {}
};

struct Edge {
    unsigned start, end;
    float slope;
};

struct Entry {
    Edge* edge;
    char pad4[0x18];
    unsigned unk1C, unk20, unk24, unk28, flags, unk30, index;
};

struct List {
    unsigned count, capacity;
    Entry** entries;
};

struct Item {
    float y;
    unsigned unk4, unk8, index;
};

struct Node {
    char pad0[0x10];
    unsigned char* flags;
    Item* item;
};

struct Record {
    Entry* entry;
    Node* node;
    unsigned vertex;

    Record(Entry* entry) : entry(entry), node(0), vertex(~0u) {}
};

struct RecordArray {
    unsigned count, capacity;
    Record* data;
    void FUN_009E49F0(const RecordArray& source);
};

struct PointArray {
    unsigned size, pageCount, capacity;
    Point** pages;
    unsigned growBy;

    void FUN_009E4BD0(unsigned page);

    __forceinline Point& operator[](unsigned i) const {
        return pages[i >> 10][i & 0x3ff];
    }

    __forceinline void Add(const Point& p) {
        unsigned page = size >> 10;
        if (page >= pageCount) FUN_009E4BD0(page);
        pages[page][size & 0x3ff] = p;
        ++size;
    }
};

struct Result {
    float y;
    unsigned unk4, unk8, unkC, first, count, previous;
};

static struct {
    char pad0[0x2c];
    unsigned index;
    PointArray input;
    char pad44[0x108 - 0x44];
    float tolerance;
    char pad10C[0x11c - 0x10c];
    PointArray output;
    Point last;
    RecordArray previous, current;

    unsigned FUN_009E6AD0(const Point*);
    unsigned FUN_009E6B60(Entry*, float, unsigned);
    void FUN_009E7E90(Record*, Result*);
    void FUN_009E6F30(Record*, Record*, float);
    void FUN_009EA0A0(Record*, unsigned);
    int FUN_009E3F60(unsigned, unsigned, unsigned);
    void FUN_009EA010(Record*, unsigned, unsigned);

    __forceinline unsigned Vertex(Entry* entry, float y) {
        if (entry->unk1C == entry->unk20 && entry->unk24 == entry->unk28) {
            if ((entry->flags & 8) && input[entry->edge->start].y == y)
                return FUN_009E6AD0(&input[entry->edge->start]);
            return ~0u;
        }

        Edge* edge = entry->edge;
        if (input[edge->start].y == y)
            return FUN_009E6AD0(&input[edge->start]);
        if ((entry->flags & 2) && input[edge->end].y == y)
            return FUN_009E6AD0(&input[edge->end]);

        const Point& start = input[entry->edge->start];
        float x = (y - start.y) * edge->slope + start.x;
        if (y > last.y) {
            last = Point(x, y);
            output.Add(last);
        } else if (x - last.x > tolerance) {
            last = Point(x, y);
            output.Add(last);
        }
        return output.size - 1;
    }

    // Merges the previous and current active edge lists at a scanline.
    // FUNCTION: 0x009EA0E0
    void FUN_009EA0E0(List* list, float y) {
        current.count = 0;
        for (unsigned i = 0; i < list->count; ++i) {
            Entry* entry = list->entries[i];
            entry->index = i;
            if (entry->flags & 4) {
                current.data[current.count] = Record(entry);
                ++current.count;
            }
        }

        unsigned oldIndex = 0;
        Result result;
        result.y = y;
        unsigned newIndex = 0;
        unsigned lastNew = ~0u;
        Record* oldRecord = 0;
        Record* newRecord = 0;
        result.count = 0;

        for (;;) {
            if (oldIndex < previous.count && newIndex < current.count) {
                Record& a = previous.data[oldIndex];
                Record& b = current.data[newIndex];
                if (b.entry->index == a.entry->index) {
                    a.vertex = b.vertex = Vertex(b.entry, y);
                    ++oldIndex;
                    ++newIndex;
                } else if (b.entry->index < a.entry->index) {
                    b.vertex = FUN_009E6B60(b.entry, y, 1);
                    ++newIndex;
                } else {
                    a.vertex = FUN_009E6B60(a.entry, y, 1);
                    ++oldIndex;
                }
            } else if (newIndex < current.count) {
                Record& b = current.data[newIndex];
                b.vertex = FUN_009E6B60(b.entry, y, 1);
                ++newIndex;
            } else if (oldIndex < previous.count) {
                Record& a = previous.data[oldIndex];
                a.vertex = FUN_009E6B60(a.entry, y, 1);
                ++oldIndex;
            } else break;
        }

        oldIndex = 0;
        newIndex = 0;
        for (;;) {
            if (oldIndex < previous.count && newIndex < current.count) {
                Record* a = &previous.data[oldIndex];
                Record* b = &current.data[newIndex];
                unsigned va = a->vertex;
                unsigned vb = b->vertex;
                int step = 1;
                if (va != vb)
                    step = b->entry->index < a->entry->index ? 2 : 3;

                switch (step) {
                case 1:
                    if (va != ~0u) {
                        FUN_009EA010(oldRecord, va, 0);
                        FUN_009EA010(newRecord, va, 0);
                        if (result.count) FUN_009E7E90(oldRecord, &result);
                        while ((step = FUN_009E3F60(oldIndex + 1, newIndex + 1, va)) != 0) {
                            if (step == 2) {
                                newRecord = b;
                                b = &current.data[++newIndex];
                                FUN_009EA0A0(newRecord, va | 0x40000000);
                                FUN_009EA010(newRecord, va, 1);
                            } else {
                                oldRecord = a;
                                a = &previous.data[++oldIndex];
                                FUN_009EA010(oldRecord, va | 0x40000000, 1);
                                FUN_009EA010(oldRecord, va, 1);
                            }
                        }
                        FUN_009EA010(a, va | 0x40000000, 0);
                        if (a->entry->unk24 == b->entry->unk28) {
                            FUN_009EA010(newRecord, va, 0);
                            b->node = a->node;
                        } else FUN_009EA0A0(b, va | 0x40000000);
                    } else {
                        if (result.count) FUN_009E7E90(oldRecord, &result);
                        b->node = a->node;
                    }
                    lastNew = newIndex;
                    oldRecord = a;
                    newRecord = b;
                    ++oldIndex;
                    ++newIndex;
                    break;
                case 2:
                    if (oldRecord && oldRecord->node && oldRecord->node->flags[index]) {
                        if (result.count) {
                            ++result.count;
                        } else {
                            result.unk4 = b->entry->unk20;
                            result.first = newIndex;
                            result.count = 1;
                            result.previous = lastNew;
                        }
                        if (newRecord && newRecord->node) {
                            Item* item = newRecord->node->item;
                            if (item && item->y == y)
                                item->index = vb;
                        }
                    } else {
                        FUN_009EA010(newRecord, vb, 1);
                        FUN_009EA0A0(b, b->vertex | 0x40000000);
                    }
                    ++newIndex;
                    newRecord = b;
                    break;
                case 3:
                    FUN_009EA010(oldRecord, va, 1);
                    FUN_009EA010(a, a->vertex | 0x40000000, 1);
                    if (result.count) FUN_009E7E90(oldRecord, &result);
                    FUN_009E6F30(newRecord, a, y);
                    ++oldIndex;
                    lastNew = ~0u;
                    oldRecord = a;
                    break;
                }
            } else if (newIndex < current.count) {
                Record* b = &current.data[newIndex];
                FUN_009EA010(newRecord, b->vertex, 1);
                FUN_009EA0A0(b, b->vertex | 0x40000000);
                newRecord = b;
                ++newIndex;
            } else if (oldIndex < previous.count) {
                Record* a = &previous.data[oldIndex];
                FUN_009EA010(oldRecord, a->vertex, 1);
                FUN_009EA010(a, a->vertex | 0x40000000, 1);
                if (result.count) FUN_009E7E90(oldRecord, &result);
                FUN_009E6F30(newRecord, a, y);
                lastNew = ~0u;
                oldRecord = a;
                ++oldIndex;
            } else break;
        }
        previous.FUN_009E49F0(current);
        for (unsigned i = 0; i < list->count; ++i) {
            Entry* entry = list->entries[i];
            entry->unk1C = entry->unk20;
            entry->unk24 = entry->unk28;
        }
    }
} instance;

void invoke(List* list, float y) {
    instance.FUN_009EA0E0(list, y);
}
