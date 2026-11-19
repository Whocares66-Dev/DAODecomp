class WorldDatabase {
public:
    static WorldDatabase* Get();
    unsigned int AddObject(unsigned int id, void* obj);
};

class GameObject {
public:
    virtual void Slot0();
    virtual void Slot1(unsigned int r);
};

class CGameObjectArray {
public:
    static unsigned int __stdcall AddObject(unsigned int id, GameObject* obj);
};

// FUNCTION: 0x00A580E0
unsigned int __stdcall CGameObjectArray::AddObject(unsigned int id, GameObject* obj)
{
    if (obj == 0) {
        return 0xffffffff;
    }
    unsigned int r = WorldDatabase::Get()->AddObject(id, obj);
    obj->Slot1(r);
    return r;
}
