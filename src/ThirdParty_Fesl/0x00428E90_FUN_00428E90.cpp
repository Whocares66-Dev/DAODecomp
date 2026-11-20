struct JoinTarget {
    void FUN_00424690(const char*, const char*);
};

// Sends the JOIN token corresponding to a status value.
// FUNCTION: 0x00428E90
void __stdcall FUN_00428E90(JoinTarget* object, int status)
{
    switch (status) {
    case 0: object->FUN_00424690("JOIN", "O"); break;
    case 1: object->FUN_00424690("JOIN", "W"); break;
    case 2: object->FUN_00424690("JOIN", "C"); break;
    }
}
