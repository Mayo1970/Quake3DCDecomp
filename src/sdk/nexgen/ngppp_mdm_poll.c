/* NexGen modem chat script: sends a string, polls for the expected one, then sends any reply. */
typedef struct NGchatent {
    char *send;
    char *expect;
    char *reply;
    int next;
    int result;
    int timeout;
} NGchatent;

typedef struct NGchat {
    void *dev;
    NGchatent *script;
    int state;
    int err;
    NGchatent *cur;
    char buf[16];
    int len;
    unsigned long deadline;
} NGchat;

char nexgenModemCrLf[2] = {'\r', '\n'};
extern volatile unsigned long ngOS_clock_freq;
unsigned long strlen(const char *);
void *memmove(void *, const void *, unsigned long);
unsigned long ngOSClockGetTime(void);
int ngDevioRead(void *a, void *b, int c, int d);
int ngDevioWrite(void *a, void *b, int c, int d);

static int NG_ModemMatch(char *s, char *pat)
{
    for (;;) {
        if (*pat == 0) {
            return 1;
        }
        if (*s == 0) {
            return 2;
        }
        if (*s++ != *pat++) {
            return 0;
        }
    }
}

static int NG_ModemSendLine(void *dev, char *s)
{
    int err;

    err = ngDevioWrite(dev, s, strlen(s), 0);
    if (err >= 0) {
        err = ngDevioWrite(dev, nexgenModemCrLf, 2, 0);
    }
    return err;
}

int ngModemInit(NGchat *cs, void *dev, NGchatent *script)
{
    cs->dev = dev;
    cs->script = script;
    cs->state = -1;
    cs->len = 0;
    cs->err = 0;
    return 0;
}

int ngModemPoll(NGchat *cs)
{
    NGchatent *e;
    int err;
    int m;
    int fresh;

    if (cs->state == -2) {
        return cs->err;
    }
    if (cs->state == -1) {
        cs->state = 0;
        fresh = 1;
    } else {
        fresh = 0;
    }
    while (1) {
        /* The if (0.0f) and if (0) blocks below are inferred: they keep fresh in its register
           across the ngOSClockGetTime call. */
        if (fresh) {
            cs->cur = &cs->script[cs->state];
            if (!cs->cur->send && !cs->cur->expect) {
                goto done;
            } else {
                if (cs->cur->send) {
                    err = NG_ModemSendLine(cs->dev, cs->cur->send);
                    if (err < 0) {
                        goto fail;
                    }
                }
                if (!cs->cur->expect) {
                    if (cs->cur->next < 0) {
                        goto done;
                    }
                    cs->state = cs->cur->next;
                    continue;
                }
                cs->len = fresh = 0;
                if (0.0f) {
                    goto fail;
                }
                cs->deadline = ngOSClockGetTime() + cs->cur->timeout * ngOS_clock_freq;
                if (0) {
                    cs->err = fresh;
                }
            }
        }
        err = ngDevioRead(cs->dev, cs->buf + cs->len, 15 - cs->len, 1);
        if (err == -6) {
            if ((long)(cs->deadline - ngOSClockGetTime()) >= 0) {
                return -6;
            }
            err = -68;
            goto fail;
        }
        if (err < 0) {
            goto fail;
        }
        cs->len += err;
        cs->buf[cs->len] = 0;
        while (cs->len) {
            e = cs->cur;
            m = 0;
            do {
                err = NG_ModemMatch(cs->buf, e->expect);
                if (err) {
                    m = err;
                }
                if (m == 1) {
                    break;
                } else {
                    e++;
                }
            } while (!e->send && e->expect);
            if (m == 1) {
                cs->cur = e;
                break;
            }
            if (m == 2 && cs->len < 16) {
                break;
            }
            cs->len--;
            if (cs->len > 0) {
                memmove(cs->buf, cs->buf + 1, cs->len);
                cs->buf[cs->len] = 0;
            }
        }
        if (m != 1) {
            return -6;
        }
        if (cs->cur->reply) {
            err = NG_ModemSendLine(cs->dev, cs->cur->reply);
            if (err < 0) {
                goto fail;
            }
        }
        if (cs->cur->next < 0) {
done:
            err = cs->cur->result;
            goto fail;
        }
        cs->state = cs->cur->next;
        fresh = 1;
    }
fail:
    cs->state = -2;
    cs->err = err;
    return err;
}
