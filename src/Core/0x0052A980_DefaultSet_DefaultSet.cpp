#include <windows.h>
#include <map>

namespace Math {
struct VectorUA4f { float v[4]; };
}

class GuiMovieEntry {
public:
    char pad0[0x14];
    GuiMovieEntry(const GuiMovieEntry& other);
    ~GuiMovieEntry();
};

class DefaultSet {
public:
    std::map<unsigned int, Math::VectorUA4f> tree;
    GuiMovieEntry* entry;
    ~DefaultSet();
};

// FUNCTION: 0x0052A980
DefaultSet::~DefaultSet()
{
    delete entry;
}
