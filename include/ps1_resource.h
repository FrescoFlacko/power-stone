/* ps1_resource.h: loaded resources. */
#ifndef PS1_RESOURCE_H
#define PS1_RESOURCE_H

/* A texture list or sprite bank once loaded (res_*_load); arrays of it are indexed by player slot. */
typedef struct ResModel ResModel;
struct ResModel {
    unsigned char loaded; /* 0x000 set by res_textures_register */
    char _pad001[0x2 - 0x1];
    short count; /* 0x002 entries of list */
    void *base; /* 0x004 */
    void **list; /* 0x008 */
    int arg; /* 0x00C */
    int extra[2]; /* 0x010 */
};

#endif
