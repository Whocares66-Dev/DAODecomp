// Candidate for 0x0069E310 CreaturePoolRef::GetAvailable.

struct CreaturePoolEntry {
    char pad0[0x1c];
    unsigned char available;
};

class CreaturePoolRef {
public:
    CreaturePoolEntry* entry;
    unsigned char GetAvailable();
};

// FUNCTION: 0x0069E310
unsigned char CreaturePoolRef::GetAvailable()
{
    unsigned char result = 0;
    if (entry != 0) {
        result = entry->available;
    }
    return result;
}
