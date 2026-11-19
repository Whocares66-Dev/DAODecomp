namespace EC {
class WorldTimer {
public:
    void WorldTime(int* a, unsigned int* b);
    int SubtractTimes(int day1, int ms1, int day2, int ms2, int* outDay, int* outMs);
};
}

class CClientExoApp {
public:
    char pad0[0xd4];
    EC::WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

class ObjectTimer {
public:
    void Update();
    int unk0;
    int unk4;
    int unk8;
};

// FUNCTION: 0x006FA1D0
void ObjectTimer::Update()
{
    int a = 0;
    unsigned int b = 0;
    int d = 0;
    int c = 0;
    EC::WorldTimer* wt = g_clientExoApp->worldTimer;
    wt->WorldTime(&a, &b);
    if (this->unk0 == 0 && this->unk4 == 0) {
        this->unk0 = b;
        this->unk4 = a;
        return;
    }
    wt->SubtractTimes(a, b, this->unk4, this->unk0, &d, &c);
    this->unk8 = c;
    this->unk4 = a;
    this->unk0 = b;
}
