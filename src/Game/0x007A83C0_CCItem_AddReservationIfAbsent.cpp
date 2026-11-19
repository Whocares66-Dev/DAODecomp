// Candidate for 0x007A83C0 CCItem::AddReservationIfAbsent.

class Core {
public:
    int VectorIndexOf(unsigned int* value);
    void push_back(unsigned int* value);
};

class CCItem {
public:
    int pad0[0x6EC / 4];
    Core reservations;
    void AddReservationIfAbsent(unsigned int id);
};

// FUNCTION: 0x007A83C0
void CCItem::AddReservationIfAbsent(unsigned int id)
{
    if (reservations.VectorIndexOf(&id) == -1)
        reservations.push_back(&id);
}
