namespace Core {
class PointerArrayElement {
public:
    virtual ~PointerArrayElement();
};

class PointerArray {
public:
    PointerArrayElement** data;
    int count;
    void DeleteAll();
};
}

// FUNCTION: 0x005C8600
void Core::PointerArray::DeleteAll()
{
    for (unsigned i = 0; i < (unsigned)count; ++i) {
        delete data[i];
        data[i] = 0;
    }
}
