// Candidate for 0x005271E0 Messages::GFxValueDataStream::ReadInt32.

namespace Messages {
class GFxValueDataStream {
public:
    struct Entry {
        int unk0;
        int unk4;
        double value;
    };
    int unk0;
    Entry* entries;
    unsigned int count;
    unsigned int index;
    void ReadInt32(void* out);
};
}

// FUNCTION: 0x005271E0
void Messages::GFxValueDataStream::ReadInt32(void* out)
{
    unsigned int i = this->index;
    if (i < this->count) {
        *(int*)out = (int)this->entries[i].value;
        this->index = this->index + 1;
    }
}
