/* tr_image.c; the DC image and skin code: image files load as PVR textures, and images built in memory
   upload as RGBA. */
#ifdef __GNUC__
/* Host build only: the original object contains variables this file never uses, so they stay defined. */
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif
#define NULL ((void *)0)

#define MAX_QPATH 64
#define MAX_DRAWIMAGES 2048
#define MAX_SKINS 1024
#define FILE_HASH_SIZE 1024
#define FOG_TABLE_SIZE 256
#define MAX_TOKEN_CHARS 1024
#define DLIGHT_SIZE 16
#define DEFAULT_SIZE 16
#define FOG_S 256
#define FOG_T 32
#define GL_TEXTURE_2D 0x0DE1
#define GL_TEXTURE_WRAP_S 0x2802
#define GL_TEXTURE_WRAP_T 0x2803
#define GL_CLAMP 0x2900
#define GL_REPEAT 0x2901
#define TEX_FORMAT_PVR 6969 /* qglTexImage2D format for the data of a PVR file */
#define PVR_MAGIC 0x54525650 /* "PVRT" */
#define ERR_DROP 1
#define LIGHTMAP_NONE -1

typedef unsigned char byte;
typedef int qboolean;
typedef int qhandle_t;

typedef struct image_s {
    char imgName[MAX_QPATH];
    int width;
    int height;
    int texnum;
    int frameUsed;
    int internalFormat;
    int TMU;
    int wrapClampMode;
    struct image_s *next;
    int tag;
    int pad100;
    void *data;
    char pad108[28];
} image_t;

typedef struct {
    char name[MAX_QPATH];
} shader_t;

typedef struct {
    char name[MAX_QPATH];
    shader_t *shader;
} skinSurface_t;

typedef struct {
    char name[MAX_QPATH];
    int numSurfaces;
    skinSurface_t *surfaces[32];
} skin_t;

typedef struct {
    char pad0[8];
    int frameCount;
    char pad12[24];
    image_t *defaultImage;
    image_t *pad40;
    image_t *fogImage;
    image_t *dlightImage;
    image_t *pad52;
    image_t *whiteImage;
    image_t *identityLightImage;
    shader_t *defaultShader;
    char pad68[1748];
    float identityLight;
    int identityLightByte;
    int overbrightBits;
    char pad1828[4748];
    int numImages;
    image_t *images[MAX_DRAWIMAGES];
    char pad14772[8196];
    int numSkins;
    skin_t *skins[MAX_SKINS];
    char pad27068[20480];
    float fogTable[FOG_TABLE_SIZE];
} trGlobals_t;

typedef struct { int magic; int size; int format; short width; short height; } pvrHeader_t;

extern trGlobals_t tr;
extern int glState[2];
extern int qglActiveTextureARB;
extern unsigned char _ctype[];

#define tolower(c) ((_ctype[(c) & 0xff] & 1) ? (c) + 32 : (c))

unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, unsigned long n);
char *strstr(const char *a, const char *b);
void *memset(void *dest, int c, unsigned long count);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
void *Hunk_Alloc(int size, const char *name);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
int FS_ReadFile(const char *qpath, void **buffer);
int FS_FreeFile(void *buffer);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Q_strlwr(char *s1);
void Com_Memcpy(void *dest, const void *src, int count);
void qglDeleteTextures(image_t *image);
void qglBindTexture(image_t *image);
void qglTexImage2D(int format, int width, int height, const void *data);
void qglTexParameterf(int target, int pname, float param);
void R_SyncRenderThread(void);
void GL_SelectTexture(int unit);
shader_t *R_FindShader(const char *name, int lightmapIndex, qboolean mipRawImage);
void R_ReloadShaderImages(shader_t *shader);
float powf(float x, float y);

#define strcpy _builtin_strcpy
#define strcmp _builtin_strcmp

static image_t *hashTable[FILE_HASH_SIZE];

void R_ReloadImageFile(image_t *image);

static long generateHashValue(const char *fname)
{
    int i;
    long hash;
    char letter;

    hash = 0;
    i = 0;
    while (fname[i] != '\0') {
        letter = tolower(fname[i]);
        if (letter == '.') break;
        if (letter == '\\') letter = '/';
        hash += (long)(letter) * (i + 119);
        i++;
    }
    hash &= (FILE_HASH_SIZE - 1);
    return hash;
}

