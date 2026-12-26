/* Shinobi member mpgbl: constant tables and version of the peripheral driver. A Maple address holds the
   port in bits 6 and 7; bit 5 is the device itself and bits 0 to 4 are its expansion slots. */
typedef unsigned char Uint8;
typedef long Sint32;

const Uint8 _mp_Per2APTable[24] = {
    0x20, 0x01, 0x02, 0x04, 0x08, 0x10,
    0x60, 0x41, 0x42, 0x44, 0x48, 0x50,
    0xa0, 0x81, 0x82, 0x84, 0x88, 0x90,
    0xe0, 0xc1, 0xc2, 0xc4, 0xc8, 0xd0
};
const Sint32 _mp_RootDeviceNo[4] = {0, 6, 12, 18};
const Sint32 _mp_MajorVersion = 1;
const Sint32 _mp_MinorVersion = 3;
