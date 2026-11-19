namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
};
}

namespace EC {
class ITimer {
public:
    virtual ~ITimer();
    virtual void Update();
    virtual float GetDeltaSeconds();
    virtual int GetDeltaMilliseconds();
    virtual float SinceUpdate();
    virtual double GetTotalSeconds();
};

class WorldTimer : public EC::ITimer {
public:
    virtual void Update();
    virtual void SetFrozen(bool frozen);
    virtual bool Load(void* reader);
    virtual void Save(void* writer);
    virtual float SinceUpdate();
    void WorldTime(int* a, int* b);
};
}

// FUNCTION: 0x00A35FD0
void EC::WorldTimer::Save(void* writer)
{
    int local_8;
    int local_4;
    WorldTime(&local_8, &local_4);
    reinterpret_cast<Gff4::BlockRef*>(writer)->SetInt32(0x413d, &local_8);
    reinterpret_cast<Gff4::BlockRef*>(writer)->SetInt32(0x413e, &local_4);
}
