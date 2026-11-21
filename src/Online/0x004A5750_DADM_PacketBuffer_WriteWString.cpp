namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t* ptr; wchar_t buf[8]; };
    unsigned int size;
    unsigned int res;
};
}
namespace DADM {
class PacketBuffer {
public:
    void WriteDword(unsigned int value);
    void WriteWChars(void* src, unsigned int count);
    void WriteWString(const std::wstring& str);
    int unk0;
    unsigned int* cursor;
    int unk8;
    int consumed;
};
void PacketBuffer::WriteDword(unsigned int value) {
    *cursor = value;
    cursor += 1;
    consumed += 4;
}
}

// FUNCTION: 0x004A5750
void DADM::PacketBuffer::WriteWString(const std::wstring& str)
{
    unsigned int count = str.size;
    WriteDword(count * 2);
    WriteWChars(str.res >= 8 ? str.ptr : (void*)str.buf, count);
}
