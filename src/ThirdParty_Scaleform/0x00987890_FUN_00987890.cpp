struct IndexResult;

struct RangeEntry {
    int start;
    int count;
    int unk8;
};

struct IndexRange {
    RangeEntry* data;
    int size;

    IndexResult FUN_00986DF0(int value);
};

struct IndexResult {
    IndexRange* owner;
    int index;

    __forceinline bool Valid() const {
        return index >= 0 && (unsigned)index < (unsigned)owner->size;
    }

    __forceinline const RangeEntry& Entry() const {
        return owner->data[index];
    }

    __forceinline bool Contains(int v) const {
        const RangeEntry& entry = Entry();
        return v >= entry.start && v <= entry.start + entry.count - 1;
    }

    __forceinline void Next() {
        int i = index;
        if (i < owner->size)
            index = i + 1;
    }
};

struct RangeHolder {
    char pad[0x10];
    IndexRange range;
};

struct RangeCursor {
    int unk00;
    int unk04;
    short unk08;
    IndexRange* range;
    IndexResult pos;
    RangeHolder* source;
    int value;
    RangeCursor(RangeHolder* src, int v);
};

// Positions a cursor in the range for a value, stepping past the entry when the value lies beyond it.
// FUNCTION: 0x00987890
RangeCursor::RangeCursor(RangeHolder* src, int v)
    : unk00(0), unk04(0), unk08(0), range(&src->range),
      pos(src->range.FUN_00986DF0(v)), source(src), value(v)
{
    if (pos.Valid()) {
        if (!pos.Contains(v) && v > pos.Entry().start)
            pos.Next();
    }
}