int R_SumOfUsedImages(void)
{
    int total;
    int i;

    total = 0;
    for (i = 0; i < tr.numImages; i++) {
        if (tr.images[i]->frameUsed == tr.frameCount) {
            total += tr.images[i]->width * tr.images[i]->height;
        }
    }

    return total;
}

void R_ImageList_f(void)
{
    int i;
    image_t *image;

    Com_DPrintf("\n       -w-  -h- -TMU- -if-- -vq- -mm- wrap -reg- --name-------\n");

    for (i = 0; i < tr.numImages; i++) {
        image = tr.images[i];

        Com_DPrintf("%4i: %4i %4i   %d   ", i, image->width, image->height, image->TMU);
        switch (image->internalFormat & 0xff) {
        case 0:
            Com_DPrintf("1555  ");
            break;
        case 2:
            Com_DPrintf("4444  ");
            break;
        case 1:
            Com_DPrintf("565   ");
            break;
        default:
            Com_DPrintf("????  ");
        }

        switch (image->internalFormat & 0xff00) {
        case 0x300:
        case 0x400:
        case 0x1000:
        case 0x1100:
            Com_DPrintf(" vq  ");
            break;
        default:
            Com_DPrintf("     ");
            break;
        }

        switch (image->internalFormat & 0xff00) {
        case 0x400:
        case 0x1100:
        case 0x200:
            Com_DPrintf(" mm  ");
            break;
        default:
            Com_DPrintf("     ");
            break;
        }

        switch (image->wrapClampMode) {
        case GL_REPEAT:
            Com_DPrintf("rept ");
            break;
        case GL_CLAMP:
            Com_DPrintf("clmp ");
            break;
        default:
            Com_DPrintf("%4i ", image->wrapClampMode);
            break;
        }

        Com_DPrintf(" %3.3d ", image->tag);
        Com_DPrintf(" %s ", image->imgName);
        if (!image->data) {
            Com_DPrintf("(DISCARDED)");
        }
        Com_DPrintf("\n");
    }
    Com_DPrintf(" ---------\n");
    Com_DPrintf(" %i total images\n\n", tr.numImages);
}

void Upload32(const byte *data, int width, int height, int *format)
{
    int i, c;
    int samples;
    const byte *scan;

    if (*(int *)data == PVR_MAGIC) {
        qglTexImage2D(TEX_FORMAT_PVR, width, height, data);
        *format = ((int *)data)[2];
        return;
    }

    c = width * height;
    scan = data;
    samples = 3;
    for (i = 0; i < c; i++) {
        if (scan[i * 4 + 3] != 255) {
            samples = 4;
            break;
        }
    }
    qglTexImage2D(samples, width, height, data);
    if (samples == 3) {
        *format = 1;
    } else {
        *format = 2;
    }
}

image_t *R_CreateImage(const char *name, const byte *pic, int width, int height, int glWrapClampMode)
{
    image_t *image;
    qboolean isLightmap = 0;
    long hash;

    if (strlen(name) >= MAX_QPATH) {
        Com_Error(ERR_DROP, "R_CreateImage: \"%s\" is too long\n", name);
    }

    if (tr.numImages == MAX_DRAWIMAGES) {
        Com_Error(ERR_DROP, "R_CreateImage: MAX_DRAWIMAGES hit\n");
    }

    if (!strncmp(name, "*lightmap", 9)) {
        isLightmap = 1;
    }

    image = tr.images[tr.numImages] = Hunk_Alloc(sizeof(image_t), "image");
    image->texnum = 1024 + tr.numImages;
    tr.numImages++;

    strcpy(image->imgName, name);

    image->width = width;
    image->height = height;
    image->wrapClampMode = glWrapClampMode;

    if (qglActiveTextureARB && isLightmap) {
        image->TMU = 1;
    } else {
        image->TMU = 0;
    }

    if (qglActiveTextureARB) {
        GL_SelectTexture(image->TMU);
    }

    qglBindTexture(image);

    Upload32(pic, image->width, image->height, &image->internalFormat);

    qglTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, glWrapClampMode);
    qglTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, glWrapClampMode);

    qglBindTexture(NULL);

    if (image->TMU == 1) {
        GL_SelectTexture(0);
    }

    hash = generateHashValue(name);
    image->next = hashTable[hash];
    hashTable[hash] = image;

    return image;
}

