namespace OC3Ent { namespace Face {
struct FxNameEntry { int value; };
struct FxName { unsigned entry; static unsigned NullName; };
} }
struct FxItem { OC3Ent::Face::FxName name; };
struct FxTable { FxItem** items; int unk4; unsigned count; };
extern FxTable* DAT_00C4BD60;
__forceinline OC3Ent::Face::FxNameEntry* getName(OC3Ent::Face::FxName* a) {
if (a->entry) return (OC3Ent::Face::FxNameEntry*)a->entry;
a->entry = OC3Ent::Face::FxName::NullName; return (OC3Ent::Face::FxNameEntry*)a->entry;
}
__forceinline bool equalName(OC3Ent::Face::FxName* a, OC3Ent::Face::FxName* b) { if (a->entry) return ((OC3Ent::Face::FxNameEntry*)a->entry)->value == ((OC3Ent::Face::FxNameEntry*)b->entry)->value;
return getName(a)->value == ((OC3Ent::Face::FxNameEntry*)b->entry)->value; }
// Finds an item whose name matches, substituting the null name when unset.
// FUNCTION: 0x00A0DBC0
FxItem* FUN_00A0DBC0(OC3Ent::Face::FxName* name)
{
    if (DAT_00C4BD60) {
        unsigned count = DAT_00C4BD60->count;
        for (unsigned i = 0; i < count; ++i) {
            if (equalName(&DAT_00C4BD60->items[i]->name, name))
                return DAT_00C4BD60->items[i];
        }
    }
    return 0;
}
