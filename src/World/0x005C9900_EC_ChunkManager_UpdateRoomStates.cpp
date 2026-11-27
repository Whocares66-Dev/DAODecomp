#include "EC/ChunkManager.h"
#include "EC/ChunkViewer.h"

template<> inline __declspec(noinline) void std::vector<EC::ChunkViewer*>::push_back(EC::ChunkViewer* const& val)
{
    this->insert(this->end(), val);
}

// FUNCTION: 0x005C9900
void EC::ChunkManager::UpdateRoomStates()
{
    unsigned int count = viewers.size();
    EC::ChunkViewer** viewerData = viewers.Begin();
    field4F8.Clear(false);
    for (unsigned int i = 0; i < count; ++i) {
        EC::ChunkViewer* viewer = viewerData[i];
        if (viewer->active) {
            field4F8.push_back(viewer);
            viewer->Update(this);
        }
    }

    count = field4F8.size();
    unsigned int roomCount = rooms.Size();
    unsigned int j = 0;
    IRoomLayout** roomData = rooms.GetData();
    EC::ChunkViewer** activeData = field4F8.Begin();
    for (; j < roomCount; ++j) {
        IRoomLayout* room = roomData[j];
        if (room != 0 && room->loadState != 3) {
            UpdateRoomState(room, activeData, count);
        }
    }
}
