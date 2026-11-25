namespace EC {
class ChunkManager {
public:
    void RemakeTreeBounds();
};
}

class CreatureArea {
public:
    char pad0[0x658];
    EC::ChunkManager* chunkManager;
};

#include "CClientExoApp.h"


// FUNCTION: 0x005D6C20
void CClientExoApp::RemakeTreeBounds()
{
    CreatureArea* area = (CreatureArea*)GetControlledCreatureArea();
    if (area != 0) {
        EC::ChunkManager* cm = area->chunkManager;
        if (cm != 0) {
            cm->RemakeTreeBounds();
        }
    }
}
