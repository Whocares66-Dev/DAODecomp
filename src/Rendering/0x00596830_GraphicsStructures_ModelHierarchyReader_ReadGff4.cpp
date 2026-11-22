#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace GraphicsStructures {
class ModelHierarchyReader {
public:
    char pad0[0x24];
    void* ReadObjectBlueprint(void* structReader);
    bool FinishOwnBlueprint();
    bool ReadGff4(const void* image, unsigned int size);
};
}

static __forceinline bool CheckHeader(const void* image, unsigned int size)
{
    if (image == 0 || size <= 0x1c) return false;
    if (*(const int*)image != 0x20464647) return false;
    if (*(const int*)((const char*)image + 4) == 0x302e3456) return true;
    return false;
}

// FUNCTION: 0x00596830
bool GraphicsStructures::ModelHierarchyReader::ReadGff4(const void* image, unsigned int size)
{
    int reader[4];
    unsigned int viewStorage[2];
    Gff4::ImageView& view = *(Gff4::ImageView*)viewStorage;
    view.unk0 = (unsigned int)image;
    view.unk4 = size;
    bool valid = image != 0 && size > 0x1c && *(const int*)image == 0x20464647 && *(const int*)((const char*)image + 4) == 0x302e3456;
    if (!valid) {
        return false;
    }
    view.GetRootStructReader(reader);
    General::SafePointer* bp = (General::SafePointer*)((char*)this + 0x24);
    bp->Assign(ReadObjectBlueprint(reader));
    if (*(int*)((char*)this + 0x24) == 0) {
        return false;
    }
    return FinishOwnBlueprint();
}
