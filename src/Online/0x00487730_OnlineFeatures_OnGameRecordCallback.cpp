struct GameRecordResponse {
    unsigned char FUN_0041FCE0();
};

struct Half {
    int w[16];
};

struct Blob {
    char pad[4];
    Half lo;
    Half hi;
    int tail;
    void FUN_004230A0(void* response);
};

class OnlineFeatures {
public:
    static void OnGameRecordCallback(void* response, void* owner);
    void QueueGameRecord(void* first, void* second, void* value);
};

// FUNCTION: 0x00487730
void OnlineFeatures::OnGameRecordCallback(void* response, void* owner)
{
    OnlineFeatures* self = (OnlineFeatures*)owner;
    if (response != 0) {
        if (!((GameRecordResponse*)response)->FUN_0041FCE0()) {
            Blob obj;
            obj.FUN_004230A0(response);
            Half first = obj.hi;
            Half second = obj.lo;
            int value = obj.tail;
            self->QueueGameRecord(&first, &second, &value);
        }
    }
}
