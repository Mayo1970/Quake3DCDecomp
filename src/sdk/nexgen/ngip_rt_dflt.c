typedef struct {
    char pad0[24];
    int (*cntl)(int, int, void *);
} NGcntlsw;

extern NGcntlsw ngProto_IP;

int ngRouteDefault(int value)
{
    int err;
    err = ngProto_IP.cntl(1, 1028, &value);
    return err;
}
