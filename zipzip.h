#pragma once
#define _GNU_SOURCE
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <assert.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>

typedef unsigned char int8;
typedef unsigned short int int16;
typedef unsigned int int32;
typedef unsigned long long int int64;
typedef int8 sortres;

#define Version     1
#define Blocksize   0xffff
#define Maxcap      ((0xffffffff/8)-Blocksize-1)
#define Maxfilesz   33556
#define Nomatch     0x1000

#define $c (char *)
#define $i (int)
#define $v (void *)
#define $1 (int8 *)
#define $2 (int16)
#define $4 (int32)
#define $8 (int64)

#define alloc(x)        malloc($i (x))
#define destroy(x)      free((x))
#define ralloc(x,y)     realloc((x),$i (y))
#define show(x)         _Generic((x), \
    amtentry:           showamtentry, \
    blocklist*:         showblocklist, \
    amtlist*:           showamtlist) \
        ($1 (# x), (x))
#define swap(x,y)       _Generic((x), \
    amtentry*:          amtswap) \
        ((x),(y))
#define listcopy(x)     _Generic((x), \
    amtlist*:           amtlistcopy) \
        ((x))
#define listeq(x,y)     _Generic((x), \
    amtlist*:           amtlisteq) \
        ((x),(y))
#define fail(f,args...) do {\
    int8 _buf[128]; \
    \
    snprintf($c _buf, 127, (f), args); \
    fail_(_buf); \
} while(false)
#if 0
  #define uniq(i,v)     amount((i), (v), $v 1, $v 0)
#endif
#define dashd(x)    ((*(x) == '-') && ((x)[1] == 'd'))
#define iszz(x)     ((*(x) == '.') && ((x)[1] == 'z') \
    && ((x)[2] == 'z'))

typedef struct {
    int32 block;
    int32 amt;
} amtentry;

typedef struct {
    int32 capacity;
    int32 length;
    amtentry data[];
} amtlist;

typedef struct {
    int16 length;
    int32 blocks[];
} blocklist;

typedef struct {
    int8 magic[3];
    int8 version;
    int32 filesz;
    int16 blocklist;
    int16 uniqlist;
} header;

typedef union {
    amtentry amt;
} entry;
typedef int8 (*sortfunc)(entry,entry);

typedef union {
    amtlist *amt;
} List;

typedef bool (*filterfunc)(int16,amtentry*,void*,void*);

enum {
    MoreThan=0,
    Equal,
    LessThan
};

// constructors
amtlist *mkamtlist(void);
header *mkheader(int32,int16,int16);

void showamtlist(int8*,amtlist*);
void showamtentry(int8*,amtentry);
void showblocklist(int8*,blocklist*);

bool amtadd(amtlist**,amtentry);
bool increase(amtlist**);
void amtswap(amtentry*,amtentry*);
void fail_(int8*);
int8 *readfile(int8*,int32);
amtlist *readblocks(int8*,int32);

List *zipsort_(List*,sortfunc);
List *zipsort(List*,sortfunc);
amtlist *amtlistcopy(amtlist*);
bool amtlisteq(amtlist*,amtlist*);
int8 amtsort(entry,entry);
amtentry *amtsearch(amtlist*,int32);
bool head(int16,amtentry*,void*,void*);
bool tail(int16,amtentry*,void*,void*);
bool amount(int16,amtentry*,void*,void*);
blocklist *filterblocks(amtlist*,filterfunc,void*,void*);
int8 *empty(int32,bool);
void copy(int8*,int8*,int32);
int32 copyheaders(int8*,header*,blocklist*,blocklist*);
int16 blocksearch(blocklist*,int32);
int32 parsefile(int8*,int8*,header*,blocklist*,blocklist*);
bool writefile(int8*,int8*,int32);
bool uncompress(int8*,int8*,header*,int32*,int32*);
bool validate(header*,int32);
bool iszunzip(int8*);
 
int32 zzip(int8*,int8*);
int32 zunzip(int8*,int8*);

void zero(int8*,int32);
int main(int,char**);
int32 main1(void);
int32 main2(void);