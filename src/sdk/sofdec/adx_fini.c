/* CRI ADXF 5.77: clears the file objects, the partition table and the command history. */
#define NULL 0
#define NO_PARTITION (-1)

typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Uint32 words[24];
} FileObj;

typedef struct {
    Uint8 id;
    Uint8 phase;
    Uint16 calls;
    Sint32 args[3];
} CommandRecord;

const char *const adxf_build = "\nADXF Ver.5.77 Build:Jun 20 2000 09:59:33\n";

FileObj adxf_obj[16];
void *adxf_ptinfo[256];
Sint32 adxf_ocbi_fg;
CommandRecord adxf_cmd_hstry[256];
Uint16 adxf_cmd_ncall[16];
Sint32 adxf_hstry_no;
Sint32 adxf_flno;
FileObj *adxf_ldptnw_hn;
Sint32 adxf_ldptnw_ptid;

void *memset(void *dst, int c, Uint32 n);
void ADXF_CloseAll(void);

void ADXF_Init(void)
{
    memset(adxf_obj, 0, sizeof(adxf_obj));
    memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
    memset(adxf_cmd_hstry, 0xff, sizeof(adxf_cmd_hstry));
    memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
    adxf_hstry_no = 0;
    adxf_ocbi_fg = 0;
    adxf_flno = 0;
    adxf_ldptnw_hn = NULL;
    adxf_ldptnw_ptid = NO_PARTITION;
}

void ADXF_Finish(void)
{
    ADXF_CloseAll();
    adxf_ldptnw_ptid = NO_PARTITION;
    adxf_ldptnw_hn = NULL;
    adxf_flno = 0;
    adxf_ocbi_fg = 0;
    adxf_hstry_no = 0;
    memset(adxf_cmd_ncall, 0, sizeof(adxf_cmd_ncall));
    memset(adxf_cmd_hstry, 0xff, sizeof(adxf_cmd_hstry));
    memset(adxf_ptinfo, 0, sizeof(adxf_ptinfo));
    memset(adxf_obj, 0, sizeof(adxf_obj));
}
