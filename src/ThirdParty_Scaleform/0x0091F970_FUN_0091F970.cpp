struct RefCounted { int pad[3]; volatile int refs; void FUN_009802B0(); };
struct Holder { RefCounted* value; void FUN_0091F970(RefCounted* value); };
// FUNCTION: 0x0091F970
void Holder::FUN_0091F970(RefCounted* value)
{
    ++value->refs;
    RefCounted* old = this->value;
    if (--old->refs != 0)
        goto done;
    old->FUN_009802B0();
done:
    this->value = value;
}
