namespace Fesl { class FeslDate { public: virtual ~FeslDate() {} }; }
typedef struct {
    void* next;
    int pad04[5];
    Fesl::FeslDate date;
    void FUN_0041CEC0(void*, int);
} ListNode;
// Destroys each date in a circular list and frees its node.
// FUNCTION: 0x00438500
void __fastcall FUN_00438500(ListNode* list) {
    ListNode* node = (ListNode*)list->next;
    while (node != list) {
        ListNode* old = node;
        node = (ListNode*)node->next;
        old->date.Fesl::FeslDate::~FeslDate();
        ((ListNode*)((char*)list + 8))->FUN_0041CEC0(old, 0x68);
    }
}
