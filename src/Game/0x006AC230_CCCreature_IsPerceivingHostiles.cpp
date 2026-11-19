// Candidate for 0x006AC230 CCCreature::IsPerceivingHostiles.

namespace Core {
template <class T>
class DefaultSet {
public:
    T* Begin(void* it);
    T* Next(void* it);
};
}

struct SetIterator {
    int a;
    int b;
    bool valid;
};

class CCCreature {
public:
    int pad0[0xC18 / 4];                 // 0x000 - 0xC17
    Core::DefaultSet<int> perceivedIds;  // 0xC18
    int IsHostileTo(int otherId);
    bool IsPerceivingHostiles();
};

// FUNCTION: 0x006AC230
bool CCCreature::IsPerceivingHostiles()
{
    bool found = false;
    SetIterator it;
    it.a = 0;
    it.b = 0;
    it.valid = found;
    int otherId = *perceivedIds.Begin(&it);
    while (it.valid)
    {
        if (IsHostileTo(otherId) == 1)
        {
            found = true;
            break;
        }
        otherId = *perceivedIds.Next(&it);
    }
    return found;
}
