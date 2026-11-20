struct Guard {
    Guard() {}
    ~Guard();
};

namespace Physics {
class ShapeUserRecord;
}

namespace std {
template<class T> class vector {
public:
    // FUNCTION: 0x00827BE0
    vector(unsigned int count) : first(0), last(0), end(0) {
        if (count > 0) {
            resize(count);
        }
    }
    void resize(unsigned int count);
    int pad0;
    T* first;
    T* last;
    T* end;
    Guard guard;
};
}

template class std::vector<Physics::ShapeUserRecord>;
