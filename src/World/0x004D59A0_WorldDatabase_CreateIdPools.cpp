class WorldDatabase {
public:
    class IdPool {
    public:
        unsigned int first;
        unsigned int last;
        unsigned int lastGiven;
        unsigned char wrapped;

        IdPool(unsigned int first, unsigned int last) throw();
    };

    void CreateIdPools();
private:
    char pad0[0x30];
public:
    IdPool* idPoolGroup0;
    IdPool* idPoolGroup1;
    IdPool* idPoolGroup2;
};

// FUNCTION: 0x004D59A0
void WorldDatabase::CreateIdPools()
{
    this->idPoolGroup0 = new IdPool(1, 0x3fffffff);
    this->idPoolGroup1 = new IdPool(0x40000000, 0x7fffffff);
    this->idPoolGroup2 = new IdPool(0x80000000, 0xfffffffe);
}
