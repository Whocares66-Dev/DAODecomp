namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
};
}

class Money {
public:
    void SaveEmpty(void* blockRef);
};

// FUNCTION: 0x007CA090
void Money::SaveEmpty(void* blockRef)
{
    if (*(int*)blockRef != 0) {
        int value = 0;
        ((Gff4::BlockRef*)blockRef)->SetInt32(0x3f54, &value);
    }
}