image_t *R_FindImageFile(const char *name, int glWrapClampMode)
{
    image_t *image;
    long hash;
    int len;
    pvrHeader_t *pvr;
    byte *data;
    char filename[MAX_QPATH];

    if (!name) {
        return NULL;
    }

    hash = generateHashValue(name);

    for (image = hashTable[hash]; image; image = image->next) {
        if (!strcmp(name, image->imgName)) {
            if (strcmp(name, "*white")) {
                if (image->wrapClampMode != glWrapClampMode) {
                    Com_DPrintf("WARNING: reused image %s with mixed glWrapClampMode parm\n", name);
                }
            }
            if (!image->data) {
                R_ReloadImageFile(image);
            }
            return image;
        }
    }

    len = strlen(name);
    if (len < 5) {
        return NULL;
    }
    strcpy(filename, name);
    filename[len - 3] = 'p';
    filename[len - 2] = 'v';
    filename[len - 1] = 'r';
    FS_ReadFile(&filename[0], (void **)&pvr);
    if (!pvr) {
        Com_DPrintf("R_FindImageFile: Failure on %s\n", filename);
        return NULL;
    }

    data = Hunk_AllocateTempMemory(pvr->size + 24);
    Com_Memcpy(data, pvr, pvr->size + 24);
    image = R_CreateImage(name, data, ((short *)data)[6], ((short *)data)[7], glWrapClampMode);
    Hunk_FreeTempMemory(data);
    FS_FreeFile(pvr);

    return image;
}

void R_ReloadImageFile(image_t *image)
{
    int len;
    pvrHeader_t *pvr;
    byte *data;
    char filename[MAX_QPATH];

    Com_DPrintf("Reloading %s\n", image->imgName);

    len = strlen(image->imgName);
    strcpy(filename, image->imgName);
    filename[len - 3] = 'p';
    filename[len - 2] = 'v';
    filename[len - 1] = 'r';
    FS_ReadFile(filename, (void **)&pvr);
    if (!pvr) {
        Com_Error(ERR_DROP, "R_ReloadImageFile: Failure on %s\n", filename);
    }

    data = Hunk_AllocateTempMemory(pvr->size + 24);
    Com_Memcpy(data, pvr, pvr->size + 24);
    qglBindTexture(image);
    Upload32(data, image->width, image->height, &image->internalFormat);
    Hunk_FreeTempMemory(data);
    FS_FreeFile(pvr);
}

static void R_CreateDlightImage(void)
{
    int x, y;
    byte data[DLIGHT_SIZE][DLIGHT_SIZE][4];
    int b;

    for (x = 0; x < DLIGHT_SIZE; x++) {
        for (y = 0; y < DLIGHT_SIZE; y++) {
            float d;

            d = (DLIGHT_SIZE / 2 - 0.5f - x) * (DLIGHT_SIZE / 2 - 0.5f - x) +
                (DLIGHT_SIZE / 2 - 0.5f - y) * (DLIGHT_SIZE / 2 - 0.5f - y);
            b = 4000 / d;
            if (b > 255) {
                b = 255;
            } else if (b < 75) {
                b = 0;
            }
            data[y][x][0] =
            data[y][x][1] =
            data[y][x][2] = b;
            data[y][x][3] = 255;
        }
    }
    tr.dlightImage = R_CreateImage("*dlight", (byte *)data, DLIGHT_SIZE, DLIGHT_SIZE, GL_CLAMP);
}

void R_InitFogTable(void)
{
    int i;
    float d;
    float exp;

    exp = 0.5;

    for (i = 0; i < FOG_TABLE_SIZE; i++) {
        d = powf((float)i / (FOG_TABLE_SIZE - 1), exp);

        tr.fogTable[i] = d;
    }
}

float R_FogFactor(float s, float t)
{
    float d;

    s -= 1.0 / 512;
    if (s < 0) {
        return 0;
    }
    if (t < 1.0 / 32) {
        return 0;
    }
    if (t < 31.0 / 32) {
        s *= (t - 1.0f / 32.0f) / (30.0f / 32.0f);
    }

    s *= 8;

    if (s > 1.0) {
        s = 1.0;
    }

    d = tr.fogTable[(int)(s * (FOG_TABLE_SIZE - 1))];

    return d;
}

