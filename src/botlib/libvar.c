/* l_libvar.c */
#define strcpy _builtin_strcpy

typedef struct libvar_s {
    char *name;
    char *string;
    int flags;
    int modified;
    float value;
    struct libvar_s *next;
} libvar_t;

extern libvar_t *libvarlist;

unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
void *memset(void *d, int c, unsigned long n);
int Q_stricmp(const char *s1, const char *s2);
void *GetMemory(unsigned long size);
void FreeMemory(void *ptr);

float LibVarStringValue(char *string)
{
    int dotfound = 0;
    float value = 0;

    while (*string) {
        if (*string < '0' || *string > '9') {
            if (dotfound || *string != '.') {
                return 0;
            } else {
                dotfound = 10;
                string++;
            }
        }
        if (dotfound) {
            value = value + (float) (*string - '0') / (float) dotfound;
            dotfound *= 10;
        } else {
            value = value * 10.0 + (float) (*string - '0');
        }
        string++;
    }
    return value;
}

libvar_t *LibVarAlloc(char *var_name)
{
    libvar_t *v;

    v = (libvar_t *) GetMemory(sizeof(libvar_t) + strlen(var_name) + 1);
    memset(v, 0, sizeof(libvar_t));
    v->name = (char *) v + sizeof(libvar_t);
    strcpy(v->name, var_name);

    v->next = libvarlist;
    libvarlist = v;
    return v;
}

void LibVarDeAlloc(libvar_t *v)
{
    if (v->string) FreeMemory(v->string);
    FreeMemory(v);
}

void LibVarDeAllocAll(void)
{
    libvar_t *v;

    for (v = libvarlist; v; v = libvarlist) {
        libvarlist = libvarlist->next;
        LibVarDeAlloc(v);
    }
    libvarlist = (void *)0;
}

libvar_t *LibVarGet(char *var_name)
{
    libvar_t *v;

    for (v = libvarlist; v; v = v->next) {
        if (!Q_stricmp(v->name, var_name)) {
            return v;
        }
    }
    return (void *)0;
}

char *LibVarGetString(char *var_name)
{
    libvar_t *v;

    v = LibVarGet(var_name);
    if (v) {
        return v->string;
    } else {
        return "";
    }
}

float LibVarGetValue(char *var_name)
{
    libvar_t *v;

    v = LibVarGet(var_name);
    if (v) {
        return v->value;
    } else {
        return 0;
    }
}

libvar_t *LibVar(char *var_name, char *value)
{
    libvar_t *v;
    v = LibVarGet(var_name);
    if (v) return v;

    v = LibVarAlloc(var_name);

    v->string = (char *) GetMemory(strlen(value) + 1);
    strcpy(v->string, value);

    v->value = LibVarStringValue(v->string);

    v->modified = 1;

    return v;
}

char *LibVarString(char *var_name, char *value)
{
    libvar_t *v;

    v = LibVar(var_name, value);
    return v->string;
}

float LibVarValue(char *var_name, char *value)
{
    libvar_t *v;

    v = LibVar(var_name, value);
    return v->value;
}

void LibVarSet(char *var_name, char *value)
{
    libvar_t *v;

    v = LibVarGet(var_name);
    if (v) {
        FreeMemory(v->string);
    } else {
        v = LibVarAlloc(var_name);
    }

    v->string = (char *) GetMemory(strlen(value) + 1);
    strcpy(v->string, value);

    v->value = LibVarStringValue(v->string);

    v->modified = 1;
}

int LibVarChanged(char *var_name)
{
    libvar_t *v;

    v = LibVarGet(var_name);
    if (v) {
        return v->modified;
    } else {
        return 0;
    }
}

void LibVarSetNotModified(char *var_name)
{
    libvar_t *v;

    v = LibVarGet(var_name);
    if (v) {
        v->modified = 0;
    }
}
