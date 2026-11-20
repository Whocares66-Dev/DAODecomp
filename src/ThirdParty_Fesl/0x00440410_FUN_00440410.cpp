namespace Fesl {
struct FeslDate {
    void FeslDate_Constructor_or_Destructor();
    FeslDate* next;
    FeslDate* prev;
};
}
struct FeslContainer {
    int pad[33];
    Fesl::FeslDate date;
    void Init();
};
// FUNCTION: 0x00440410
void FeslContainer::Init() {
    Fesl::FeslDate* p = &date;
    p->FeslDate_Constructor_or_Destructor();
    p->next = p;
    p->prev = p;
}
