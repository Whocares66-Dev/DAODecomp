#include <windows.h>
#include "GFxLog.h"
struct StringData
{
    int unk0, unk4;
    LONG refs;
    char text[1];
};
struct StringHolder
{
    StringData *data;
    StringHolder(const char *);
    unsigned FUN_0090EEA0();
    bool FUN_0091F8C0(const char *);
};
struct Pair
{
    StringHolder *key;
    unsigned *value;
};
struct HashTable
{
    bool FUN_0096B3E0(StringHolder *, unsigned *);
    void FUN_0096C6E0(Pair *);
};
class GFxSpriteDef
{
  public:
    char pad0[0x14];
    HashTable table;
    char pad18[4];
    unsigned unk1C;
    char pad20[0x10];
    unsigned char unk30;
    void FUN_0096C980(const char *, GFxLog *);
};
// Adds a frame name and updates special frame flags.
// FUNCTION: 0x0096C980
void GFxSpriteDef::FUN_0096C980(const char *name, GFxLog *log)
{
    const char *original = name;
    StringHolder holder(name);
    StringHolder *str = &holder;
    union {
        Pair pair;
        unsigned old;
    };
    old = 0;
    if (table.FUN_0096B3E0(str, &old) == 1 && log)
        log->LogError("AddFrameName(%d, '%s') -- frame name already assigned to "
                      "frame %d; overriding\n",
                      unk1C, original, old);
    if (str->FUN_0090EEA0() > 0 && str->data->text[0] == '_')
    {
        if (str->FUN_0091F8C0("_up"))
            unk30 |= 1;
        else if (str->FUN_0091F8C0("_down"))
            unk30 |= 2;
        else if (str->FUN_0091F8C0("_over"))
            unk30 |= 4;
    }
    log = (GFxLog *)unk1C;
    pair.key = str;
    pair.value = (unsigned *)&log;
    table.FUN_0096C6E0(&pair);
    StringData *data = str->data;
    if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
        GMemory::Free(data);
}
