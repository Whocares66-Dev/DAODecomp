namespace std {
class wstring {
public:
    int unk[5];
};
}

class ECResMan {
public:
    static int* Manager();
};

class DADM : public std::wstring {
public:
    void BeginContentEvent(bool installed);
    int pad0[(0x160 - 0x14) / 4];
    char pad1;
    char pad2;
    bool unk162;
};

// FUNCTION: 0x004A5500
void DADM::BeginContentEvent(bool installed)
{
    if (ECResMan::Manager() != 0) {
        int* p = ECResMan::Manager();
        *p = *p + 1;
    }
    if (!installed) {
        unk162 = true;
    }
}
