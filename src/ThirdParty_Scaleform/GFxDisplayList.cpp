// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxDlist.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxPlayer.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxFilterDesc.h"
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMemory.h"
#include <math.h>
#include "GFxFontCompactor.h" // verified class header (tools/adopt.py)
#include "GRenderer.h"        // verified class header (tools/adopt.py)
#include "GFxLineStyle.h"     // verified class header (tools/adopt.py)

struct Value
{
    int unk0;
    unsigned unk4;
    int unk8;
};

struct Entry
{
    int next;
    unsigned hash;
    Value value;
};

struct TableData
{
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct Table
{
    TableData *data;
    void FUN_009D7F40(const Value *value, unsigned hash);
    void FUN_009D8420(unsigned requested);
};

void __fastcall FUN_009D78F0(Table *table);

__forceinline void Initialize(Table &table, unsigned capacity)
{
    table.data = static_cast<TableData *>(GMemory::Alloc(8 + capacity * sizeof(Entry)));
    table.data->count = 0;
    table.data->mask = capacity - 1;
    if (capacity > 0U)
    {
        unsigned i = 0;
        do
        {
            table.data->entries[i++].next = -2;
        } while (--capacity);
    }
}

__forceinline void Transfer(Table &table, const Value &value)
{
    table.FUN_009D7F40(&value, value.unk4);
}

// Reallocates the hash table and reinserts each occupied entry.

struct ChunkedByteBuffer
{
    unsigned int unk0;
    unsigned int unk4;
    unsigned int unk8;
    void **unkC;
    unsigned int unk10;
    void FUN_009D79A0(unsigned int index);
};

struct ByteWriter
{
    ChunkedByteBuffer *unk0;
    void Write16(unsigned int value);
};

// Writes a 16-bit value as two low-to-high bytes.

struct GFxHashNode
{
    void FUN_009D83A0(const unsigned short *text);
};

struct DAOHashTable
{
    int unk0;
    unsigned mask;
};

class DAOHashOwner
{
  public:
    DAOHashTable *table;
    int FUN_009D83D0(const unsigned char *key);
    __forceinline const unsigned short *Find(const unsigned short &key)
    {
        int i = FUN_009D83D0((const unsigned char *)&key);
        if (i < 0)
            return 0;
        return (const unsigned short *)((char *)table + 16 + i * 12);
    }
};

// Stores a value in a segmented array and adds it to the lookup if absent.

struct Ref;

struct Ops
{
    void(__fastcall *addRef)(Ref *);
    void(__fastcall *release)(Ref *, int);
};

struct Ref
{
    int unk0, unk4;
    Ops *unk8;
    int pad[3];
    int key;
};

struct Pair
{
    int unk0;
    Ref *unk4;
    Pair()
    {
    }
    Pair(const Pair &);
};

Pair *__fastcall FUN_009DB160(Pair *, void *, const Pair *);

__forceinline void swapPairs(Pair &a, Pair &b)
{
    Pair temp;
    temp.unk0 = a.unk0;
    if (a.unk4)
        a.unk4->unk8->addRef(a.unk4);
    temp.unk4 = a.unk4;
    a.unk0 = b.unk0;
    if (b.unk4)
        b.unk4->unk8->addRef(b.unk4);
    if (a.unk4)
        a.unk4->unk8->release(a.unk4, 0);
    a.unk4 = b.unk4;
    b.unk0 = temp.unk0;
    if (temp.unk4)
        temp.unk4->unk8->addRef(temp.unk4);
    if (b.unk4)
        b.unk4->unk8->release(b.unk4, 0);
    b.unk4 = temp.unk4;
    if (temp.unk4)
        temp.unk4->unk8->release(temp.unk4, 0);
}

struct Container
{
    Pair *entries;
    int count;
    int FUN_009DAC30(int);
    int FUN_009DABB0(int);
    void FUN_009DB1A0(int);
    void FUN_009DB200(unsigned, const Pair *);
    bool FUN_009DB280(int, int);
};

// Moves or swaps an entry to a new key.

struct GFxFile
{
    void FUN_0094C2B0(int a, int b, int c, int d);
};

struct FUN_009DB7E0_this
{
    int pad[5];
    GFxFile file;
    unsigned char pad2[0x79];
    void FUN_009DB7E0(float a, float b, float c, float d);
};

struct Inner
{
    int pad[27];
    int unk6C;
};

struct State
{
    int pad0[4];
    Inner *unk10;
    int pad14[2];
    int unk1C;
};

// Checks whether the pointed-to object is inactive or missing.

struct InnerState
{
    int pad[11];
    unsigned char flags;
};

struct OuterState
{
    int pad[4];
    InnerState *state;
    void SetEnabled(bool enabled);
};

struct Array
{
    GFxLineStyle *data;
    unsigned size;

