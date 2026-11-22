struct ScaleformThing;

struct IndexEntry {
    int start;
    int length;
    int unk08[3];

    __forceinline bool Contains(int value) const {
        return value >= start && value <= start + length - 1;
    }

    __forceinline bool AtEnd(int value) const {
        return start + length == value;
    }
};

struct IndexResult {
    ScaleformThing* owner;
    unsigned index;

    __forceinline IndexResult operator++(int);
    __forceinline bool Valid() const;
    __forceinline IndexEntry* operator->() const;
};

struct ScaleformThing {
    IndexEntry* entries;
    unsigned count;

    int FUN_00922E00(int value);
    IndexResult FUN_00924770(int value);
    void FUN_00925440(int value, int amount);
};

__forceinline IndexResult IndexResult::operator++(int) {
    IndexResult next = *this;
    if ((int)index < (int)owner->count)
        ++index;
    return next;
}

__forceinline bool IndexResult::Valid() const {
    return (int)index >= 0 && index < owner->count;
}

__forceinline IndexEntry* IndexResult::operator->() const {
    return &owner->entries[index];
}

IndexResult ScaleformThing::FUN_00924770(int value) {
    int index = FUN_00922E00(value);
    IndexResult result;
    result.owner = this;
    result.index = 0;
    if (index < 0)
        result.index = 0;
    else if ((unsigned)index >= count)
        result.index = count - 1;
    else
        result.index = index;
    return result;
}

// Extends the range containing or ending at value and shifts the following ranges.
// FUNCTION: 0x00925440
void ScaleformThing::FUN_00925440(int value, int amount) {
    if (count > 0) {
        IndexResult it = FUN_00924770(value);
        if ((int)it.index < (int)it.owner->count) {
            IndexEntry* entry = &it.owner->entries[it.index];
            if (entry && (entry->Contains(value) || entry->AtEnd(value)))
                entry->length += amount;
        }

        for (it++; it.Valid(); it++)
            it->start += amount;
    }
}

