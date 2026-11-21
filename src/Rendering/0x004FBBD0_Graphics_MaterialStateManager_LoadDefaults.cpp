#include "Graphics/IMemoryFootprint.h"
#include <limits.h>
#include <string.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Console {
class ConsoleString {
public:
    int* GetColor();
};
}

namespace std {
template<class A, class B> struct pair { A first; B second; };
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : unsigned(last - first);
    }

    __forceinline T& operator[](unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& At(unsigned i) {
        if (i < size())
            return (*this)[i];
        return s_default;
    }
};
}

namespace Graphics {
struct MaterialStateEntry {
    int unk0;
    int unk4;
    int unk8;
    unsigned char unkC;
    char padD[55];
};

class MaterialState {
public:
    std::vector<MaterialStateEntry>& GetAddress_0x38();
};
}
namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* raw;
    int unk4;
    T* Get();
};
}
namespace Graphics {
class MaterialStateManager : public IMemoryFootprint {
public:
    void LoadDefaults();
    int pad4[4];
    Multithreading::SynchSafePointer<Graphics::MaterialState> sp14;
    Multithreading::SynchSafePointer<Graphics::MaterialState> sp1c;
    int unk24;
    int unk28;
    unsigned char unk2C[2][51];
    unsigned char* unk94;
    unsigned char* unk98;
    int unk9C[51];
    int unk168[192];
    unsigned char unk468[2][192];
    unsigned char* unk5E8;
    unsigned char* unk5EC;
};
}

// FUNCTION: 0x004FBBD0
void Graphics::MaterialStateManager::LoadDefaults()
{
    for (int i = 0; i < 51; ++i)
        unk9C[i] = INT_MAX;
    for (int column = 0; column < 12; ++column) {
        for (int row = 0; row < 16; ++row)
            unk168[row * 12 + column] = INT_MAX;
    }

    memset(unk2C, 0, sizeof(unk2C));
    memset(unk468, 0, sizeof(unk468));
    unk94 = unk2C[0];
    unk98 = unk2C[1];
    unk5E8 = unk468[0];
    unk5EC = unk468[1];

    if (sp14.raw) {
        Console::ConsoleString* defaultObject = (Console::ConsoleString*)sp14.Get();
        typedef std::vector<std::pair<int, int> > RenderStates;
        RenderStates& states = *(RenderStates*)defaultObject->GetColor();
        int stateCount = states.size();
        for (int i = 0; i < stateCount; ++i) {
            unk9C[states.At(i).first] = states.At(i).second;
        }

        typedef std::vector<MaterialStateEntry> Entries;
        MaterialState* material = sp14.Get();
        Entries& entries = material->GetAddress_0x38();
        int entryCount = entries.size();
        for (int i = 0; i < entryCount; ++i) {
            if (!entries.At(i).unkC)
                unk168[entries.At(i).unk0 * 12 + entries.At(i).unk4] = entries.At(i).unk8;
        }
    }
}
