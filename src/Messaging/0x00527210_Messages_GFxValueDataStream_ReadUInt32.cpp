namespace Messages {
class GFxValueDataStream {
public:
    virtual ~GFxValueDataStream();
    virtual void vf04();
    virtual void ReadFloat4(void* out);
    virtual void ReadInt4(void* out);
    virtual void ReadInt2(void* out);
    virtual void ReadWString(void* out);
    virtual void ReadWChar(void* out);
    virtual void ReadFloat(void* out);
    virtual void ReadUInt32(void* out);
    virtual void ReadInt32(void* out);
    virtual void ReadUInt16(void* out);
    virtual void ReadInt16(void* out);
    virtual void ReadUInt8(void* out);
    virtual void ReadBool(void* out);
    virtual void ReadWString2(void* out);

    struct Entry {
        int unk0;
        int unk4;
        double value;
    };
    Entry* entries;
    unsigned int count;
    unsigned int index;
};
}

// FUNCTION: 0x00527210
void Messages::GFxValueDataStream::ReadUInt32(void* out)
{
    unsigned int i = this->index;
    if (i < this->count) {
        *(unsigned int*)out = (unsigned int)this->entries[i].value;
        this->index = this->index + 1;
    }
}
