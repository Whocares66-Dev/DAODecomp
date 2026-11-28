struct Entry
{
    char pad0[4];
    int unk04;
    char pad08[0x48];
    unsigned unk50;
    char pad54[8];
};
class FeslContext
{
  public:
    char pad0[0x1c];
    unsigned unk1C;
    char pad20[0xc];
    Entry *unk2C;
    Entry *unk30;
    void FUN_00429F00(Entry *, int);
    void FUN_0042A010(unsigned);
};
// Processes expired entries and records the earliest remaining deadline.
// FUNCTION: 0x0042A010
void FeslContext::FUN_0042A010(unsigned now)
{
    bool clean = true;
    unsigned earliest = 0;
    unsigned count = unk30 - unk2C;
    if (count)
    {
        for (unsigned i = 0; i != count; ++i)
        {

            Entry *entry = (Entry *)((char *)unk2C + i * sizeof(Entry));
            if (entry->unk04)
            {
                unsigned deadline = entry->unk50;
                if (now >= deadline)
                {
                    FUN_00429F00(entry, -102);
                    clean = false;
                }
                else
                {
                    if (!earliest || earliest > deadline)
                        earliest = deadline;
                }
            }
        }
        if (!clean)
            return;
    }
    unk1C = earliest;
}
