// Candidate for 0x004E2AC0 OnlineFeatures::QueueLockerUpload.

class LockerUploadRequest {
public:
    LockerUploadRequest(const LockerUploadRequest& other);
    ~LockerUploadRequest();
private:
    int pad0[26];
};

class LockerManager {
public:
    unsigned char QueueUpload(LockerUploadRequest req);
};

class OnlineFeatures {
public:
    int QueueLockerUpload(LockerUploadRequest req);
private:
    char pad0[0xDE];
    unsigned char unkDE;
    char pad1[0x6D18 - 0xDF];
    LockerManager* lockerManager;
};

// FUNCTION: 0x004E2AC0
int OnlineFeatures::QueueLockerUpload(LockerUploadRequest req)
{
    if (unkDE != 0 && lockerManager != 0) {
        return lockerManager->QueueUpload(req);
    }
    return -1;
}
