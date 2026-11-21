extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct HEntry { int next; unsigned short key; unsigned short value; };
struct HTable { int unk0; unsigned mask; HEntry entries[1]; };
struct HashIndex {
    HTable* table;
    unsigned FUN_00960E10(const unsigned short* value, unsigned mask);
};
struct GFxFontData {
    int pad0[13];
    HashIndex data;
    int FUN_00962840(unsigned short value);
};
// Looks up a 16-bit value in the font data, returning -1 when absent.
// FUNCTION: 0x00962840
int GFxFontData::FUN_00962840(unsigned short value)
{
    HashIndex* data = &this->data;
    HTable* entries = data->table;
    if (entries != 0) {
        int index = data->FUN_00960E10(&value, entries->mask & value);
        if (index >= 0) {
            unsigned short* result = &entries->entries[index].key;
            if (result != 0)
                { unsigned v = result[1]; _ReadWriteBarrier(); return (unsigned short)v; }
        }
    }
    return -1;
}
