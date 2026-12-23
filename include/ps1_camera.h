/* ps1_camera.h: camera records and keys. The functions and data of the module are in src/game/camera/camera.h. */
#ifndef PS1_CAMERA_H
#define PS1_CAMERA_H

#include "../include/ps1_types.h"

/* A camera key (52 bytes): one step of a keyframe script, or a record's own follow parameters (CamRecord.key).
   cam_compute_follow reads it. Angles are in degrees, distances in world units; a *_div is the number of frames a value
   takes to reach its goal (1 = at once). */
typedef struct CamKey {
    short
        frames; /* 0x00 frames this key lasts; -1 ends a script, -2 jumps (flags = target index), -3 stops */
    short
        flags; /* 0x02 0xF000 kind (0 orbit, 0x1000 point); 0x100 save / 0x200 restore the saved slot;
                                   0x30 blend the distance from the start of the key; 0x0F blend mode (1 = snap) */
    short
        select; /* 0x04 0x00F look-at source, 0x0F0 eye or yaw source, 0x100 pitch/elevation from the start,
                                   0xF00 end the key early once near the goal */
    short roll; /* 0x06 */
    union {
        struct { /* orbit key: around the look-at point */
            short pitch; /* 0x08 */
            short elev; /* 0x0A */
            short yaw; /* 0x0C */
            short dist; /* 0x0E -1: far enough to show both fighters */
            short dist_div; /* 0x10 */
            short look_div; /* 0x12 */
            short pitch_div; /* 0x14 */
            short elev_div; /* 0x16 */
            short yaw_div; /* 0x18 */
        } orbit;
        struct { /* point key: eye and look-at from offsets */
            short look[3]; /* 0x08 */
            short eye[3]; /* 0x0E */
            short look_div[3]; /* 0x14 */
            short eye_div[3]; /* 0x1A */
        } point;
        short arg[22];
    } u;
} CamKey;

/* goal / current / start of the key / saved: the four slots of each tracked value */
enum {
    CAM_GOAL,
    CAM_CUR,
    CAM_START,
    CAM_SAVED
};

typedef struct CamRecord {
    signed char index; /* 0x000 */
    char _001;
    signed char mode; /* 0x002 0..28 */
    signed char arg; /* 0x003 argument of the mode request */
    signed char step; /* 0x004 state of the mode handler */
    signed char key_step; /* 0x005 state of the keyframe script */
    signed char
        key_sub; /* 0x006 0 when a key starts (cam_compute_follow sets up its start slots) */
    signed char script; /* 0x007 */
    char _008[4];
    int counter; /* 0x00C */
    int key_frames; /* 0x010 frames left of the current key */
    signed char side; /* 0x014 1 when fighter 0 is right of fighter 1 on screen */
    char _015[3];
    float screen_w; /* 0x018 640 */
    float view_w; /* 0x01C 640 */
    float view_h; /* 0x020 480 */
    float center_x; /* 0x024 320 */
    float center_y; /* 0x028 240 */
    float matrix[16]; /* 0x02C view matrix */
    float inv_matrix[16]; /* 0x06C its inverse */
    unsigned char priority; /* 0x0AC of the running mode */
    char _0AD[3];
    Vec3 eye[4]; /* 0x0B0 */
    Vec3 look[4]; /* 0x0E0 */
    int yaw[4]; /* 0x110 0x10000 = 360 degrees */
    int roll[4]; /* 0x120 */
    float dist[4]; /* 0x130 eye to look-at */
    int pitch[4]; /* 0x140 */
    int elev[4]; /* 0x150 */
    char _160[0x10];
    float shake; /* 0x170 vertical offset this frame */
    int shake_amp; /* 0x174 */
    int shake_count; /* 0x178 frames left */
    int shake_kind; /* 0x17C 0 fading, 1 steady, 2 random, 99 off */
    int shake_rand; /* 0x180 range of the random amplitude */
    signed char target; /* 0x184 fighter slot the camera follows */
    char _185[3];
    Vec3 point_a; /* 0x188 */
    Vec3 point_b; /* 0x194 */
    Vec3 *target_a; /* 0x1A0 usually the target fighter's position */
    Vec3 *target_b; /* 0x1A4 usually the other fighter's position */
    CamKey key; /* 0x1A8 the record's own follow key */
    CamKey *key_ptr; /* 0x1DC current key of the script */
    Vec3 fighter_dir; /* 0x1E0 from the target fighter to the other, normalised */
    int heading; /* 0x1EC yaw & 0xFFFF, published for the controls */
    Vec3 heading_dir; /* 0x1F0 sin and cos of the heading (x, z) */
} CamRecord;

GAME_CHECK(check_camkey_size, sizeof(CamKey) == 52);
GAME_CHECK(check_cam_size, sizeof(CamRecord) == 0x1FC);

#endif
