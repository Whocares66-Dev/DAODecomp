unsigned int __cdecl Crc32Wide(void* data, int length);

struct TokenHashMapStub {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void RegisterSlot5(void* name, unsigned int key);
};

namespace SmartData {
class TokenManager {
public:
    int unk0;
    TokenHashMapStub TokenManager_data;
    void SetObject(unsigned int key, void* obj);
    void RegisterToken(void* name, void* value);
};
}

// FUNCTION: 0x00456540
void SmartData::TokenManager::RegisterToken(void* name, void* value)
{
    unsigned int hash;
    int len = ((int*)name)[5];
    void* data;
    if (((unsigned int*)name)[6] >= 8)
        data = *(void**)((char*)name + 4);
    else
        data = (char*)name + 4;
    hash = Crc32Wide(data, len);
    SetObject(hash, value);
    TokenManager_data.RegisterSlot5(name, hash);
}
