// Candidate for 0x006A9600 CCItem::GetReservationCount.

class Core {
public:
    void* first;
    void* last;
};

class CCItem {
public:
    int pad0[0x6F0 / 4];
    Core reservations;
    int GetReservationCount();
};

// FUNCTION: 0x006A9600
int CCItem::GetReservationCount()
{
    unsigned int* p = (unsigned int*)reservations.first;
    if (p == 0)
        return 0;
    return ((int)reservations.last - (int)p) >> 2;
}
