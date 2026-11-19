namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

class LocString {
public:
    LocString();
    void Reset();
    unsigned char resolved;
    unsigned char unk1;
    unsigned char unk2;
    unsigned char unk3;
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

namespace Gff4 {
struct StructReader {
    int unk0;
    int unk4;
    int unk8;
    void* dataPtr;
    void* GetLocalisedString(void* out, unsigned int fieldId, const LocString& defaultValue);
};
}

class Plots
{
public:
    void FindFlagStruct(Gff4::StructReader* out, unsigned int plotIndex, int flagId);
    LocString* GetFlagJournalText(LocString* out, unsigned int plotIndex, int flagId);
};

// FUNCTION: 0x0075C720
LocString* Plots::GetFlagJournalText(LocString* out, unsigned int plotIndex, int flagId)
{
    Gff4::StructReader reader;
    volatile int zero = 0;
    FindFlagStruct(&reader, plotIndex, flagId);
    if (reader.dataPtr != 0)
    {
        reader.GetLocalisedString(out, 0x32cc, LocString());
        return out;
    }
    out->LocString::LocString();
    return out;
}
