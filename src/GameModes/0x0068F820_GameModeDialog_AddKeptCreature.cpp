// Candidate for 0x0068F820 GameModeDialog::AddKeptCreature. Check: python tools/daocheck.py <this file>

namespace std {
template <class T>
struct vector {
    void push_back(const T& value);
};
}

class GameModeDialog {
public:
    int pad0[0x2f0 / 4];
    std::vector<unsigned int> keptCreatures;
    void AddKeptCreature(unsigned int creatureId);
};

// FUNCTION: 0x0068F820
void GameModeDialog::AddKeptCreature(unsigned int creatureId)
{
    keptCreatures.push_back(creatureId);
}
