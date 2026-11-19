namespace std {
template<class T> class list {
public:
    void remove(const T* value);
};
}

class Core {
public:
    int pad0[2];
    int unk8;
    template<class T> void ListRemoveValue(T* value);
};

// FUNCTION: 0x00745230
template<class T> void Core::ListRemoveValue(T* value)
{
    if (unk8 != 0) {
        ((std::list<T>*)this)->remove(value);
    }
}

template void Core::ListRemoveValue<unsigned int>(unsigned int* value);
