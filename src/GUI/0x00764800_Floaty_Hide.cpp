namespace std {
template<class T>
struct vector {
    void push_back(T value);
};
}

extern std::vector<unsigned int*> g_floatyBatchHideIDs;

class Floaty {
public:
    void Hide();

    int pad0[5];
    unsigned int unk14;
    bool unk18;
};

// FUNCTION: 0x00764800
void Floaty::Hide()
{
    unk18 = false;
    g_floatyBatchHideIDs.push_back(&unk14);
}
