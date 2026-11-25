#include "CCArea.h"
#include "EC/ChunkManager.h"

// out of line in the exe (0x0067D390, the library's std::vector<unsigned int>::size: one folded body)
template<> std::vector<int>::size_type std::vector<int>::size() const;
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

// FUNCTION: 0x006886F0
void CCArea::RoomsSeen(ECBase::ECDynArray<int>* param_1)
{
    static int s_roomsSeenDisabled;
    CCArea* self = this;
    if (self->GetRoomCount() != 0 && !s_roomsSeenDisabled) {
        self->unk608 = 0;
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> found(i);
        if (param_1->size() > 0) {
            do {
                IRoomLayout* room = static_cast<IRoomLayout*>(self->GetRoomById((*param_1)[i]));
                if (room != 0) {
                    unsigned int value = (*param_1)[i];
                    if (found.IndexOf(value) == -1) {
                        found.push_back(value);
                    }
                    ECBase::ECDynArray<unsigned int>* r = &room->visibilityList;
                    unsigned int j = 0;
                    if (r->size() > 0) {
                        do {
                            if (self->RoomsConnectedForSight(room, (*r)[j])) {
                                unsigned int* d = &(*r)[j];
                                if (found.IndexOf(*d) == -1) {
                                    found.push_back(*d);
                                }
                            }
                            j++;
                        } while (j < r->size());
                    }
                }
                i++;
            } while (i < param_1->size());
        }
        unsigned int n = found.InlineSize();
        unsigned int k = 0;
        if (n > 0) {
            do {
                unsigned int* v = &found[k];
                if (self->roomsViewed.IndexOf(*v) == -1) {
                    self->roomsViewed.push_back(*v);
                }
                k++;
            } while (k < n);
        }
        EC::ChunkManager* chunks = self->chunkManager_658;
        if (chunks != 0) {
            int idx = 0;
            int count = chunks->GetRoomCount();
            if (count > 0) {
                do {
                    IRoomLayout* room = chunks->GetRoomAtIndex(idx);
                    if (room != 0) {
                        unsigned int id = room->roomId;
                        if (found.VectorContains(id)) {
                            room->SetSeen(1, 0);
                            room->Show(1);
                        } else {
                            id = room->roomId;
                            if (self->roomsViewed.VectorContains(id)) {
                                room->SetSeen(2, 0);
                                room->Show(1);
                            } else {
                                room->SetSeen(0, 0);
                                room->Show(0);
                            }
                        }
                    }
                    idx++;
                    count = chunks->GetRoomCount();
                } while (idx < count);
            }
        }
    }
}