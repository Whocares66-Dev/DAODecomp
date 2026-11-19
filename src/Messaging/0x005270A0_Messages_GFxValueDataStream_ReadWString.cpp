// Candidate for 0x005270A0 Messages::GFxValueDataStream::ReadWString.

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace Messages {
class DataStream {
public:
    virtual ~DataStream();
    virtual void vf04() = 0;
    virtual void ReadFloat4(void* out) = 0;
    virtual void ReadInt4(void* out) = 0;
    virtual void ReadInt2(void* out) = 0;
    virtual void ReadWString(void* out) = 0;
    virtual void ReadWChar(void* out) = 0;
    virtual void ReadFloat(void* out) = 0;
    virtual void ReadUInt32(void* out) = 0;
    virtual void ReadInt32(void* out) = 0;
    virtual void ReadUInt16(void* out) = 0;
    virtual void ReadInt16(void* out) = 0;
    virtual void ReadUInt8(void* out) = 0;
    virtual void ReadBool(void* out) = 0;
    virtual void ReadWString2(void* out) = 0;
};

class GFxValueDataStream : public DataStream {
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
        const wchar_t* str;
        int unkC;
    };
    Entry* entries;
    unsigned int count;
    unsigned int index;
};
}

// FUNCTION: 0x005270A0
void Messages::GFxValueDataStream::ReadWString2(void* out)
{
    unsigned int i = this->index;
    if (i < this->count) {
        reinterpret_cast<ECBase::ECString*>(out)->Assign(this->entries[i].str);
        this->index = this->index + 1;
    }
}
