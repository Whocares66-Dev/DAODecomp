class Stub {
public:
    void SetDword_0xC(void* obj);
};

namespace EC {
class GameObjectProxy {
public:
    GameObjectProxy(int id);
    int pad0[4];
};
}

class WorldDatabase {
public:
    static WorldDatabase* Get();
    unsigned int AddObjectWithId(void* proxy, unsigned int askedId);
    unsigned int AddObject(unsigned int id, void* obj);
};

// FUNCTION: 0x004D6760
unsigned int WorldDatabase::AddObject(unsigned int id, void* obj)
{
    EC::GameObjectProxy* proxy = new EC::GameObjectProxy(id);
    ((Stub*)proxy)->SetDword_0xC(obj);
    return AddObjectWithId(proxy, id);
}
