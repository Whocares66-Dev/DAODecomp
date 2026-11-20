struct CompareRecord { int pad[4]; unsigned hash; };
struct CompareData;
bool FUN_0097FEA0(const CompareRecord*, const CompareData*);
// Searches a chained hash bucket for a matching record.
// FUNCTION: 0x0097FED0
unsigned __fastcall FUN_0097FED0(unsigned** self, void*, const CompareData* key, unsigned bucket)
{
    unsigned* table = *self;
    unsigned* entry = table + 2 + bucket * 2;
    unsigned index = bucket;
    if (*entry != (unsigned)-2 && (((CompareRecord*)entry[1])->hash & table[1]) == bucket) {
        for (;;) {
            if ((((CompareRecord*)entry[1])->hash & table[1]) == bucket && FUN_0097FEA0((CompareRecord*)entry[1], key))
                return index;
            index = *entry;
            if (index == (unsigned)-1) break;
            table = *self;
            entry = table + 2 + index * 2;
        }
    }
    return (unsigned)-1;
}