    void FUN_00947970(unsigned newSize);

    __forceinline void Append(GFxLineStyle *style)
    {
        unsigned newSize = size + 1;
        FUN_00947970(newSize);
        data[newSize - 1] = *style;
    }
};

struct GFxShapeWithStyles
{
    char pad0[0x68];
    Array lineStyles;
};

struct GFxDrawingContext
{
    char pad0[0x10];
    GFxShapeWithStyles *shape;
    char pad14[8];
    unsigned lineStyleIndex;
    char pad20[0x54];
    GFxLineStyle lineStyle;
    char pad8c;
    char dirty;

    void FUN_009DB990(float width, int color, bool hinting, unsigned scaleFlags, unsigned capFlags, unsigned joinFlags,
                      float miterLimit);
};

// Sets the current line style, appends it to the shape, and records its
// one-based index.

template <class T> struct GRect;

struct Interface
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(GRect<float> *out);
};

struct Object
{
    char pad[0x10];
    Interface *unk10;
    bool FUN_009DBC80(bool);
    void FUN_009DBD10(GRect<float> *out);
};

// Flushes pending state, then forwards the bounds output to virtual slot 0x14
// on the object at +0x10.

// FUNCTION: 0x0096A4B0 std::garray<GFxDisplayList::DisplayEntry>::resize_impl
template void GTL::garray<GFxDisplayList::DisplayEntry>::resize_impl(size_t);

// FUNCTION: 0x009DABB0
int GFxDisplayList::FindDisplayIndex(int depthArg)
{
    int total = (int)DisplayObjectArray.size();
    if (total == 0)
        return 0;

    int step = total >> 1;
    int pos = step;
    for (;;)
    {
        step >>= 1;
        if (step < 1)
            step = 1;
        int found = DisplayObjectArray[pos].GetDepth();
        if (depthArg > found)
        {
            if (pos == total - 1)
                return total;
            pos += step;
        }
        else if (depthArg < found)
        {
            if (pos == 0 || depthArg > DisplayObjectArray[pos - 1].GetDepth())
                return pos;
            pos -= step;
        }
        else
        {
            while (pos != 0 && DisplayObjectArray[pos - 1].GetDepth() >= depthArg)
                pos--;
            return pos;
        }
    }
}

// FUNCTION: 0x009DAC30
int GFxDisplayList::GetDisplayIndex(int depthArg)
{
    int pos = FindDisplayIndex(depthArg);
    if (pos < (SInt)DisplayObjectArray.size() && GetDisplayObject(pos).GetDepth() == depthArg)
        return pos;
    return -1;
}

// FUNCTION: 0x009DAC60
GFxCharacter *GFxDisplayList::GetCharacterAtDepth(int depthArg)
{
    GFxCharacter *found;
    int pos = GetDisplayIndex(depthArg);
    if (pos == -1 || (found = DisplayObjectArray[pos].pCharacter.GetPtr())->GetDepth() != depthArg)
        return NULL;
    return found;
}

// FUNCTION: 0x009DAC90
int GFxDisplayList::GetLargestDepthInUse() const
{
    UPInt total = DisplayObjectArray.size();
    if (total != 0)
        return DisplayObjectArray[total - 1].GetDepth();
    return -1;
}

