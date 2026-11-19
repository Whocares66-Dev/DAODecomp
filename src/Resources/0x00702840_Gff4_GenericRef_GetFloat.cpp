namespace Gff4 {

class Block {
public:
    bool FindChild(unsigned int offset, void **child);
};

class GenericRef {
public:
    Block *block;
    int offset;
    float GetFloat();
};

// FUNCTION: 0x00702840
float GenericRef::GetFloat()
{
    void *local = 0;
    if (block->FindChild(offset + 4, &local)) {
        return **(float **)((char *)local + 8);
    }
    return 0.0f;
}

}
