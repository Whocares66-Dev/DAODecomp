struct GLock {
    char dummy[4];
    void Lock();
    void Unlock();
};

void __fastcall FUN_009DCFB0(void* param_1);

struct Node {
    Node* prev;
    Node* next;
    char pad8[7];
    unsigned char flags;
};

struct Holder {
    char pad0[0x14];
    bool enabled;
    bool flag15;
    bool flag16;
    char pad17;
    int unk18;
    int counter;
    char pad20[0x764 - 0x20];
    char sub764[0x8fc - 0x764];
    Node listHead;
    char pad90c[0x9fc - 0x90c];
    GLock lock;
};

// Decrements a countdown under the lock; when it hits zero, clears bit 7 of every list node and refreshes.
// FUNCTION: 0x00972910
void __fastcall FUN_00972910(Holder* self)
{
    self->lock.Lock();
    if (self->enabled) {
        if (--self->counter == 0) {
            self->counter = self->unk18;
            for (Node* n = self->listHead.next; n != &self->listHead; n = n->next)
                n->flags &= 0x7f;
            FUN_009DCFB0(self->sub764);
        }
    }
    self->flag15 = true;
    self->flag16 = true;
    self->lock.Unlock();
}