// FUNCTION: 0x009DACB0
GFxASCharacter *GFxDisplayList::GetCharacterByName(GASStringContext *psc, const GASString &name)
{
    if (name.IsEmpty())
        return NULL;

    GFxCharacter *match = NULL;
    int total = (int)DisplayObjectArray.size();
    if (psc->IsCaseSensitive())
    {
        for (int pos = 0; pos < total; pos++)
        {
            GFxCharacter *candidate = DisplayObjectArray[pos].pCharacter.GetPtr();
            if (candidate && candidate->GetName() == name)
            {
                match = candidate;
                break;
            }
        }
    }
    else
    {
        // SWF 6 and older compare names without case.
        name.ResolveLowercase();
        for (int pos = 0; pos < total; pos++)
        {
            GFxCharacter *candidate = DisplayObjectArray[pos].pCharacter.GetPtr();
            if (candidate)
            {
                const GASString &other = candidate->GetName();
                if (name.Compare_CaseInsensitive_Resolved(other))
                {
                    match = candidate;
                    break;
                }
            }
        }
    }
    return static_cast<GFxASCharacter *>(match);
}

// FUNCTION: 0x009DAD90
void GFxDisplayList::MoveDisplayObject(const GFxCharPosInfo &osArg)
{
    int wanted = osArg.Depth;
    UInt pos = FindDisplayIndex(wanted);
    if (pos >= (UInt)DisplayObjectArray.size())
        return;

    DisplayEntry &slot = DisplayObjectArray[pos];
    GFxCharacter *target = slot.pCharacter.GetPtr();
    if (target->GetDepth() != wanted)
        return;

    slot.MarkForRemove(0);
    if (target->GetAcceptAnimMoves())
    {
        if (osArg.HasCxform)
            target->SetCxform(osArg.ColorTransform);
        if (osArg.HasMatrix)
            target->SetMatrix(osArg.Matrix_1);
        if (osArg.BlendMode != GRenderer::Blend_None)
            target->SetBlendMode(osArg.BlendMode);
        if (osArg.TextFilter)
            target->SetFilters(*osArg.TextFilter);
        target->SetRatio(osArg.Ratio);
    }
}

// FUNCTION: 0x009DAE20
void GFxDisplayList::MarkAllEntriesForRemoval()
{
    UPInt total = DisplayObjectArray.size();
    for (UPInt idx = 0; idx < total; idx++)
    {
        if (!DisplayObjectArray[idx].pCharacter || DisplayObjectArray[idx].pCharacter->GetAcceptAnimMoves())
            DisplayObjectArray[idx].MarkForRemove(1);
    }
}

// FUNCTION: 0x009DAE60
void GFxDisplayList::AdvanceFrame(bool nextFrameArg, Float framePosArg)
{
    UPInt total = DisplayObjectArray.size();
    for (SInt pos = (SInt)total - 1; pos >= 0; pos--)
    {
        if (total != DisplayObjectArray.size())
            break;
        DisplayEntry &cur = DisplayObjectArray[pos];
        if (cur.CanAdvanceChar())
            cur.pCharacter.GetPtr()->AdvanceFrame(nextFrameArg, framePosArg);
        else
            cur.ClearJustLoaded();
    }
}

// FUNCTION: 0x009DAEB0
void GFxDisplayList::Display(GFxDisplayContext &context)
{
    UInt maskCount = 0;
    int maskTopDepth = 0;
    GRenderer *renderer = context.GetRenderer();
    for (UInt i = 0, count = (UInt)DisplayObjectArray.size(); i < count; i++)
    {
        GFxCharacter *ch = DisplayObjectArray[i].pCharacter;
        if (!ch->GetVisible() || ch->IsUsedAsMask() || ch->IsTopmostLevelFlagSet())
            continue;

        if (maskCount && ch->GetDepth() > maskTopDepth)
        {
            maskCount--;
            context.PopMask();
        }

        // Masks left over from a deeper nesting are erased first.
        if (context.MaskStackIndexMax > context.MaskStackIndex && context.MaskRenderCount == 0)
        {
            context.MaskRenderCount = 1;
            while (context.MaskStackIndexMax > context.MaskStackIndex)
            {
                if (context.MaskStackIndexMax <= GFxDisplayContext::Mask_MaxStackSize)
                {
                    renderer->BeginSubmitMask(GRenderer::Mask_Decrement);
                    context.MaskStack[context.MaskStackIndexMax - 1]->Display(context);
                    renderer->EndSubmitMask();
                    context.MaskStack[context.MaskStackIndexMax - 1] = 0;
                }
                context.MaskStackIndexMax--;
            }
            context.MaskRenderCount--;
        }

        if (ch->GetClipDepth() > 0 && context.MaskRenderCount == 0)
        {
            context.PushAndDrawMask(ch);
            maskTopDepth = ch->GetClipDepth();
            maskCount++;
        }
        else
        {
            renderer->PushBlendMode(ch->GetBlendMode());
            ch->Display(context);
            renderer->PopBlendMode();
        }
    }
    for (; maskCount > 0; maskCount--)
        context.PopMask();
}