static void R_CreateFogImage(void)
{
    int x, y;
    byte *data;
    float g;
    float d;
    float borderColor[4];

    data = Hunk_AllocateTempMemory(FOG_S * FOG_T * 4);

    g = 2.0;

    for (x = 0; x < FOG_S; x++) {
        for (y = 0; y < FOG_T; y++) {
            d = R_FogFactor((x + 0.5f) / FOG_S, (y + 0.5f) / FOG_T);

            data[(y * FOG_S + x) * 4 + 0] =
            data[(y * FOG_S + x) * 4 + 1] =
            data[(y * FOG_S + x) * 4 + 2] = 255;
            data[(y * FOG_S + x) * 4 + 3] = 255 * d;
        }
    }
    tr.fogImage = R_CreateImage("*fog", (byte *)data, FOG_S, FOG_T, GL_CLAMP);
    Hunk_FreeTempMemory(data);
}

static void R_CreateDefaultImage(void)
{
    int x;
    byte data[DEFAULT_SIZE][DEFAULT_SIZE][4];

    memset(data, 32, sizeof(data));
    for (x = 0; x < DEFAULT_SIZE; x++) {
        data[0][x][0] =
        data[0][x][1] =
        data[0][x][2] =
        data[0][x][3] = 255;

        data[x][0][0] =
        data[x][0][1] =
        data[x][0][2] =
        data[x][0][3] = 255;

        data[DEFAULT_SIZE - 1][x][0] =
        data[DEFAULT_SIZE - 1][x][1] =
        data[DEFAULT_SIZE - 1][x][2] =
        data[DEFAULT_SIZE - 1][x][3] = 255;

        data[x][DEFAULT_SIZE - 1][0] =
        data[x][DEFAULT_SIZE - 1][1] =
        data[x][DEFAULT_SIZE - 1][2] =
        data[x][DEFAULT_SIZE - 1][3] = 255;
    }
    tr.defaultImage = R_CreateImage("*default", (byte *)data, DEFAULT_SIZE, DEFAULT_SIZE, GL_REPEAT);
}

void R_CreateBuiltinImages(void)
{
    int x, y;
    byte data[DEFAULT_SIZE][DEFAULT_SIZE][4];

    R_CreateDefaultImage();

    memset(data, 255, sizeof(data));
    tr.whiteImage = R_CreateImage("*white", (byte *)data, 8, 8, GL_REPEAT);

    for (x = 0; x < DEFAULT_SIZE; x++) {
        for (y = 0; y < DEFAULT_SIZE; y++) {
            data[y][x][0] =
            data[y][x][1] =
            data[y][x][2] = tr.identityLightByte;
            data[y][x][3] = 255;
        }
    }

    tr.identityLightImage = R_CreateImage("*identityLight", (byte *)data, 8, 8, GL_REPEAT);

    R_CreateDlightImage();
    R_CreateFogImage();
}

void R_SetColorMappings(void)
{
    tr.identityLight = 1.0f;
    tr.identityLightByte = 255;
    tr.overbrightBits = 0;
}

void R_InitImages(void)
{
    memset(hashTable, 0, sizeof(hashTable));
    R_SetColorMappings();
    R_CreateBuiltinImages();
}

void R_DeleteTextures(void)
{
    int i;

    for (i = 0; i < tr.numImages; i++) {
        qglDeleteTextures(tr.images[i]);
    }
    memset(tr.images, 0, sizeof(tr.images));
    memset(glState, 0, sizeof(glState));
}

static char *CommaParse(char **data_p)
{
    int c = 0, len;
    char *data;
    static char com_token[MAX_TOKEN_CHARS];

    data = *data_p;
    len = 0;
    com_token[0] = 0;

    if (!data) {
        *data_p = NULL;
        return com_token;
    }

    while (1) {
        while ((c = *data) <= ' ') {
            if (!c) {
                break;
            }
            data++;
        }

        c = *data;

        if (c == '/' && data[1] == '/') {
            while (*data && *data != '\n')
                data++;
        } else if (c == '/' && data[1] == '*') {
            while (*data && (*data != '*' || data[1] != '/')) {
                data++;
            }
            if (*data) {
                data += 2;
            }
        } else {
            break;
        }
    }

    if (c == 0) {
        return "";
    }

    if (c == '\"') {
        data++;
        while (1) {
            c = *data++;
            if (c == '\"' || !c) {
                com_token[len] = 0;
                *data_p = (char *)data;
                return com_token;
            }
            if (len < MAX_TOKEN_CHARS) {
                com_token[len] = c;
                len++;
            }
        }
    }

    do {
        if (len < MAX_TOKEN_CHARS) {
            com_token[len] = c;
            len++;
        }
        data++;
        c = *data;
    } while (c > 32 && c != ',');

    if (len == MAX_TOKEN_CHARS) {
        len = 0;
    }
    com_token[len] = 0;

    *data_p = (char *)data;
    return com_token;
}

