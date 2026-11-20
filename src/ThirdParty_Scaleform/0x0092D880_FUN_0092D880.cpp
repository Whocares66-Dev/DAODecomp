struct Pair { float x, y; };
struct Buffer {
    Pair* data;
    int count;
    void FUN_0096F340(int count);
    void FUN_0092D880(const Pair& value);
};

// FUNCTION: 0x0092D880
void Buffer::FUN_0092D880(const Pair& value) {
    int next = count + 1;
    FUN_0096F340(next);
    Pair* slot = data + next - 1;
    float y = value.y;
    slot->x = value.x;
    slot->y = y;
}