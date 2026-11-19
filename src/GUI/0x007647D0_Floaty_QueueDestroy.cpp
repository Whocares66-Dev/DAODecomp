// Candidate for 0x007647D0 Floaty::QueueDestroy.

namespace std {
template <class T>
struct vector {
    void push_back(T* value);
};
}

extern std::vector<void*> g_floatyBatchDestroyIDs;

class Floaty {
public:
    void QueueDestroy();

    int pad0[5];
    int unk14;
};

// FUNCTION: 0x007647D0
void Floaty::QueueDestroy()
{
    g_floatyBatchDestroyIDs.push_back((void**)&unk14);
}
