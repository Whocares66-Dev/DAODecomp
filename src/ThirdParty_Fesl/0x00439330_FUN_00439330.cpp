namespace Fesl {
struct FeslDate {
    ~FeslDate();
    FeslDate* next;
    FeslDate* prev;
};
}

struct FeslContainer {
    int pad[32];
    Fesl::FeslDate date;
    void Init();
};

// FUNCTION: 0x00439330
void FeslContainer::Init() {
    Fesl::FeslDate* p = &date;
    p->~FeslDate();
    p->next = p;
    p->prev = p;
}
