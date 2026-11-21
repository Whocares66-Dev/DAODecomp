struct FeslRecord {
    int data[34];
};

struct FeslAllocator {
    void FUN_0041CEC0(void* storage, int bytes);
};

FeslRecord* FUN_0043CBE0(FeslRecord* first, FeslRecord* last, FeslRecord* dest);
FeslRecord** FUN_0043CB70(FeslRecord** out, FeslRecord* first, FeslRecord* last,
                          FeslRecord* dest, FeslRecord* tag);

namespace eastl {
    template<class T, class Allocator>
    struct vector {
        T* first;
        T* last;
        T* capacityEnd;
        Allocator allocator;

        T* FUN_0043F290(unsigned count, T* first, T* last);
        void FUN_0043B2C0(T* first, T* last);
        vector& FUN_0043FD80(const vector& other);
    };
}

typedef eastl::vector<FeslRecord, FeslAllocator> RecordVector;

// Copy-assigns the records, reusing the existing allocation when they fit.
// FUNCTION: 0x0043FD80
template<> RecordVector& RecordVector::FUN_0043FD80(const RecordVector& other)
{
    if (&other != this) {
        unsigned count = other.last - other.first;
        if (count > static_cast<unsigned>(capacityEnd - first)) {
            FeslRecord* storage = FUN_0043F290(count, other.first, other.last);
            FUN_0043B2C0(first, last);
            if (first) {
                allocator.FUN_0041CEC0(first, (capacityEnd - first) * sizeof(FeslRecord));
            }
            first = storage;
            capacityEnd = storage + count;
        } else if (count > static_cast<unsigned>(last - first)) {
            FUN_0043CBE0(other.first, other.first + (last - first), first);
            FeslRecord* dest = last;
            FeslRecord* volatile sourceEnd = other.last;
            FeslRecord* remainder = other.first + (dest - first);
            FUN_0043CB70(const_cast<FeslRecord**>(&sourceEnd), remainder, sourceEnd, dest, sourceEnd);
        } else {
            FeslRecord* newEnd = FUN_0043CBE0(other.first, other.last, first);
            FUN_0043B2C0(newEnd, last);
        }
        last = first + count;
    }
    return *this;
}
