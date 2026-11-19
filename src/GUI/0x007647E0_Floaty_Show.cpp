namespace std {
template<class T> struct vector {
    void push_back(void* value);
};
}

extern std::vector<void*> g_floatyBatchShowIDs;

class Floaty {
public:
    void Show();

    int pad0[4];
    int unk10;
    unsigned int unk14;
    bool unk18;
};

// FUNCTION: 0x007647E0
void Floaty::Show()
{
    unk18 = true;
    g_floatyBatchShowIDs.push_back(&unk14);
}
