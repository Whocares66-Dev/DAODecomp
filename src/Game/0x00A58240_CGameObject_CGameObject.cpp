namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class A, class B, class C>
class Attribute {
public:
    Attribute(const unsigned int& value);
    virtual ~Attribute();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(unsigned int v);
    int pad[3];
};
}

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SaveToStruct(void* saveBlock);
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual bool ReadFields(void* a1, void* a2, void* a3);
    virtual void GetDebugString(void* outString);
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> CGameObject_data;
    unsigned char objectType;
    CGameObject(unsigned char objectType, unsigned int objectId);
};

// FUNCTION: 0x00A58240
CGameObject::CGameObject(unsigned char objectType, unsigned int objectId)
    : CGameObject_data(0u)
{
    CGameObject_data.vf54(objectId);
    this->objectType = objectType;
}
