#include <string>
#pragma auto_inline(off)
#include <vector>
#pragma auto_inline(on)

class Resource {
public:
    Resource();
    ~Resource();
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
    bool unk3B;             // +0x3B
    bool borrowed;          // +0x3C
    bool read;              // +0x3D
};

class ResourceArray {
public:
    std::vector<Resource> vec;
    void Clear(bool destroy);
};


#pragma inline_depth(5)
// FUNCTION: 0x004D0C80
void ResourceArray::Clear(bool destroy)
{
    if (destroy) {
        vec.erase(vec.begin(), vec.end());
        std::vector<Resource>().swap(vec);
        return;
    }
    if (!vec.empty()) {
        vec.resize(0);
    }
}
