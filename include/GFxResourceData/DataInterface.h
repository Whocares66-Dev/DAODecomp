#pragma once

class GFxResourceData {
public:
    class DataInterface {
    public:
        virtual ~DataInterface() {}

        static void FUN_00AD9060();
        static void FUN_00AD9070();
        static void FUN_00AD9210();
        virtual void FUN_009CED30(void* key);
        virtual void FUN_0095EB50(void* value);
        // Creator-specific input, output and load context share this virtual slot.
        virtual bool vf0C(void*, void*, void*) = 0;
    };

    DataInterface* interfacePtr;
    void* key;
};
