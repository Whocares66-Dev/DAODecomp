#include <vector>
class GraphicsStructures {
public:
    class StreamData { public: ~StreamData(); };
    std::vector<void*> indices;
    void DeleteAllStreamData(bool freeStorage);
};
// FUNCTION: 0x0059D260
void GraphicsStructures::DeleteAllStreamData(bool freeStorage)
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
