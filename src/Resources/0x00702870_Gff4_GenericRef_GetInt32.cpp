namespace Gff4 {
class Block {
public:
    bool FindChild(unsigned int offset, void **child);
};

class GenericRef {
public:
    Block *block;
    unsigned int offset;
    int GetInt32();
};
}

// FUNCTION: 0x00702870
int Gff4::GenericRef::GetInt32()
{
    void *local = 0;
    if (block->FindChild(offset + 4, &local)) {
        return **(int **)((char *)local + 8);
    }
    return 0;
}
