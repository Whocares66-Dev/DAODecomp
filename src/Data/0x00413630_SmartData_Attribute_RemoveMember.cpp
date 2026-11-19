namespace stdext {
class hash_map {
public:
    unsigned int erase(const unsigned int& key);
};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    void RemoveMember(unsigned int key);
};
}

// FUNCTION: 0x00413630
void SmartData::Attribute::RemoveMember(unsigned int key)
{
    unsigned int k = key;
    ((stdext::hash_map*)((Stub*)this)->GetAddress_0xC())->erase(k);
    this->vf09();
}
