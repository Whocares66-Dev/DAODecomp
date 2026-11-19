namespace std {
template<class T> struct list {
    void* front();
};
}

class ConjureList {
public:
    int pad0[3];                      // 0x00 - 0x0B
    std::list<unsigned int> list;     // 0x0C
};

class CCCreature {
public:
    int pad0[0x2DC / 4];              // 0x000 - 0x2DB
    ConjureList* conjure;             // 0x2DC
    unsigned int ForScript_IsConjuring();
};

// FUNCTION: 0x0073C7B0
unsigned int CCCreature::ForScript_IsConjuring()
{
    unsigned int* node = (unsigned int*)conjure->list.front();
    if (*node != 0) {
        return *(unsigned int*)*node;
    }
    return 0;
}
