// Candidate for 0x0043B340 FUN_0043B340. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Element of a list node: 0x78 bytes, destroyed through FUN_00438FB0 (ecx = the element).
struct FeslValue {
    int pad[0x1e];
    void FUN_00438FB0();
};

struct FeslNode;
struct FeslIter { FeslNode* _Ptr; };
struct FeslNode {
    FeslNode* _Next;   // +0
    FeslNode* _Prev;   // +4
    FeslValue _Myval;  // +8
};

// The list's allocator sits at +8 of the list; it frees a node with (node, 0x80).
// Thiscall: ecx = the allocator, two stack arguments, ret 8.
struct FeslAlloc {
    void FUN_0041CEC0(void* p, int unused);
};

struct FeslList {
    FeslNode* _Myhead;  // +0
    unsigned _Mysize;   // +4
    FeslAlloc _Alval;   // +8
    FeslIter erase(FeslIter first, FeslIter last);
};

// FUNCTION: 0x0043B340
FeslIter FeslList::erase(FeslIter first, FeslIter last) {
    while (first._Ptr != last._Ptr) {
        FeslNode* next = first._Ptr->_Next;
        FeslNode* p = next->_Prev;
        p->_Prev->_Next = p->_Next;
        p->_Next->_Prev = p->_Prev;
        p->_Myval.FUN_00438FB0();
        _Alval.FUN_0041CEC0(p, 0x80);
        first._Ptr = next;
    }
    return last;
}
