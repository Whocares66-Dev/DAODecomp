#pragma once

#include "ECBase/ECString.h"

class LockerUploadRequest
{
  public:
    LockerUploadRequest();
    LockerUploadRequest(const LockerUploadRequest &other);
    LockerUploadRequest &operator=(const LockerUploadRequest &other);
    ~LockerUploadRequest();
    void *buffer;                 // +0x0: upload data in memory, freed by the destructor; StartUpload
                                  // 0x004945C0 hands it to the locker when bufferSize > 0
    int bufferSize;               // +0x4: byte count of buffer
    ECBase::ECString fileName;    // +0x8: "<folder>.xml" (UploadCharacterInfo 0x007B2DF0)
    ECBase::ECString directory;   // +0x24: FindFileAlias("PLAYERS") / "SCREENSHOTS" alias path
    ECBase::ECString description; // +0x40: "Character image", "Character portrait", screenshot text
    int resourceType;             // +0x5C: -1 = take the extension from fileName, else
                                  // Aliases::GetExtensionForType (0x835, 0xCE9, 0xCE7)
    int category;                 // +0x60: formatted into the locker entry's category field
    unsigned char overwrite;      // +0x64: 1 in the constructor; StartUpload reuses the existing entry
    unsigned char isPublic;       // +0x65: 1 in the constructor; picks 0x10001 / 0x10002 for the entry
    unsigned char silent;         // +0x66: UploadCharacterInfo(silent); no failure popup when set
};
