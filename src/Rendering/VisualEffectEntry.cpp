#include "ECBase/ECDynArray.h"
#include "VisualEffectCache.h"
#include "CRules.h"
#include "ECBase/ECStaticArray.h"

extern CRules *g_rules;

ECBase::ECString g_emptyWString;

// FUNCTION: 0x007EAE90 VisualEffectCache::VisualEffectEntry::~VisualEffectEntry
void EmitVisualEffectEntryDtor(VisualEffectCache::VisualEffectEntry *p)
{
    p->VisualEffectEntry::~VisualEffectEntry();
}
