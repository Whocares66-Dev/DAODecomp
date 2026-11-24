#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
// best attempt, score 4 (0 = match), Claude Haiku 5.5: 0 bytes differ (score 4 = one reference problem). Copy ctor Resource(const Resource&) with name(other.name) init, then field copies; all bytes match. Only remaining issue: the callee 0x004C2510 is named std::wstring::wstring_copy in the address library, but the real callee is the std::wstring copy constructor (C++ ctors cannot be named wstring_copy). NAME: 0x004C2510 std::wstring::wstring_copy cannot be right because it is invoked as the copy constructor (init-list member copy of name(other.name)); the library name should probably be std::wstring::wstring (copy ctor).


class Resource {
public:
    Resource(const Resource& other);
    std::wstring name;      // +0x0
    void* source;           // +0x1C
    void* bytes;            // +0x20
    int unk24;              // +0x24
    unsigned int offset;    // +0x28
    unsigned int fileSize;  // +0x2C
    unsigned int length;    // +0x30
    int state;              // +0x34
    unsigned short unk38;   // +0x38
    unsigned char unk3A;    // +0x3A
    unsigned char unk3B;    // +0x3B
    bool borrowed;          // +0x3C
    bool read;              // +0x3D
};

// FUNCTION: 0x004CC430
Resource::Resource(const Resource& other)
    : name(other.name) {
    source = other.source;
    bytes = other.bytes;
    unk24 = other.unk24;
    offset = other.offset;
    fileSize = other.fileSize;
    length = other.length;
    state = other.state;
    unk38 = other.unk38;
    unk3A = other.unk3A;
    unk3B = other.unk3B;
    borrowed = other.borrowed;
    read = other.read;
}
