// Candidate for 0x006CC040 SaveLoadProxy::ReadMetaTimePlayed. Check: python tools/daocheck.py <this file>

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    int ReadDword(void* field, unsigned int* out);
};
}

namespace DateTimeLocalization {
void FormatElapsedTime(int seconds, void* outString);
}

class SaveLoadProxy {
public:
    static void __stdcall ReadMetaTimePlayed(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest);
};

// FUNCTION: 0x006CC040
void __stdcall SaveLoadProxy::ReadMetaTimePlayed(unsigned int s0, unsigned int s1, unsigned int s2, unsigned int s3, void* dest)
{
    unsigned int local_14;
    unsigned int local_10[4];
    local_14 = 0;
    Gff4::StructReader* reader = (Gff4::StructReader*)&s0;
    void* field = reader->GetTemplateView(&local_10[0])->FindFieldById(0x41a1);
    int seconds = reader->ReadDword(field, &local_14);
    DateTimeLocalization::FormatElapsedTime(seconds, dest);
}
