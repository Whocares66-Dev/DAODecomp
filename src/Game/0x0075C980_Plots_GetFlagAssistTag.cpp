namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Gff4 {
class StructReader {
public:
    int unk0;
    int unk4;
    int unk8;
    void* dataPtr;
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};
}

class Plots {
public:
    Gff4::StructReader* GetFlagAssistStruct(void* out, unsigned int plotIndex, int flagId, unsigned int index);
    std::wstring GetFlagAssistTag(unsigned int plot, int flag, unsigned int index);
};

// FUNCTION: 0x0075C980
std::wstring Plots::GetFlagAssistTag(unsigned int plot, int flag, unsigned int index)
{
    Gff4::StructReader buf;
    return GetFlagAssistStruct(&buf, plot, flag, index)->ReadWStringById(0x32dc, std::wstring());
}