// FUNCTION: 0x009DB020
void GFxDisplayList::PropagateMouseEvent(const GFxEventId &idArg)
{
    SInt pos = (SInt)DisplayObjectArray.size() - 1;
    while (pos >= 0)
    {
        GFxCharacter *cur = DisplayObjectArray[pos].pCharacter.GetPtr();
        if (cur->GetVisible())
        {
            cur->PropagateMouseEvent(idArg);
            if (pos >= (SInt)DisplayObjectArray.size())
                pos = (SInt)DisplayObjectArray.size();
        }
        pos--;
    }
}

// FUNCTION: 0x009DB070
void GFxDisplayList::PropagateKeyEvent(const GFxEventId &idArg, int *keyMaskArg)
{
    UPInt total = DisplayObjectArray.size();
    for (UPInt pos = 0; pos < total; ++pos)
    {
        GFxCharacter *cur = DisplayObjectArray[pos].pCharacter.GetPtr();
        if (!cur->GetVisible())
            continue;
        cur->PropagateKeyEvent(idArg, keyMaskArg);
        if (pos + 1 >= DisplayObjectArray.size())
            break;
    }
}

// FUNCTION: 0x009DB160 GFxDisplayList::DisplayEntry::DisplayEntry

// FUNCTION: 0x009DB1A0 std::garray_base<GFxDisplayList::DisplayEntry>::remove
template void GTL::garray_base<GFxDisplayList::DisplayEntry, GTL::garray<GFxDisplayList::DisplayEntry> >::remove(UPInt);

// FUNCTION: 0x009DB200 std::garray_base<GFxDisplayList::DisplayEntry>::insert
template __declspec(noinline) void GTL::garray_base<
    GFxDisplayList::DisplayEntry,
    GTL::garray<GFxDisplayList::DisplayEntry> >::insert(UPInt, const GFxDisplayList::DisplayEntry &);

// From src/ThirdParty_Scaleform/0x009DB280_FUN_009DB280.cpp
// FUNCTION: 0x009DB280
bool Container::FUN_009DB280(int oldKey, int newKey)
{
    if (oldKey == newKey)
        return true;
    int oldIndex = FUN_009DAC30(oldKey);
    if (oldIndex == -1)
        return false;
    int newIndex = FUN_009DABB0(newKey);
    if (newIndex < count && entries[newIndex].unk4->key == newKey)
    {
        swapPairs(entries[oldIndex], entries[newIndex]);
        if (entries[oldIndex].unk4)
            entries[oldIndex].unk4->key = oldKey;
    }
    else
    {
        Pair temp(entries[oldIndex]);
        FUN_009DB1A0(oldIndex);
        if (oldIndex < newIndex)
            --newIndex;
        FUN_009DB200(newIndex, &temp);
        if (temp.unk4)
            temp.unk4->unk8->release(temp.unk4, 0);
    }
    if (entries[newIndex].unk4)
        entries[newIndex].unk4->key = newKey;
    return true;
}

// From src/ThirdParty_Scaleform/0x009DB970_FUN_009DB970.cpp

class Mid
{
  public:
    char pad[0x28];
    int flag;
    void FUN_00946330(void *a, void *b);
};

class Outer
{
  public:
    char pad[0x10];
    char *p;
    Mid m;
    void FUN_009DB970();
};

