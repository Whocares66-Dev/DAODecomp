struct Entry
{
    int key;
    int unk4;
    int unk8;
};
struct Key
{
    int unk0;
    int unk4;
};
int __cdecl FUN_00985740(int, int, int);
__forceinline int compare(Entry *e, Key *k)
{
    return -FUN_00985740(k->unk0, e->key, k->unk4);
}
// Searches sorted entries for a matching key.
// FUNCTION: 0x009869D0
int FUN_009869D0(Entry **entries, int count, Key *key)
{
    int low = 0;
    int high = count - 1;
    if (high > 0)
    {
        do
        {
            if (high == -1)
                break;
            int mid = (high + low) / 2;
            int result = compare(&(*entries)[mid], key);
            if (result == 0)
                return mid;
            if (result < 0)
                low = mid + 1;
            else
                high = mid - 1;
        } while (low < high);
    }
    if (low == high && compare(&(*entries)[low], key) == 0)
        return low;
    return -1;
}
