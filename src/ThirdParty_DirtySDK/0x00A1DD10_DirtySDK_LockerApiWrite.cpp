namespace DirtySDK {
struct LockerApi {
    void* http;
    char pad04[0x62e7c - 4];
    int bufferSize;
    int bufferBegin;
    int bufferEnd;
    char pad62e88[0x62ee0 - 0x62e88];
    int state;
};
int ProtoHttpSend(void* http, void* data, int length);
// FUNCTION: 0x00A1DD10
int LockerApiWrite(LockerApi* api, void* data) {
    if (api->state != 5)
        return -1;
    int length = api->bufferSize;
    int available = api->bufferEnd - api->bufferBegin;
    if (available < length)
        length = available;
    int result = ProtoHttpSend(api->http, data, length);
    if (result > 0)
        api->bufferBegin += result;
    return result;
}
}
