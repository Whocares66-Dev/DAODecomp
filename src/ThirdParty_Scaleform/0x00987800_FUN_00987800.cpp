struct FormatRef;

struct RangeEntry {
    int start;
    unsigned length;
    FormatRef* format;
};

struct IndexRange {
    RangeEntry* data;
    unsigned count;
};

struct IndexResult {
    IndexRange* owner;
    int index;

    __forceinline bool Valid() const {
        return index >= 0 && (unsigned)index < owner->count;
    }

    __forceinline const RangeEntry& Entry() const {
        return owner->data[index];
    }

    __forceinline void Next() {
        if (index < (int)owner->count)
            ++index;
    }
};

struct TextBuffer {
    const wchar_t* text;
    unsigned length;
};

struct CursorState {
    unsigned pad[5];
    IndexResult pos;
    TextBuffer* buffer;
    unsigned cursor;

    void FUN_00987800();
};

// Advances the text cursor to the next range boundary or to the end of the buffer.
// FUNCTION: 0x00987800
void CursorState::FUN_00987800() {
    if (pos.Valid()) {
        const RangeEntry& entry = pos.Entry();
        if (cursor < (unsigned)entry.start) {
            cursor = entry.start;
        } else {
            cursor += entry.length;
            pos.Next();
        }
    } else {
        cursor = buffer->length;
    }
}
