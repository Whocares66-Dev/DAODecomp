#include "CreatureArea.h"
namespace EC {
class ChunkManager {
public:
    void RemakeTreeBounds();
};
}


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
