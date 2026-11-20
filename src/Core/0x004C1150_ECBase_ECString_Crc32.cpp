unsigned int __cdecl Crc32Wide(void* data, int length);

namespace ECBase {
class ECString {
public:
    int unk0;
    void* data4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned capacity18;
    const wchar_t* c_str() const { return capacity18 >= 8 ? *(const wchar_t* const*)&data4 : (const wchar_t*)&data4; }
    unsigned size() const { return unk14; }
    unsigned int Crc32();
};
}

// FUNCTION: 0x004C1150
unsigned int ECBase::ECString::Crc32()
{
return Crc32Wide((void*)c_str(), size());
}
