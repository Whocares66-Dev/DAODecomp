#include "GraphicsStructures/MeshXMLBuilder.h"
#include <vector>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#include "GraphicsStructures/XMLBuilder.h"
#include "Gff4/FlatRef.h"
#include "Multithreading/SynchSafePointer.h"

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

int __cdecl _wtoi(const wchar_t* s);

namespace Stub {
class Folded {
public:
    void SetDword_0x24(int value);
};
}

namespace Graphics {
class Model;
}


// From src/Rendering/0x0057F610_GraphicsStructures_MeshXMLBuilder_SetName.cpp
// FUNCTION: 0x0057F610
void GraphicsStructures::MeshXMLBuilder::SetName(const wchar_t* n)
{
    name.Assign(n);
}

// From src/Rendering/0x0057F780_GraphicsStructures_MeshXMLBuilder_ReadAttributes.cpp
// FUNCTION: 0x0057F780
void GraphicsStructures::MeshXMLBuilder::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0)
            SetName(attributes[i + 1]);
        else if (_wcsicmp(attributes[i], L"Version") == 0)
            ((Stub::Folded*)this)->SetDword_0x24(_wtoi(attributes[i + 1]));
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x00580240_GraphicsStructures_MeshXMLBuilder_AddChunk.cpp
// FUNCTION: 0x00580240
void GraphicsStructures::MeshXMLBuilder::AddChunk(unsigned int chunkBuilder)
{
    chunks.push_back(chunkBuilder);
}

// From src/Rendering/0x005810F0_GraphicsStructures_MeshXMLBuilder_MeshXMLBuilder.cpp
// FUNCTION: 0x005810F0
GraphicsStructures::MeshXMLBuilder::MeshXMLBuilder(const Multithreading::SynchSafePointer<Graphics::Model>& modelPointer, Gff4::FlatRef flatRef)
    : XMLBuilder((unk4 = 1, *this)), model(modelPointer), flatRef40(flatRef)
{
}
