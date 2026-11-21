struct GFxHashNode { void FUN_009D83A0(const unsigned short* text); };
struct DAOHashTable { int unk0; unsigned mask; };
class DAOHashOwner { public: DAOHashTable* table; int FUN_009D83D0(const unsigned char* key);
    __forceinline const unsigned short* Find(const unsigned short& key) { int i = FUN_009D83D0((const unsigned char*)&key); if (i < 0) return 0; return (const unsigned short*)((char*)table + 16 + i * 12); } };
struct GFxFontCompactor {
    int pad0[0x17]; DAOHashTable* table; unsigned count; int pad64[2]; int* buckets;
    void FUN_009DA110(unsigned index, unsigned value);
};
// Stores a value in a segmented array and adds it to the lookup if absent.
// FUNCTION: 0x009DA110
void GFxFontCompactor::FUN_009DA110(unsigned index, unsigned value)
{
    if (index < count) {
        *(unsigned short*)((char*)buckets[index >> 6] + (index & 0x3f) * 8) = (unsigned short)value;
        DAOHashOwner* owner = (DAOHashOwner*)&table;
        if (!owner->Find((unsigned short)value)) {
            unsigned short key = (unsigned short)value;
            ((GFxHashNode*)owner)->FUN_009D83A0(&key);
        }
    }
}

