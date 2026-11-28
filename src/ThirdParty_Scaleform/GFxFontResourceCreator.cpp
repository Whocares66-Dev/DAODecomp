#include "GFxFontResourceCreator.h"

extern "C" void _ReadWriteBarrier();

int __stdcall FUN_0090F000(char *, char *);

struct Iterator
{
    Node **list;
    Node *node;
    __forceinline Iterator(Node **p) : list(p), node(*p)
    {
    }
    __forceinline void Next()
    {
        if (node)
            node = node->next;
        else
            node = *list;
    }
    __forceinline ~Iterator()
    {
    }
};

// From src/ThirdParty_Scaleform/0x0091E620_FUN_0091E620.cpp
// FUNCTION: 0x0091E620
bool GFxFontResourceCreator::CreateResource(DataHandle fontData, GFxResourceBindData *resourceData,
                                            GFxLoadStates *loadContext) const
{
    Font *font = static_cast<Font *>(fontData);
    ResEntry *out = reinterpret_cast<ResEntry *>(resourceData);
    Context *context = reinterpret_cast<Context *>(loadContext);
    for (unsigned i = 0; i < context->count; ++i)
    {
        Item *item = context->items[i];
        for (Iterator it(&item->container->link->data->head); it.node; it.Next())
        {
            Node *node = it.node;
            Font *other = node->font;
            if (other->f34() > 0)
            {
                unsigned flags = other->flags & 0x303;
                char *name = other->f38();
                if (((((flags & 0x300) ? 0x300 : 0) | (flags & 0x10) | 3) & font->flags) == (flags & 0x313))
                {
                    if (!FUN_0090F000(font->f38(), name))
                    {
                        FUN_0091D7F0_Object *table = &item->container->table;
                        unsigned index = node->index;
                        if (table->active && index < table->count)
                        {
                            ResEntry *entry = &table->entries[index];
                            if (entry->resource)
                                ((GFxResource *)entry->resource)->AddRef();
                            if (out->resource)
                                out->resource->Release();
                            out->resource = entry->resource;
                            out->value = entry->value;
                        }
                        else
                            table->FUN_0091D7F0(out, index);
                        return true;
                    }
                }
            }
        }
    }
    if (!font->f3c() && font->f38())
        font->flags |= 0x40;
    if (!out->resource)
    {
        GFxFontResource *resource = new GFxFontResource(font, out->value);
        if (out->resource)
            out->resource->Release();
        out->resource = resource;
    }
    _ReadWriteBarrier();
    return out->resource != 0;
}

GFxFontResourceCreator g_fontResourceCreator;
