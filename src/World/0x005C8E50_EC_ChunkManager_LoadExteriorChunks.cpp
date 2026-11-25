// Candidate for 0x005C8E50 EC::ChunkManager::LoadExteriorChunks.

#include "EC/ChunkManager.h"
#include "EC/CExteriorChunk.h"
#include "ILayoutPolicy.h"

// FUNCTION: 0x005C8E50
void EC::ChunkManager::LoadExteriorChunks()
{
    if (listener4E4) {
        delete listener4E4;
    }
    listener4E4 = 0;
    int iVar2 = ia4;
    int iStack_4 = ia0;
    if (iVar2 > 0 && iStack_4 > 0) {
        FixedArray<IRoomLayout*>* roomSlots = &this->rooms;
        roomSlots->Resize(iStack_4 * iVar2);
        if (iStack_4 > 0) {
            for (int y = 0; y < iStack_4; ++y) {
                for (int iStack_c = 0; iStack_c < iVar2; ++iStack_c) {
                        unsigned int key = y * iVar2 + iStack_c;
                        int roomId = GetRoomIdOfCell(key);
                        if (roomId >= 0) {
                            const ECBase::ECString& name = GetRoomName(roomId);
                            EC::CExteriorChunk* ch = NewExteriorChunk(roomId, key, name);
                            if (ch == 0) break;
                            ch->BuildVisibilityMasks(0);
                            ch->LoadTiles(this);
                            if (ch->loadState != 3) {
                                IRoomLayout** slot = key >= roomSlots->count ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : roomSlots->Data() + key;
                                *slot = ch;
                            } else {
                                delete ch;
                                IRoomLayout** slot = key >= roomSlots->count ? &ECBase::ECStaticArray<IRoomLayout*>::s_default : roomSlots->Data() + key;
                                *slot = 0;
                            }
                        }
                }
            }
        }
    }
}