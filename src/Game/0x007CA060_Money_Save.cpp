namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Money {
public:
    void Save(void* blockRef);
};

// FUNCTION: 0x007CA060
void Money::Save(void* blockRef)
{
    if (*(int*)blockRef != 0) {
        Gff4::BlockRef* obj = (Gff4::BlockRef*)blockRef;
        blockRef = (void*)((SmartData::Attribute*)((char*)this + 0x90))->Get();
        obj->SetInt32(0x3f54, &blockRef);
    }
}
