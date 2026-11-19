// Candidate for 0x00701920 WorldMap::Clone.

void* operator new(unsigned int size);

class WorldMap {
public:
    WorldMap(const WorldMap& other);
    void* Clone();

    int pad0[0x104 / 4];
};

// FUNCTION: 0x00701920
void* WorldMap::Clone()
{
    return new WorldMap(*this);
}
