struct FeslList;
void __fastcall FUN_00420D60(FeslList* list);

// Tail-call thunk forwarding to FUN_00420D60 (clears a FESL singly-linked list).
// FUNCTION: 0x00425620
void __fastcall FUN_00425620(FeslList* list) {
    FUN_00420D60(list);
}
