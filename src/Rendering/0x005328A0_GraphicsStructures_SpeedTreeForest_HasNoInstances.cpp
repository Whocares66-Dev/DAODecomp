namespace std {
template<class T> struct vector {
    bool empty();
};
}

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    unsigned int GetModelGroupCount();
    void* GetModelGroupAt(unsigned int index);
    bool HasNoInstances();
    int pad0[0x3c / 4];
    int groupBegin;
    int groupEnd;
};
}

// FUNCTION: 0x005328A0
bool GraphicsStructures::SpeedTreeForest::HasNoInstances()
{
    unsigned int index = 0;
    unsigned int count = this->GetModelGroupCount();
    if (count > 0) {
        do {
            void* g = this->GetModelGroupAt(index);
            if (g != 0) {
                if (!((std::vector<void*>*)((char*)g + 4))->empty())
                    return false;
            }
            index = index + 1;
            count = this->GetModelGroupCount();
        } while (index < count);
    }
    return true;
}
