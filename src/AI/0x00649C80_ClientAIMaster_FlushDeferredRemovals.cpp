extern "C" void __cdecl _invalid_parameter_noinfo();

class Core {
public:
    template<class T> void ListRemoveValue(T* value);
};

namespace std {
template<class T> struct vector {
    int unk0;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline unsigned Size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }

    __forceinline T& CheckedElement(unsigned i) {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }

    __forceinline T& operator[](unsigned i) {
        if (i < size())
            return CheckedElement(i);
        return s_default;
    }

    void Clear(bool freeMemory);
};
}

class ClientAIMaster : public Core {
public:
    int pad0[7];
    ECBase::ECDynArray<unsigned> deferredRemovals;
    void FlushDeferredRemovals();
};

// FUNCTION: 0x00649C80
void ClientAIMaster::FlushDeferredRemovals() {
    for (unsigned i = 0; i < deferredRemovals.Size(); ++i) {
        ListRemoveValue(&deferredRemovals[i]);
    }
    deferredRemovals.Clear(false);
}
