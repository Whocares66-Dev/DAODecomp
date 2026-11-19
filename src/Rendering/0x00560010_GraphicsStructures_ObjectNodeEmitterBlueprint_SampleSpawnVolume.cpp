namespace GraphicsStructures {

class SpawnVolume {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void SampleSpawnPoint(void* outPosition, void* outNormal, bool a, bool b, bool c);
};

class ObjectNodeEmitterBlueprint {
public:
    char pad0[0x130];
    unsigned char flags130;
    unsigned char flags131;
    char pad1[0x1fc - 0x132];
    SpawnVolume* spawnVolume;

    void SampleSpawnVolume(void* outPosition, void* outNormal);
};

}

// FUNCTION: 0x00560010
void GraphicsStructures::ObjectNodeEmitterBlueprint::SampleSpawnVolume(void* outPosition, void* outNormal)
{
    unsigned char bVar1 = flags131;
    spawnVolume->SampleSpawnPoint(outPosition, outNormal, (flags130 >> 7) != 0, (bVar1 & 1) != 0, ((bVar1 >> 4) & 1) != 0);
}
