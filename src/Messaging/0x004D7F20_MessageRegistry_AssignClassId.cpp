// Candidate for 0x004D7F20 MessageRegistry::AssignClassId.

class MessageRegistry {
public:
    char pad0[0x10];
    int nextClassId;
    void AssignClassId(int* classId);
};

// FUNCTION: 0x004D7F20
void MessageRegistry::AssignClassId(int* classId)
{
    if (*classId == -1) {
        *classId = nextClassId;
        nextClassId = nextClassId + 1;
    }
}