qhandle_t R_LoadSkin(const char *name)
{
    qhandle_t hSkin;
    skin_t *skin;
    skinSurface_t *surf;
    char *text, *text_p;
    char *token;
    char surfName[MAX_QPATH];

    if (tr.numSkins == MAX_SKINS) {
        Com_DPrintf("WARNING: RE_RegisterSkin( '%s' ) MAX_SKINS hit\n", name);
        return 0;
    }
    hSkin = tr.numSkins;
    tr.numSkins++;
    skin = Hunk_Alloc(sizeof(skin_t), "skin");
    tr.skins[hSkin] = skin;
    Q_strncpyz(skin->name, name, sizeof(skin->name));
    skin->numSurfaces = 0;

    R_SyncRenderThread();

    if (strcmp(name + strlen(name) - 5, ".skin")) {
        skin->numSurfaces = 1;
        skin->surfaces[0] = Hunk_Alloc(sizeof(skin->surfaces[0]), "surface");
        skin->surfaces[0]->shader = R_FindShader(name, LIGHTMAP_NONE, 1);
        return hSkin;
    }

    FS_ReadFile(name, (void **)&text);
    if (!text) {
        return 0;
    }

    text_p = text;
    while (text_p && *text_p) {
        token = CommaParse(&text_p);
        Q_strncpyz(surfName, token, sizeof(surfName));

        if (!token[0]) {
            break;
        }
        Q_strlwr(surfName);

        if (*text_p == ',') {
            text_p++;
        }

        if (strstr(token, "tag_")) {
            continue;
        }

        token = CommaParse(&text_p);

        surf = skin->surfaces[skin->numSurfaces] = Hunk_Alloc(sizeof(*skin->surfaces[0]), "surface");
        Q_strncpyz(surf->name, surfName, sizeof(surf->name));
        surf->shader = R_FindShader(token, LIGHTMAP_NONE, 1);
        skin->numSurfaces++;
    }

    FS_FreeFile(text);

    if (skin->numSurfaces == 0) {
        return 0;
    }

    return hSkin;
}

qhandle_t RE_RegisterSkin(const char *name)
{
    qhandle_t hSkin;
    skin_t *skin;
    int j;

    if (!name || !name[0]) {
        Com_DPrintf("Empty name passed to RE_RegisterSkin\n");
        return 0;
    }

    if (strlen(name) >= MAX_QPATH) {
        Com_DPrintf("Skin name exceeds MAX_QPATH\n");
        return 0;
    }

    for (hSkin = 1; hSkin < tr.numSkins; hSkin++) {
        skin = tr.skins[hSkin];
        if (!strcmp(skin->name, name)) {
            if (skin->numSurfaces == 0) {
                return 0;
            }
            for (j = 0; j < skin->numSurfaces; j++) {
                R_ReloadShaderImages(skin->surfaces[j]->shader);
            }
            return hSkin;
        }
    }

    hSkin = R_LoadSkin(name);
    return hSkin;
}

void R_InitSkins(void)
{
    skin_t *skin;

    tr.numSkins = 1;

    skin = tr.skins[0] = Hunk_Alloc(sizeof(skin_t), "skin");
    Q_strncpyz(skin->name, "<default skin>", sizeof(skin->name));
    skin->numSurfaces = 1;
    skin->surfaces[0] = Hunk_Alloc(sizeof(*skin->surfaces), "surface");
    skin->surfaces[0]->shader = tr.defaultShader;
}

skin_t *R_GetSkinByHandle(qhandle_t hSkin)
{
    if (hSkin < 1 || hSkin >= tr.numSkins) {
        return tr.skins[0];
    }
    return tr.skins[hSkin];
}

void R_SkinList_f(void)
{
    int i, j;
    skin_t *skin;

    Com_DPrintf("------------------\n");

    for (i = 0; i < tr.numSkins; i++) {
        skin = tr.skins[i];

        Com_DPrintf("%3i:%s\n", i, skin->name);
        for (j = 0; j < skin->numSurfaces; j++) {
            Com_DPrintf("       %s = %s\n",
                skin->surfaces[j]->name, skin->surfaces[j]->shader->name);
        }
    }
    Com_DPrintf("------------------\n");
}
