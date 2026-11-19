// Candidate for 0x00A582C0 CGameObject::SaveToStruct.

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
};
}

class CGameObject {
public:
    int pad0;
    void SaveToStruct(void* saveBlock);
};

// FUNCTION: 0x00A582C0
void CGameObject::SaveToStruct(void* saveBlock)
{
    int value = ((SmartData::Attribute*)((char*)this + 4))->Get();
    ((Gff4::BlockRef*)saveBlock)->SetInt32(0x17, &value);
}
