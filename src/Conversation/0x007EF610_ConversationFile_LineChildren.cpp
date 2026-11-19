// Candidate for 0x007EF610 ConversationFile::LineChildren.

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* GetTemplateView(void* out);
    void MakeListReader(void* valueRef, void* result);
};
}

class Conversation {
public:
    Gff4::StructReader* GetLine(void* out, unsigned int index);
};

class ConversationFile : public Conversation {
public:
    const unsigned int* LineChildren(unsigned int line);
};

// FUNCTION: 0x007EF610
const unsigned int* ConversationFile::LineChildren(unsigned int line)
{
    int lineOut[4];
    Gff4::StructReader* reader = GetLine(lineOut, line);
    int tvOut[4];
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(tvOut))->FindFieldById(0x3070);
    int listRef[2];
    reader->MakeListReader(listRef, field);
    return (const unsigned int*)(listRef[1] + 4 + listRef[0]);
}
