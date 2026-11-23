#pragma once

#include "CCommandController.h"
inline CCommandController::~CCommandController() {}

// Some includers alias the old embedded pool. Refer to the canonical pool
// while preserving the caller's vector name for the handler helpers below.
#pragma push_macro("CommandPool")
#undef CommandPool
#pragma push_macro("vector")
#undef vector
#define vector CommandPoolHeaderVector
#include "CommandPool.h"
#pragma pop_macro("vector")

#include <windows.h>
#include <C2DASource.h>




class CombatAnimTable {
public:
    CombatAnimTable();
    ~CombatAnimTable();
    int pad[0x14];
void Load(unsigned int tableId, void* firstColumns, void* secondColumns, void* thirdColumns);
};

class Commands;
typedef int (Commands::*CSEndHandler)(void*, void*);
class CSCommandHandler;

namespace std {
// VC8 <vector>: CSCommandHandler::pad_0000 is at +0x4, expected +0x0. Keep the matched layout.
template <class T>
class vector {
public:
    vector(unsigned int count);
    bool VectorContains(T* value);
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    void _Tidy() throw();
    void push_back(const T& value);
    struct iterator {
        vector* container;
        T* ptr;
        iterator(vector* c, T* p) : container(c), ptr(p) {}
    };
    iterator insert(iterator where, const unsigned int& value);
    unsigned int size() const { return first == 0 ? 0 : last - first; }
    unsigned int capacity() const { return first == 0 ? 0 : end - first; }
    T* fill_one(T* p, const unsigned int& value) { *p = value; return p + 1; }
    iterator finish() {
        T* where = last;
        if (!(first <= where)) _invalid_parameter_noinfo();
        return iterator(this, where);
    }
    int pad0;
    T* first;
    T* last;
    T* end;
};
template<> inline vector<unsigned int>::~vector() { _Tidy(); }
}

class CSCommandHandler : public CCommandController {
public:
    virtual ~CSCommandHandler();  // slot 0, 0x00745DD0
    virtual void Initialize();  /* override slot 1, not yet matched */
    virtual int Start(void* object, void* command);  // override slot 2, matched, 0x00742DA0
    virtual int End(void* object, void* command, int result, int extra);  // override slot 3, matched, 0x00742190
    CSCommandHandler();
    CSEndHandler GetEndHandler(unsigned int idx);
    int GetMovementMode(void* creature, unsigned int commandType);
    CommandPool pool;  // +0x4 own, 13 files [width from tsv]
    unsigned short nextSequence;  // +0x48 own, 5 files; also: uint16_t nextSequence (structs.csv, 1 files)
    char pad_004A[0x2];  // +0x4A unproven
    int endImmediate;  // +0x4C own, 5 files
    int endResult;  // +0x50 own, 5 files
    CSEndHandler* startHandlers;  // +0x54 own, 4 files; also: CSStartHandler* startHandlers (own, 1 files)
    CSEndHandler* endHandlers;  // +0x58 own, 2 files; also: void** endHandlers (own, 2 files)
    std::vector<unsigned int> movingCommandTypes;  // +0x5C own, 4 files
    CombatAnimTable combatAnimTable;  // +0x6C own, 4 files [width from tsv]
};
#pragma pop_macro("CommandPool")
