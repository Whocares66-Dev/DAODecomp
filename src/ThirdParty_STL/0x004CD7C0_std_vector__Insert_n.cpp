#include <vector>
#include <string>
class Resource {
public:
    Resource();
    Resource(const Resource&);
    ~Resource();

    std::wstring name;
    void* source;
    void* bytes;
    int unk24;
    unsigned offset, fileSize, length;
    int state;
    unsigned short unk38;
    unsigned char unk3A, unk3B;
    bool borrowed, read;
};
// FUNCTION: 0x004CD7C0 std::vector<Resource>::_Insert_n
template class std::vector<Resource>;
