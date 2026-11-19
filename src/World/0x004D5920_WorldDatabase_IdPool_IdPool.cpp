namespace WorldDatabase {
class IdPool {
public:
    unsigned int first;
    unsigned int last;
    unsigned int lastGiven;
    unsigned char wrapped;

    IdPool(unsigned int first, unsigned int last);
};
}

// FUNCTION: 0x004D5920
WorldDatabase::IdPool::IdPool(unsigned int first, unsigned int last)
{
    if (first == 0) {
        first = 1;
    }
    this->first = first;
    this->last = last;
    this->lastGiven = first - 1;
    this->wrapped = 0;
}
