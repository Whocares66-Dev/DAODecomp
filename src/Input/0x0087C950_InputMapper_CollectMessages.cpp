// InputModes publishes a different reconstruction of the standard types.
#define std InputModesStd
#include "InputModes.h"  // verified class header (tools/adopt.py)
#undef std
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class A, class B> struct pair {
    pair();
    A first;
    B second;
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

namespace Messages {
    class Message;
    Message* FromBindingText(const std::wstring& text);
}

namespace InputMapper {
class Mapper {
public:
    void CollectMessages(ECBase::ECList<unsigned>* entries, std::vector<unsigned>* out);
    void* receiver;
    std::vector<Entry> texts;
};
}

// Preserve the original character-buffer stack protection with the opaque string header.
inline void* operator new(unsigned, void* storage) { return storage; }
struct BindingText {
    wchar_t storage[14];
    __forceinline BindingText(const std::wstring& source) {
        new (storage) std::wstring(source);
    }
    __forceinline ~BindingText() { value().~wstring(); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage); }
};

// FUNCTION: 0x0087C950
void InputMapper::Mapper::CollectMessages(ECBase::ECList<unsigned>* entries, std::vector<unsigned>* out)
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
        BindingText text(entry.text);
        if (static_cast<InputModes*>(InputModes::Get())->AllowsText(reinterpret_cast<const InputModesStd::wstring&>(text.value()))) {
            unsigned message = reinterpret_cast<unsigned>(Messages::FromBindingText(text.value()));
            if (message == 0) break;
            out->push_back(message);
        }
        entries->GetNext_0xC(&position);
    }
}
