struct CreaturePoolEntry {
    char pad0[0x1c];
    unsigned char available;
};

class CreaturePoolRef {
public:
    CreaturePoolEntry* entry;
    void SetAvailable(unsigned char available);
};

// FUNCTION: 0x0069E300
void CreaturePoolRef::SetAvailable(unsigned char available)
{
    if (entry != 0) {
        entry->available = available;
    }
}
