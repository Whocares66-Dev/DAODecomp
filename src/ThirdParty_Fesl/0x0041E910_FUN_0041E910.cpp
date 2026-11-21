struct PlasmaLogger {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Print(const char*);
};
extern PlasmaLogger* DAT_00C1D9E8;
extern const char DAT_00AE1CE8[];
struct ServerInfo {
    int pad0[0x114/4];
    int environment;
    int serviceId;
    void SetFeslEnvironmentOverride(int value);
};
// The adjacent server-info dumper identifies the environment and service-ID fields.
// Sets the FESL environment override, warning when a test environment is selected.
// FUNCTION: 0x0041E910
void ServerInfo::SetFeslEnvironmentOverride(int value) {
    environment = value;
    if (value < 0) { environment = 1; goto resetId; }
    if (value <= 2) { serviceId = 0x45410004;
        if (value != 1) DAT_00C1D9E8->Print(DAT_00AE1CE8); return; }
    environment = 1;
resetId:
    serviceId = 0;
}
