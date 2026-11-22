#include <vector>
// Isolate the header's minimal STL declarations from the full VC8 STL used below.
#define std StreamDataHeaderSTL
#include "GraphicsStructures/StreamData.h"
#undef std

namespace GraphicsStructures {
void __fastcall DeleteAllStreamData(std::vector<void*>& indices, void*, bool freeStorage);
}

// FUNCTION: 0x0059D260
void __fastcall GraphicsStructures::DeleteAllStreamData(std::vector<void*>& indices, void*, bool freeStorage)
{
    unsigned int count = (unsigned int)indices.size();
    for (unsigned int i = 0; i < count; ++i) {
        StreamData* slot = (StreamData*)indices[i];
        if (slot != 0) {
            slot->~StreamData();
            operator delete(slot);
        }
    }
    if (freeStorage) {
        indices.clear();
        std::vector<void*>().swap(indices);
    } else {
        indices.resize(0, 0);
    }
}
