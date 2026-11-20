namespace DirtySDK { int NetConnConnect(int, int, int); }
struct NetConnection { void SendError(int, int, int, const char*); };

struct FeslConnection {
    int pad0;
    NetConnection* connection;
    int pad8[2];
    unsigned char connected;

    void Run(int);
};

// FUNCTION: 0x00434D90
void FeslConnection::Run(int)
{
    *(int*)((char*)connection + 0x74) = 1;
    bool success = DirtySDK::NetConnConnect(0, 0, 0) >= 0;
    connected = success;
    if (!success) {
        connected = success;
        connection->SendError(0xffffff37, 2, 5, "");
    }
}
