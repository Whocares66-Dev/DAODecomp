// Candidate for 0x007647B0 Floaty::QueueCreate.

namespace std {
template<class T>
struct vector {
    void push_back(T value);
};
}

class Floaty {
public:
    void QueueCreate(int symbolId);

    int pad0[4];
    void* unk10;
    unsigned int unk14;
};

extern std::vector<void*> g_floatyBatchCreateIDs;
extern std::vector<int*> g_floatyBatchCreateSymbolIDs;

// FUNCTION: 0x007647B0
void Floaty::QueueCreate(int symbolId)
{
    g_floatyBatchCreateIDs.push_back((void*)&unk14);
    g_floatyBatchCreateSymbolIDs.push_back(&symbolId);
}
