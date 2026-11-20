typedef struct { int data[36]; void FUN_004392B0(); } Entry;
extern int (*DAT_00BF1E08)(const void*, const void*);
// Compares two entries and releases their contents.
// FUNCTION: 0x004395E0
bool FUN_004395E0(Entry a, Entry b)
{
    bool result = DAT_00BF1E08(&a, &b) < 0;
    a.FUN_004392B0();
    b.FUN_004392B0();
    return result;
}