// FUNCTION: 0x009DB3F0
void GFxDisplayList::Clear()
{
    UPInt count = DisplayObjectArray.size();
    for (UPInt idx = 0; idx < count; idx++)
    {
        DisplayEntry &entry = DisplayObjectArray[idx];
        if (entry.pCharacter)
            entry.pCharacter->OnEventUnload();
        // Children can outlive the list; drop their parent link now.
        entry.pCharacter->SetParent(NULL);
    }
    DisplayObjectArray.clear();
}

// FUNCTION: 0x009DB440
void GFxDisplayList::RemoveEntryAtIndex(UInt indexArg)
{
    DisplayEntry &victim = DisplayObjectArray[indexArg];
    if (victim.pCharacter)
        victim.pCharacter->OnEventUnload();
    DisplayObjectArray.remove(indexArg);
}

// FUNCTION: 0x009DB470
void GFxDisplayList::AddDisplayObject(const GFxCharPosInfo &pos, GFxCharacter *ch, bool replaceIfDepthIsOccupied)
{
    int depth = pos.Depth;
    int index = FindDisplayIndex(depth);

    if (replaceIfDepthIsOccupied)
    {
        if (index >= 0 && index < (int)DisplayObjectArray.size())
        {
            if (DisplayObjectArray[index].GetDepth() == depth)
            {
                RemoveEntryAtIndex(index);
            }
        }
    }

    ch->SetDepth(depth);

    DisplayEntry di;
    di.SetCharacter(ch);

    di.pCharacter->SetDepth(depth);
    di.pCharacter->SetCxform(pos.ColorTransform);
    di.pCharacter->SetMatrix(pos.Matrix_1);
    di.pCharacter->SetRatio(pos.Ratio);
    di.pCharacter->SetClipDepth(pos.ClipDepth);
    di.pCharacter->SetBlendMode(pos.BlendMode);
    if (pos.TextFilter)
        di.pCharacter->SetFilters(*pos.TextFilter);

    DisplayObjectArray.insert(index, di);
    ch->OnEventLoad();
}

// FUNCTION: 0x009DB570
void GFxDisplayList::ReplaceDisplayObject(const GFxCharPosInfo &pos, GFxCharacter *ch)
{
    int depth = pos.Depth;
    unsigned index = FindDisplayIndex(depth);
    if (index >= DisplayObjectArray.size())
    {
        AddDisplayObject(pos, ch, true);
        return;
    }
    DisplayEntry &entry = DisplayObjectArray[index];
    if (entry.GetDepth() != depth)
    {
        AddDisplayObject(pos, ch, true);
        return;
    }

    GPtr<GFxCharacter> previous = entry.pCharacter;
    ch->SetDepth(depth);
    ch->Restart();
    entry.MarkForRemove(false);
    entry.SetCharacter(ch);

    ch->SetCxform(pos.HasCxform ? pos.ColorTransform : previous->GetCxform());
    ch->SetMatrix(pos.HasMatrix ? pos.Matrix_1 : previous->GetMatrix());
    ch->SetBlendMode(pos.BlendMode ? pos.BlendMode : previous->GetBlendMode());
    ch->SetRatio(pos.Ratio);
    ch->SetClipDepth(pos.ClipDepth);
    if (pos.TextFilter)
        ch->SetFilters(*pos.TextFilter);
}

// FUNCTION: 0x009DB6B0
void GFxDisplayList::RemoveDisplayObject(SInt depthArg, GFxResourceId idArg)
{
    UInt total = (UInt)DisplayObjectArray.size();
    int pos = FindDisplayIndex(depthArg);
    if ((UInt)pos >= total || GetCharacter(pos)->GetDepth() != depthArg)
        return;

    if (idArg != GFxResourceId::InvalidId)
    {
        while (GetCharacter(pos)->GetId() != idArg)
        {
            if (pos + 1 >= (int)total || GetCharacter(pos + 1)->GetDepth() != depthArg)
                return;
            pos++;
        }
    }
    RemoveEntryAtIndex(pos);
}

// FUNCTION: 0x009DB720
void GFxDisplayList::RemoveMarkedObjects()
{
    for (UInt idx = 0; idx < DisplayObjectArray.size(); idx++)
    {
        if (DisplayObjectArray[idx].IsMarkedForRemove())
        {
            RemoveEntryAtIndex(idx);
            idx--;
        }
    }
}
