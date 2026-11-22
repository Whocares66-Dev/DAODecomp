#pragma once
#include <string.h>

namespace std {
struct string {
    int pad0;
    int bufOrPtr[4];
    unsigned int size, cap;
    const char* c_str() const {
        return cap >= 16 ? *(const char**)&bufOrPtr[0] : (const char*)&bufOrPtr[0];
    }
    ~string() {
        if (cap >= 16) operator delete(*(void**)&bufOrPtr[0]);
        cap = 15; size = 0; *(char*)&bufOrPtr[0] = 0;
    }
};
class wstring {
public:
    int pad0[5];
    unsigned int length, cap;
    wstring(const wchar_t*);
    ~wstring();
    string FUN_004C3AE0();
};
struct _TreeIter { void* container; void* node; };
template<class T> struct _Tree {
    struct Node { Node *left, *parent, *right; char pad[9]; char nil; };
    int pad0; Node* head; unsigned size; int unk;
    Node* _Buynode();
    __forceinline _Tree() {
        head = _Buynode(); head->nil = 1;
        head->parent = head; head->left = head; head->right = head; size = 0;
    }
    _TreeIter erase(_TreeIter first, _TreeIter last);
    ~_Tree() {
        _TreeIter first = {this, head->left};
        _TreeIter last = {this, head};
        erase(first, last);
        delete head;
        head = 0; size = 0;
    }
};
template<class K,class V> struct map : _Tree<int> {
    V& operator[](const K&);
};
}
namespace Core {
template<class K,class V> struct Map {
    std::map<K,V> map;
    V defaultValue;
    __forceinline Map() : defaultValue(0) {}
    V* MapFindValue(const K* key);
    V& operator[](const K* key);
    __forceinline V& operator[](const K& key) { return map[key]; }
};
}
typedef void (*FSCommandFn)();
class GuiCommands {
public:
    Core::Map<unsigned int, void*> fsCommands;
    Core::Map<unsigned int, void*> externalInterfaceCommands;
    static void RegisterDragonAgeCommands(GuiCommands* commandTable);
    GuiCommands();
    ~GuiCommands();
    void DispatchFSCommand(void* id, char* name, int arg);
    void DispatchExternalInterface(int value, char* name, int a3, int a4);
    void RegisterFSCommand(volatile unsigned int id, void* handler);
    void RegisterExternalInterface(std::wstring* name, FSCommandFn handler);
};
