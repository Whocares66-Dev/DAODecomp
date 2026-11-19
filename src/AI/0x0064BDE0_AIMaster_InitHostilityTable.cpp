#include <new>

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void push_back(const T& value);
    int pad[4];
};
}

void* operator_new(unsigned int size);

class HostilityRow {
public:
    HostilityRow() throw();
    void* first;
    int pad;
};

class AIMaster {
public:
    void* InitHostilityTable();
    std::vector<void*>* hostilityTable;
};

// FUNCTION: 0x0064BDE0
void* AIMaster::InitHostilityTable()
{
    hostilityTable = new std::vector<void*>(0);
    HostilityRow* row = new HostilityRow();
    row->first = 0;
    hostilityTable->push_back(row);
    return this;
}
