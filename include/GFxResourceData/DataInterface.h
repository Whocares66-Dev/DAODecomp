#pragma once

class GFxResource;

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
        virtual bool vf0C(GFxResource**, GFxResource**, void*) = 0;
    };
};
