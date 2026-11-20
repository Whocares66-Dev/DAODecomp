namespace DirtySDK {
int ProtoHttpRecv(int proto, void* buffer, int minlen, int maxlen);
}
struct LockerState {
    int unk0;
    int pad4[(0x62e7c - 4) / 4];
    int maxRead;
    int pad80[2];
    int readPos;
    int writePos;
    int pad90[(0x62ee0 - 0x62e90) / 4];
    int state;
};
// FUNCTION: 0x00A1DBD0
int LockerApiRead(LockerState* locker, void* buffer) {
    if (locker->state != 4) return -1;
    int available = locker->writePos - locker->readPos;
    int limit = locker->maxRead;
    if (available < limit) limit = available;
    int result = DirtySDK::ProtoHttpRecv(locker->unk0, buffer, limit, limit);
    if (result > 0) locker->readPos += result;
    return result;
}
