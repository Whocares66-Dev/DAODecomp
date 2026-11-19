int _ftol2_sse();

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
    void ReadInt16(void* out);
};
}

// FUNCTION: 0x00527160
void Messages::GFxValueDataStream::ReadInt16(void* out)
{
    if (this->index < this->count) {
        *(short*)out = (short)this->entries[this->index].value;
        this->index = this->index + 1;
    }
}
