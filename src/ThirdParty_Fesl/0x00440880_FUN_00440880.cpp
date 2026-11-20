namespace FESL {
class FUN_00440880_Class {
public:
    void Destroy();
    FUN_00440880_Class* Release(unsigned char flags);
};
void Free(void* p, int size);
}

// FUNCTION: 0x00440880
FESL::FUN_00440880_Class* FESL::FUN_00440880_Class::Release(unsigned char flags)
{
    this->Destroy();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x110);
    return this;
}
