#include <StdWString.h>
class LocString {
public:
    LocString();
    void SetText(const wchar_t* text);
    unsigned char resolved;
    char pad0[3];
    unsigned int stringId;
    std::wstring text;
    unsigned char tlkFlag, hasText, isLiteral;
};
namespace Gff4 {
class Block {
public:
    int pad0[2];
    int* data;
    bool FindChild(volatile unsigned int offset, void** child);
};
}
class TlkString {
public:
    static LocString ReadFromStruct(Gff4::Block* reader, volatile unsigned int offset);
};
// FUNCTION: 0x0062ED60
LocString TlkString::ReadFromStruct(Gff4::Block* reader, volatile unsigned int offset)
{
    LocString result;
    int* data = (int* volatile&)reader->data;
    unsigned int& pos = const_cast<unsigned int&>(offset);
    unsigned int id = *(unsigned int*)((char*)data + pos);
    result.stringId = id;
    Gff4::Block* child = 0;
    if (reader->FindChild(pos + 4, (void**)&child)) {
        int* childData = child->data;
        const wchar_t* text = (const wchar_t*)((char*)childData + 4);
        std::wstring s(text);
        result.SetText((const wchar_t*)&s);
    }
    return result;
}








