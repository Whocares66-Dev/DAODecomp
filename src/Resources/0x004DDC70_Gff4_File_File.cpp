// Candidate for 0x004DDC70 Gff4::File::~File. Check: python tools/daocheck.py <this file>
#include "Gff4/Template.h"

namespace std {
// The vector destructor is compiled separately at 0x004DDC20.
template<> vector<Gff4::Template>::~vector();
}

namespace Gff4 {
class File {
public:
    int pad0[7];                          // 0x00..0x1B
    std::vector<Template> templates;      // +0x1C, 0x10 bytes
    ~File();
};
}

// FUNCTION: 0x004DDC70
Gff4::File::~File() {}
