// Candidate for 0x006AE360 CCItem::HasReservation.

class Core {
public:
    template <class T> bool VectorContains(T* value);
};

class CCItem {
public:
    int pad0[0x6EC / 4];
    Core reservations;
    bool HasReservation(unsigned int creatureId);
};

// FUNCTION: 0x006AE360
bool CCItem::HasReservation(unsigned int creatureId)
{
    return reservations.VectorContains<unsigned int>(&creatureId);
}
