#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct Pair {
    int start, size;
};

struct Range {
    unsigned start, size;
    int style;
    unsigned active, hover;
    bool Check(Pair*) throw();
};

struct GFxTextFormat {
    int data[11];
    GFxTextFormat() throw();
    ~GFxTextFormat() throw();
    GFxTextFormat FUN_009A0EE0(const GFxTextFormat&) const throw();
    GFxTextFormat& FUN_00925AC0(const GFxTextFormat&) throw();
};

struct TextThing {
    void FUN_0098D690(unsigned, unsigned);
    void FUN_0098D040(int, unsigned, int);
};

struct FUN_00990DC0_Object {
    char pad0[16];
    TextThing* text;
    void FUN_00990DC0(GFxTextFormat*, void*, unsigned);
};

struct StyleMap {
    GFxTextFormat* FUN_009ABCF0(int, const char*, unsigned);
};

struct StyleSheet {
    int pad0[12];
    StyleMap map;

    __forceinline GFxTextFormat* Lookup(const char* name) {
        return map.FUN_009ABCF0(0, name, -1);
    }
};

struct Slot {
    unsigned index;  // One-based range index, or zero when no range is selected.
    bool hover, active;
    char pad6[2];
};

__forceinline bool findRange(Range* search, unsigned count, Pair* pair, unsigned& i) {
    do {
        if (search->Check(pair))
            return true;
        ++i;
        ++search;
    } while (i < count);
    return false;
}

struct State {
    StyleSheet* styles;
    Range* ranges;
    unsigned count;
    int unkC;
    Slot slots[1];
};

struct FUN_00925E10_Object {
    char pad0[0x9c];
    FUN_00990DC0_Object* text;
    char padA0[0x2c];
    State* state;
    void FUN_00925E10(unsigned, unsigned, Pair*) throw();
};

// Updates active and hover counts for a link range and reapplies its text style.
// FUNCTION: 0x00925E10
void FUN_00925E10_Object::FUN_00925E10(unsigned action, unsigned index, Pair* pair) throw() {
    State* s = state;
    if (!s || !s->styles)
        return;

    const char* style = 0;
    Range* range;
    switch (action) {
    case 0: {
        unsigned slot = index;
        if (s->slots[slot].index > 0) {
            if (s->slots[slot].active)
                return;
            s->slots[slot].active = true;
            range = &state->ranges[state->slots[slot].index - 1];
            if (range->active > 0) {
                _ReadWriteBarrier();
                ++range->active;
                return;
            }
        } else {
            unsigned count = s->count;
            unsigned i = 0;
            if (i >= count)
                return;
            if (!findRange(s->ranges, count, pair, i))
                return;
            Range* base = state->ranges;
            range = base + i;
            state->slots[slot].index = ++i;
            state->slots[slot].active = true;
        }

        if (!range)
            return;
        if (range->active++)
            return;
        style = "a:active";
        break;
    }
    case 1: {
        if (s->slots[index].index <= 0 || !s->slots[index].active)
            return;
        state->slots[index].active = false;
        {
            unsigned i = state->slots[index].index - 1;
            if (!state->slots[index].hover)
                state->slots[index].index = 0;
            range = &state->ranges[i];
        }

        if (range->active > 0) {
            _ReadWriteBarrier();
            --range->active;
            _ReadWriteBarrier();
            if (range->active != 0)
                return;
            if (range->hover > 0)
                style = "a:hover";
        }
        break;
    }
    case 2: {
        unsigned slot = index;
        if (s->slots[slot].index > 0) {
            if (s->slots[slot].hover)
                return;
            s->slots[slot].hover = true;
            range = &state->ranges[state->slots[slot].index - 1];
            if (range->hover > 0) {
                _ReadWriteBarrier();
                ++range->hover;
                return;
            }
        } else {
            unsigned count = s->count;
            unsigned i = 0;
            if (i >= count)
                return;
            if (!findRange(s->ranges, count, pair, i))
                return;
            Range* base = state->ranges;
            range = base + i;
            state->slots[slot].index = ++i;
            state->slots[slot].hover = true;
        }

        if (!range || range->active)
            return;
        if (range->hover++)
            return;
        style = "a:hover";
        break;
    }
    case 3: {
        if (s->slots[index].index <= 0 || !s->slots[index].hover)
            return;
        state->slots[index].hover = false;
        range = &state->ranges[state->slots[index].index - 1];
        if (!state->slots[index].active)
            state->slots[index].index = 0;

        if (range->hover > 0) {
            _ReadWriteBarrier();
            --range->hover;
            _ReadWriteBarrier();
            if (range->hover != 0)
                return;
            if (range->active > 0)
                style = "a:active";
        }
        break;
    }
    default:
        return;
    }

    if (range->style) {
        unsigned start = range->start, end = start + range->size;
        FUN_00990DC0_Object* document = text;
        document->text->FUN_0098D690(start, end >= start ? end - start : 0);
        int oldStyle = range->style;
        document = text;
        document->text->FUN_0098D040(oldStyle, start, -1);
    }

    if (style) {
        GFxTextFormat* selected = state->styles->Lookup(style);
        if (selected) {
            GFxTextFormat* anchor = state->styles->Lookup("a");
            GFxTextFormat* link = state->styles->Lookup("a:link");
            GFxTextFormat format;
            if (anchor)
                format.FUN_00925AC0(format.FUN_009A0EE0(*anchor));
            if (link)
                format.FUN_00925AC0(format.FUN_009A0EE0(*link));
            format.FUN_00925AC0(format.FUN_009A0EE0(*selected));
            text->FUN_00990DC0(&format, (void*)range->start, range->start + range->size);
        }
    }
}
