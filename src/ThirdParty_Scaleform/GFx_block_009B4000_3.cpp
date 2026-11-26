
struct Control { const char* text; int unk4; int unk8; int refs; void FUN_009802B0(); };
struct Owner { Control* control; void FUN_009807E0(const char* text); };
struct Source { void FUN_00983980(Control** out, Control* value, int flags); };
struct GASStringObject { int pad0[12]; Owner owner; void vfunction2(Control* value, Source* source); };
// Converts a string, assigns it to the object, and releases the temporary reference.

template<class T> struct GArrayDataBase {
    T* data;
    int size;
    void Resize(unsigned int);
};
typedef struct {
    char pad0[0x34];
    GArrayDataBase<int> array;
} ArrayStorage;
// Inserts zero-initialized entries into the array at the requested position.

// best attempt, score 4 (0 = match), GPT-6 Luna (Codex): 0 bytes differ; only reference-name check remains for 0x00934A90: declaring it as FUN_009B6DE0::FUN_00934A90 produces WRONG because address library reports the target name as blank. The helper is invoked with this=the array object and one size argument; likely unnamed member, but no truthful class name is available. 0x009802B0 reference resolves correctly as RefObj::FUN_009802B0.
struct RefObj { int pad[3]; int refs; void FUN_009802B0(); };
struct FUN_009B6DE0 {
    RefObj** data;
    unsigned size;
    void FUN_00934A90(unsigned);
    void Set(RefObj**);
};

struct GASValue;
struct GASEnvironment;
struct Entry;

class GMemory {
public:
    static void __stdcall Free(void* ptr) throw();
};

struct Collection {
    Entry* data;
    unsigned size;
    unsigned capacity;
    void FUN_009B6690(unsigned size) throw();

    ~Collection() throw() {
        FUN_009B6690(0);
        if (data)
            GMemory::Free(data);
    }
};

struct Context {
    void* unk0;
    void** unk4;
    GASEnvironment* unk8;
    int unkC;
    Collection fields;

    int FUN_009B7880(GASValue*, GASValue*) throw();
    __forceinline bool Less(GASValue* x, GASValue* y) { return FUN_009B7880(x, y) < 0; }
};

struct Array {
    GASValue** data;
    unsigned size;
};

static __forceinline void Swap(GASValue*& a, GASValue*& b) {
    GASValue* temp = a;
    a = b;
    b = temp;
}

// Sorts the array by the supplied fields, using insertion sort for small partitions.

// From src/ThirdParty_Scaleform/0x009B4280_FUN_009B4280.cpp
// FUNCTION: 0x009B4280
void GASStringObject::vfunction2(Control* value, Source* source) {
 source->FUN_00983980(&value, value, -1);
 owner.FUN_009807E0(value->text);
Control* current=value; int* p=&current->refs; --current->refs; if (*p == 0) current->FUN_009802B0();
}

// From src/ThirdParty_Scaleform/0x009B69D0_FUN_009B69D0.cpp
// FUNCTION: 0x009B69D0
void __fastcall FUN_009B69D0(ArrayStorage* self, void*, int index, int count) {
    int oldSize = self->array.size;
    GArrayDataBase<int>* a = &self->array;
    a->Resize(oldSize + count);
    if (oldSize) {
        for (int i = self->array.size - 1; i >= index + count; --i)
            a->data[i] = a->data[i - count];
    }
    for (int i = 0; i < count; ++i)
        a->data[index + i] = 0;
}

// From src/ThirdParty_Scaleform/0x009B6DE0_FUN_009B6DE0.cpp
// FUNCTION: 0x009B6DE0
void FUN_009B6DE0::Set(RefObj** value) {
    unsigned newSize = size + 1;
    FUN_00934A90(newSize);
    RefObj** slot = data + newSize - 1;
    RefObj* incoming = *value;
    ++incoming->refs;
    RefObj* old = *slot;
    if (--old->refs == 0) old->FUN_009802B0();
    *slot = incoming;
}

// From src/ThirdParty_Scaleform/0x009B7C30_FUN_009B7C30.cpp
// FUNCTION: 0x009B7C30
void FUN_009B7C30(Array* a, Context context, int end) {
    if (!end)
        end = a->size;
    if (end < 2)
        return;

    int stack[80];
    int* top = stack;
    int lo = 0;
    int left;
    for (;;) {
        left = lo;
        if (end - lo > 9) {
            int mid = (end - lo) / 2 + lo;
            Swap(a->data[left++], a->data[mid]);

            int right = end - 1;
            if (context.Less(a->data[right], a->data[left]))
                Swap(a->data[right], a->data[left]);
            if (context.Less(a->data[lo], a->data[left]))
                Swap(a->data[lo], a->data[left]);
            if (context.Less(a->data[right], a->data[lo]))
                Swap(a->data[right], a->data[lo]);

            for (;;) {
                do { ++left; } while (context.Less(a->data[left], a->data[lo]));
                do { --right; } while (context.Less(a->data[lo], a->data[right]));
                if (left > right)
                    break;
                Swap(a->data[left], a->data[right]);
            }
            Swap(a->data[lo], a->data[right]);

            if (right - lo > end - left) {
                top[0] = lo;
                top[1] = right;
                lo = left;
            } else {
                top[0] = left;
                top[1] = end;
                end = right;
            }
            top += 2;
            continue;
        }

        ++left;
        int j = lo;
        while (left < end) {
            while (context.Less(a->data[j + 1], a->data[j])) {
                Swap(a->data[j + 1], a->data[j]);
                if (j == lo)
                    break;
                --j;
            }
            j = left;
            ++left;
        }

        if (top <= stack)
            break;
        top -= 2;
        lo = top[0];
        end = top[1];
    }
}
