#include "Resources.h"  // verified class header (tools/adopt.py)
extern int DAT_00AF046C;

class GraphicsStructures {
public:
    class ModelHierarchyReader {
    public:
        bool ReadGff4(const void* image, unsigned int size);
    };
    bool LoadModelHierarchy(void* id);
};
// FUNCTION: 0x005968B0
bool GraphicsStructures::LoadModelHierarchy(void* id)
{
    bool result = false;
    Resources resource = Resources::Find(id, DAT_00AF046C);
    if (resource.resource != 0)
        result = ((ModelHierarchyReader*)this)->ReadGff4(resource.Data(), resource.Size());
    return result;
}
