#pragma pack(1)
#ifndef FILE_H
#define FILE_H
#include "disk.h"

// Default location of the File Allocation Table (in UI(286) CLI it will always be in 0x7C00)
#define FAT_MEM_SEGMENT 0x0
#define FAT_MEM_OFFSET 0x7C00
#define FAT_MEM_LOCATION ((FAT_MEM_SEGMENT*65536) | (FAT_MEM_OFFSET & 0xFFFF)) 

// Template to easily read FAT12 filesystem entries
struct FATEntry {
    char start;
    unsigned short longName1[5];
    unsigned char longAttr;
    unsigned char longType;
    unsigned char checksum;
    unsigned short longName2[6];
    unsigned short zero;
    unsigned short longName3[2];
    char name[8];
    char extension[3];
    unsigned char attr;
    char notUsed[10];
    unsigned short rawTime;
    unsigned short rawDate;
    unsigned short sector;
    unsigned long size;
};

// Functions to open, create, and delete files on the disk
// 0 = Success
// -1 = Disk read error (not working at the moment)
// -2 = File not found
// -3 = Disk write error (Only works for creating and deleting)
// -4 = Maximum entries in disk reached (only works for creating)
short OpenFile(char* name, char __far* addr);
short CreateFile(char* name);
short DeleteFile(char* name);

#endif
