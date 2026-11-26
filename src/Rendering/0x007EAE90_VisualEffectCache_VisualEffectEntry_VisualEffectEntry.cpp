#include "VisualEffectCache.h"

// FUNCTION: 0x007EAE90 VisualEffectCache::VisualEffectEntry::~VisualEffectEntry
void EmitVisualEffectEntryDtor(VisualEffectCache::VisualEffectEntry* p)
{
    p->VisualEffectEntry::~VisualEffectEntry();
}
