#include <GFxStyledText.h>

struct FormatRange
{
    unsigned start;
    unsigned length;
    GFxTextFormat *format;
};

struct FormatRanges
{
    FormatRange *data;
    unsigned size;
};

struct Words
{
    const wchar_t *data;
    unsigned size;
};

struct CurrentCharacter
{
    GFxTextFormat *format;
    volatile unsigned index;
    volatile wchar_t value;

    __forceinline void ClearFormat()
    {
        if (format)
            ((Ref *)format)->unk8->Release(format, 0);
        format = 0;
    }

    __forceinline void SetFormat(const FormatRange &range)
    {
        GFxTextFormat *next = range.format;
        if (next)
            ((Ref *)next)->unk8->AddRef(next);
        if (format)
            ((Ref *)format)->unk8->Release(format, 0);
        format = range.format;
    }
};

struct RangeCursor
{
    const FormatRanges *ranges;
    int index;

    __forceinline bool InBounds() const
    {
        const int i = index;
        return i >= 0 && static_cast<unsigned>(i) < ranges->size;
    }
};

struct State
{
    CurrentCharacter current;
    int unkC;
    RangeCursor formats;
    const Words *words;
    unsigned pos;
};

// Returns the current character and position, retaining the text format of the
// applicable range.
// FUNCTION: 0x00987910
const CurrentCharacter &__fastcall FUN_00987910(State *s)
{
    const Words *words = s->words;
    if (!words || s->pos >= words->size)
    {
        s->current.value = 0;
        s->current.index = s->pos;
        s->current.ClearFormat();
        return s->current;
    }

    unsigned pos = s->pos;
    s->current.value = words->data[pos];
    s->current.index = pos;
    if (s->formats.InBounds())
    {
        const FormatRange &range = s->formats.ranges->data[s->formats.index];
        if (pos < range.start)
        {
            s->current.ClearFormat();
            return s->current;
        }
        s->current.SetFormat(range);
        return s->current;
    }

    s->current.ClearFormat();
    return s->current;
}
