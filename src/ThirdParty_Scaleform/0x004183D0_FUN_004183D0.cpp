struct Node { void* event; Node* next; Node* previous; };
struct WaitQueue { int pad0[6]; Node* head; Node* tail; };
// Removes and returns the first waiter, clearing the tail when the queue becomes empty.
// FUNCTION: 0x004183D0
Node* __fastcall FUN_004183D0(WaitQueue* queue) {
    Node* first = queue->head;
    if (first) {
        Node*& head = queue->head;
        if (head->next) {
            Node* next = first->next;
            head = next;
            next->previous = 0;
            return first;
        }
        queue->head = 0;
        queue->tail = 0;
    }
    return first;
}
