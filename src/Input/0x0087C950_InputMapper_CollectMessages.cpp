#include <intrin.h>

#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
};

struct wstring {
    wstring(const wstring& source);
    ~wstring();
    int proxy;
    union {
        wchar_t buffer[8];
        wchar_t* ptr;
    } storage;
    unsigned size;
    unsigned capacity;
};

template<class T> struct list {
    struct _Node {
        _Node* next;
        _Node* previous;
        T value;
    };
    struct iterator {
        list* owner;
        _Node* current;
    };
    void* proxy;
    _Node* head;
    unsigned count;
};

template<class T> struct vector {
    struct iterator {
        vector* owner;
        T* ptr;
    };
    iterator insert(iterator where, const T& value);

    __forceinline void push_back(const T& value) {
        if (size() < capacity()) {
            T* dst = last;
            *dst = value;
            last = dst + 1;
        } else {
            iterator where;
            where.owner = this;
            where.ptr = last;
            if (first > where.ptr) _invalid_parameter_noinfo();
            insert(where, value);
        }
    }

    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline unsigned capacity() const { return first == 0 ? 0 : end - first; }
    __forceinline T& checked(unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
    __forceinline T& at(const unsigned& i) {
        unsigned index = i;
        if (first && index < size()) return checked(index);
        return s_default;
    }

    static T s_default;
    int proxy;
    T* first;
    T* last;
    T* end;
};
}

namespace ECBase {
template<class T> struct ECList : std::list<T> {
    typedef std::pair<typename std::list<T>::iterator, bool> Position;
    T& ListFrontOrDefault(Position* position);
    T& GetNext_0xC(Position* position);
    T defaultValue;
};
}

struct InputModes {
    static InputModes* Get();
    bool AllowsText(const std::wstring& text);
};

namespace Messages {
    class Message;
    Message* FromBindingText(const std::wstring& text);
}

class InputMapper {
public:
    struct KeyWord {
        unsigned word;
        unsigned state;
    };
    struct Entry : KeyWord {
        std::wstring text;
        bool ignoreModifiers;
    };

    void CollectMessages(ECBase::ECList<unsigned>* entries, std::vector<unsigned>* out);
    void* receiver;
    std::vector<Entry> texts;
};

// FUNCTION: 0x0087C950
void InputMapper::CollectMessages(ECBase::ECList<unsigned>* entries, std::vector<unsigned>* out)
{
    struct Iterator {
        ECBase::ECList<unsigned>::Position position;

        __forceinline unsigned& Get(bool valid, ECBase::ECList<unsigned>* list) {
            _ReadWriteBarrier();
            if (valid) {
                typedef std::list<unsigned> List;
                List* owner = static_cast<List* volatile&>(position.first.owner);
                if (!owner) _invalid_parameter_noinfo();
                List::_Node* current = static_cast<List::_Node* volatile&>(position.first.current);
                if (current == owner->head) _invalid_parameter_noinfo();
                return current->value;
            }
            return list->defaultValue;
        }
    } it;

    ECBase::ECList<unsigned>::Position& position = it.position;
    entries->ListFrontOrDefault(&position);
    while (bool valid = position.second) {
        Entry& entry = texts.at(it.Get(valid, entries));
        std::wstring text(entry.text);
        if (InputModes::Get()->AllowsText(text)) {
            unsigned message = reinterpret_cast<unsigned>(Messages::FromBindingText(text));
            if (message == 0) break;
            out->push_back(message);
        }
        entries->GetNext_0xC(&position);
    }
}
