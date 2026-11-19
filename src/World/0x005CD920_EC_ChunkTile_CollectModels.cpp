namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
};
}

namespace EC {

class ChunkTile {
public:
    int pad0[160];                 // 0x000 .. 0x27F
    unsigned int slots[2];         // 0x280, 0x284
    int pad1[7];                   // 0x288 .. 0x2A3
    float radiusSq;                // 0x2A4
    int pad2[15];                  // 0x2A8 .. 0x2E0
    float distSq;                  // 0x2E4

    void CollectModels(void* outVector);
};

// FUNCTION: 0x005CD920
void ChunkTile::CollectModels(void* outVector) {
    if (!(distSq / radiusSq > 2500.0)) {
        std::vector<unsigned int>* out = (std::vector<unsigned int>*)outVector;
        unsigned int* p = slots;
        int i = 2;
        do {
            if (*p != 0) {
                out->push_back(*p);
            }
            p = p + 1;
            i = i - 1;
        } while (i != 0);
    }
}

}
