typedef struct NGdevcb {
    int pad[5];
    int busy;
} NGdevcb;

void ngYield(void);
int ngOSClockGetTime(void);

int ngDevcbSleepOn(NGdevcb *cb, int timeout)
{
    int deadline;

    if (timeout) {
        deadline = timeout + ngOSClockGetTime();
        while (ngOSClockGetTime() - deadline < 0) {
            if (!cb->busy) {
                return 0;
            }
            ngYield();
        }
        return -68;
    } else {
        while (cb->busy) {
            ngYield();
        }
    }
    return 0;
}

int ngDevcbSleepOnInput(NGdevcb *cb, int timeout)
{
    cb->busy = 1;
    return ngDevcbSleepOn(cb, timeout);
}

int ngDevcbSleepOnOutput(NGdevcb *cb, int timeout)
{
    cb->busy = 2;
    return ngDevcbSleepOn(cb, timeout);
}
