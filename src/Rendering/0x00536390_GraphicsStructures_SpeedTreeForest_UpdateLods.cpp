extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> class vector {
public:
    bool empty();
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    T* data() {
        T* f = _Myfirst;
        if (f != 0 && (f == 0 ? 0 : (unsigned int)(_Mylast - f)) != 0) {
            if (f > _Mylast) _invalid_parameter_noinfo();
            if (!(f < _Mylast)) _invalid_parameter_noinfo();
            return f;
        }
        return 0;
    }
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
};
}

class SpeedTreeBatch {
public:
    int pad0[0x14 / 4];
    std::vector<void*> items;
};

class SpeedTree {
public:
    void UpdateGroupLods(void* batch);
};

namespace GraphicsStructures {
class SpeedTreeForest {
public:
    void UpdateLods();
    int pad0[0x38 / 4];
    std::vector<SpeedTreeBatch*> groups;
    unsigned int drawFlags;
};
}

// FUNCTION: 0x00536390
void GraphicsStructures::SpeedTreeForest::UpdateLods()
{
    SpeedTreeBatch* batch;
    unsigned int i;
    unsigned int n = groups.size();
    SpeedTreeBatch** arr = groups.data();
    this->drawFlags &= 0xfffffffd;
    bool allEmpty = true;
    for (i = 0; i < n; ++i) {
        batch = arr[i];
        ((SpeedTree*)this)->UpdateGroupLods(batch);
        if (!batch->items.empty()) allEmpty = false;
    }
    if (!allEmpty) return;
    this->drawFlags |= 2;
}
