#include <vector>

namespace Gff4 {

struct Buf : std::vector<unsigned char> {
    unsigned int Ptr() {
        if (!empty())
            return (unsigned int)&*begin();
        return 0;
    }
};

struct FlatFile {
    char pad0[0x2c];
    Buf data;
};

struct FlatRef {
    FlatFile* file;
    int offset;
    unsigned char* field8;
    void* GetDataPtr();
};

}

// FUNCTION: 0x00A2A9C0
void* Gff4::FlatRef::GetDataPtr() {
    return field8 + file->data.Ptr();
}
