struct FUN_0090EEE0_Object {
    int unk00;
    int Process(int count);
};

int __stdcall FUN_0090E7B0(int* value);

// FUNCTION: 0x0090EEE0
int FUN_0090EEE0_Object::Process(int count)
{
    int remaining = count;
    count = this->unk00 + 0xC;
    int result;
    do {
        result = FUN_0090E7B0(&count);
        --remaining;
        if (result == 0)
            return 0;
    } while (remaining >= 0);
    return result;
}
