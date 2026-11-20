struct RefCounted {
    int pad0[3];
    int references;
    void FUN_009802B0();
};
struct RefHolder {
    RefCounted* value;
    void Assign(RefCounted** other);
};

// FUNCTION: 0x00920240
void RefHolder::Assign(RefCounted** other) {
    RefCounted* incoming = *other;
    incoming->references++;
    RefCounted* old = value;
    old->references--;
    if (old->references == 0)
        old->FUN_009802B0();
    value = incoming;
}
