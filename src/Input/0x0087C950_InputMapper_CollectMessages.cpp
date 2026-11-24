#include "InputModes.h"
#include "ECBase/ECDynArray.h"
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
#include "InputMapper/Entry.h"  // verified class header (tools/adopt.py)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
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
    Message* FromBindingText(const ECBase::ECString& text);
}

namespace InputMapper {
class Mapper {
public:
    void CollectMessages(ECBase::ECList<unsigned>* entries, std::vector<unsigned>* out);
    void* receiver;
    ECBase::ECDynArray<Entry> texts;
};
}

// The cursor pair's default constructor is out of line in the exe (0x005389F0).
template<> std::pair<std::list<unsigned>::iterator, bool>::pair();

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
        Entry& entry = *texts.GetOrDefault(it.Get(valid, entries));
        ECBase::ECString text(entry.text);
        if (static_cast<InputModes*>(InputModes::Get())->AllowsText(text)) {
            unsigned message = reinterpret_cast<unsigned>(Messages::FromBindingText(text));
            if (message == 0) break;
            out->push_back(message);
        }
        entries->GetNext_0xC(&position);
    }
}
