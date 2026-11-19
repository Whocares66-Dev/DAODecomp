namespace Messages {
class GFxValueDataStream {
public:
    char pad0[4];
    struct Entry {
        int unk0;
        int unk4;
        double value;
    };
    Entry* entries;
    unsigned int count;
    unsigned int index;
    void ReadUInt16(void* out);
};
}

// FUNCTION: 0x00527190
void Messages::GFxValueDataStream::ReadUInt16(void* out)
{
    if (this->index < this->count) {
        *(unsigned short*)out = (unsigned short)(int)this->entries[this->index].value;
        this->index = this->index + 1;
    }
}
