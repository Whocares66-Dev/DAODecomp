class AtmosphereConstants {
public:
    void* operator=(void* source);
    char pad0[0x84];
    int unk84;
};

class AtmosphereSky : public AtmosphereConstants {
public:
    void Recompute(void* owner, float a, float b, float c, float d);
};

namespace EC {
class ChunkManager {
public:
    void SetAtmosphere(void* src);
    char pad0[0x120];
    AtmosphereSky liveAtmosphere;
};
}

// FUNCTION: 0x005CFB70
void EC::ChunkManager::SetAtmosphere(void* src)
{
    liveAtmosphere.AtmosphereConstants::operator=(src);
    liveAtmosphere.unk84 = 1;
    liveAtmosphere.Recompute(this, 0.0f, 1.0003f, 2.545e25f, 0.0035f);
}
