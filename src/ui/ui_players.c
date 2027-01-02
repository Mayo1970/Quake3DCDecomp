/* DC player preview: 1.17 ui_players animation code, with models loaded through the cgame loaders. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_QPATH 64
#define MAX_ANIMATIONS 25
#define MAX_CUSTOM_SOUNDS 13
#define ANIM_TOGGLEBIT 128
#define BOTH_DEATH1 0
#define TORSO_GESTURE 6
#define TORSO_ATTACK 7
#define TORSO_ATTACK2 8
#define TORSO_DROP 9
#define TORSO_RAISE 10
#define TORSO_STAND 11
#define TORSO_STAND2 12
#define LEGS_JUMP 18
#define LEGS_LAND 19
#define LEGS_IDLE 22
#define LEGS_TURN 24
#define WP_NONE 0
#define WP_GAUNTLET 1
#define WP_MACHINEGUN 2
#define WP_SHOTGUN 3
#define WP_GRENADE_LAUNCHER 4
#define WP_ROCKET_LAUNCHER 5
#define WP_LIGHTNING 6
#define WP_RAILGUN 7
#define WP_PLASMAGUN 8
#define WP_BFG 9
#define WP_GRAPPLING_HOOK 10
#define IT_WEAPON 1
#define RF_NOSHADOW 64
#define RF_LIGHTING_ORIGIN 128
#define PITCH 0
#define YAW 1
#define ROLL 2
#define M_PI 3.14159265358979323846
#define UI_TIMER_GESTURE 4139
#define UI_TIMER_JUMP 1000
#define UI_TIMER_LAND 130
#define UI_TIMER_WEAPON_SWITCH 300
#define UI_TIMER_ATTACK 500
#define UI_TIMER_MUZZLE_FLASH 20
#define UI_TIMER_WEAPON_DELAY 250
#define JUMP_HEIGHT 56
#define SWINGSPEED 0.3
#define SPIN_SPEED 0.9
#define COAST_TIME 1000
#define fabs _builtin_fabsf
#define strcpy _builtin_strcpy
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define MAKERGB(v, r, g, b) v[0] = r; v[1] = g; v[2] = b

typedef int qboolean;
typedef int qhandle_t;
typedef int sfxHandle_t;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
} orientation_t;

typedef struct {
    int reType;
    int renderfx;
    qhandle_t hModel;
    vec3_t lightingOrigin;
    float shadowPlane;
    vec3_t axis[3];
    qboolean nonNormalizedAxes;
    vec3_t origin;
    int frame;
    vec3_t oldorigin;
    int oldframe;
    float backlerp;
    int skinNum;
    qhandle_t customSkin;
    qhandle_t customShader;
    unsigned char shaderRGBA[4];
    float shaderTexCoord[2];
    float shaderTime;
    float radius;
    float rotation;
} refEntity_t;

typedef struct {
    int firstFrame;
    int numFrames;
    int loopFrames;
    int frameLerp;
    int initialLerp;
} animation_t;

typedef struct {
    int oldFrame;
    int oldFrameTime;
    int frame;
    int frameTime;
    float backlerp;
    float yawAngle;
    qboolean yawing;
    float pitchAngle;
    qboolean pitching;
    int animationNumber;
    animation_t *animation;
    int animationTime;
} lerpFrame_t;

typedef struct {
    char *classname;
    char *pickup_sound;
    char *world_model[4];
    char *icon;
    char *pickup_name;
    int quantity;
    int giType;
    int giTag;
    char *precaches;
    char *sounds;
} gitem_t;

/* cgame clientInfo_t, filled by the cgame model loaders */
typedef struct {
    qboolean infoValid;
    char name[MAX_QPATH];
    int team;
    int botSkill;
    vec3_t color;
    int score;
    int location;
    int health;
    int armor;
    int curWeapon;
    int handicap;
    int wins, losses;
    int powerups;
    qboolean deferred;
    char modelName[MAX_QPATH];
    char skinName[MAX_QPATH];
    vec3_t headOffset;
    int footsteps;
    int gender;
    qhandle_t modelIcon;
    qhandle_t lcdIcon;
    qhandle_t legsModel;
    qhandle_t legsSkin;
    qhandle_t torsoModel;
    qhandle_t torsoSkin;
    qhandle_t headModel;
    qhandle_t headSkin;
    animation_t animations[MAX_ANIMATIONS];
    sfxHandle_t sounds[MAX_CUSTOM_SOUNDS];
    sfxHandle_t announceSound;
    sfxHandle_t winsSound;
} clientInfo_t;

typedef struct {
    int id;
    vec3_t origin;

    qhandle_t legsModel;
    qhandle_t legsSkin;
    lerpFrame_t legs;

    qhandle_t torsoModel;
    qhandle_t torsoSkin;
    lerpFrame_t torso;

    qhandle_t headModel;
    qhandle_t headSkin;

    animation_t animations[MAX_ANIMATIONS];
    sfxHandle_t sounds[3];

    qhandle_t weaponModel;
    qhandle_t barrelModel;
    qhandle_t flashModel;
    vec3_t flashDlightColor;
    int muzzleFlashTime;

    vec3_t viewAngles;
    vec3_t moveAngles;
    int currentWeapon;
    int legsAnim;
    int torsoAnim;

    int weapon;
    int lastWeapon;
    int pendingWeapon;
    int weaponTimer;
    int pendingLegsAnim;
    int torsoAnimationTimer;

    int pendingTorsoAnim;
    int legsAnimationTimer;

    qboolean chat;
    qboolean newModel;

    qboolean barrelSpinning;
    float barrelAngle;
    int barrelTime;

    int realWeapon;
} playerInfo_t;

extern gitem_t bg_itemlist[];
extern int cgs[];
typedef struct {
    int keyCatchers;
    int activeLocal;
    int pausetime;
    char servername[128];
    qboolean rendererStarted;
    qboolean uiStarted;
    qboolean cgameStarted;
    int framecount;
    int frametime;
} clientStatic_t;

extern clientStatic_t cls;
int uiPlayerModelId = 1;
extern sfxHandle_t weaponChangeSound;
extern int dp_realtime;
extern float jumpHeight;
extern int uiWeaponsLoadedSession;
extern int uiLoadCount;

float _builtin_fabsf(float);
double sin(double);
void *memset(void *s, int c, unsigned long n);
void Com_Memcpy(void *dest, const void *src, int count);
char *strchr(const char *s, int c);
char *strcat(char *d, const char *s);
char *va(char *format, ...);
void Com_Error(int level, const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
void COM_StripExtension(const char *in, char *out);
float AngleSubtract(float a1, float a2);
float AngleMod(float a);
void AnglesSubtract(vec3_t v1, vec3_t v2, vec3_t v3);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
void MatrixMultiply(float in1[3][3], float in2[3][3], float out[3][3]);
void R_LerpTag(orientation_t *tag, qhandle_t handle, int startFrame, int endFrame, float frac, const char *tagName);
qhandle_t RE_RegisterModel(const char *name, int lod);
void RE_AddRefEntityToScene(const refEntity_t *re);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);
int rand(void);
sfxHandle_t S_RegisterSound(const char *sample);
void S_StartLocalSound(sfxHandle_t sfx, int channel);
int RE_SetResourceTag(int mode);
int FS_LoadZipFile(const char *name);
void FS_UnloadZipFile(const char *name);
qboolean CG_RegisterClientModelname(clientInfo_t *ci, const char *modelName, const char *skinName, int flags);
qboolean CG_ScanForExistingClientInfo(clientInfo_t *ci);

static void UI_PlayerInfo_SetWeapon(playerInfo_t *pi, int weaponNum);

static void UI_ForceLegsAnim(playerInfo_t *pi, int anim)
{
    pi->legsAnim = ((pi->legsAnim & ANIM_TOGGLEBIT) ^ ANIM_TOGGLEBIT) | anim;

    if (anim == LEGS_JUMP) {
        pi->legsAnimationTimer = UI_TIMER_JUMP;
    }
}

static void UI_SetLegsAnim(playerInfo_t *pi, int anim)
{
    if (pi->pendingLegsAnim) {
        anim = pi->pendingLegsAnim;
        pi->pendingLegsAnim = 0;
    }
    UI_ForceLegsAnim(pi, anim);
}

static void UI_ForceTorsoAnim(playerInfo_t *pi, int anim)
{
    pi->torsoAnim = ((pi->torsoAnim & ANIM_TOGGLEBIT) ^ ANIM_TOGGLEBIT) | anim;

    if (anim == TORSO_GESTURE) {
        pi->torsoAnimationTimer = UI_TIMER_GESTURE;
    }

    if (anim == TORSO_ATTACK || anim == TORSO_ATTACK2) {
        pi->torsoAnimationTimer = UI_TIMER_ATTACK;
    }
}

static void UI_SetTorsoAnim(playerInfo_t *pi, int anim)
{
    if (pi->pendingTorsoAnim) {
        anim = pi->pendingTorsoAnim;
        pi->pendingTorsoAnim = 0;
    }

    UI_ForceTorsoAnim(pi, anim);
}

static void UI_TorsoSequencing(playerInfo_t *pi)
{
    int currentAnim;

    currentAnim = pi->torsoAnim & ~ANIM_TOGGLEBIT;

    if (pi->weapon != pi->currentWeapon) {
        if (currentAnim != TORSO_DROP) {
            pi->torsoAnimationTimer = UI_TIMER_WEAPON_SWITCH;
            UI_ForceTorsoAnim(pi, TORSO_DROP);
        }
    }

    if (pi->torsoAnimationTimer > 0) {
        return;
    }

    if (currentAnim == TORSO_GESTURE) {
        UI_SetTorsoAnim(pi, TORSO_STAND);
        return;
    }

    if (currentAnim == TORSO_ATTACK || currentAnim == TORSO_ATTACK2) {
        UI_SetTorsoAnim(pi, TORSO_STAND);
        return;
    }

    if (currentAnim == TORSO_DROP) {
        UI_PlayerInfo_SetWeapon(pi, pi->weapon);
        pi->torsoAnimationTimer = UI_TIMER_WEAPON_SWITCH;
        UI_ForceTorsoAnim(pi, TORSO_RAISE);
        return;
    }

    if (currentAnim == TORSO_RAISE) {
        UI_SetTorsoAnim(pi, TORSO_STAND);
        return;
    }
}

static void UI_LegsSequencing(playerInfo_t *pi)
{
    int currentAnim;

    currentAnim = pi->legsAnim & ~ANIM_TOGGLEBIT;

    if (pi->legsAnimationTimer > 0) {
        if (currentAnim == LEGS_JUMP) {
            jumpHeight = JUMP_HEIGHT * sin(M_PI * (UI_TIMER_JUMP - pi->legsAnimationTimer) / UI_TIMER_JUMP);
        }
        return;
    }

    if (currentAnim == LEGS_JUMP) {
        UI_ForceLegsAnim(pi, LEGS_LAND);
        pi->legsAnimationTimer = UI_TIMER_LAND;
        jumpHeight = 0;
        return;
    }

    if (currentAnim == LEGS_LAND) {
        UI_SetLegsAnim(pi, LEGS_IDLE);
        return;
    }
}

static void UI_PositionEntityOnTag(refEntity_t *entity, const refEntity_t *parent,
                                   qhandle_t parentModel, char *tagName)
{
    int i;
    orientation_t lerped;

    R_LerpTag(&lerped, parentModel, parent->oldframe, parent->frame,
              1.0 - parent->backlerp, tagName);

    VectorCopy(parent->origin, entity->origin);
    for (i = 0; i < 3; i++) {
        VectorMA(entity->origin, lerped.origin[i], parent->axis[i], entity->origin);
    }

    MatrixMultiply(lerped.axis, ((refEntity_t *)parent)->axis, entity->axis);
    entity->backlerp = parent->backlerp;
}

static void UI_PositionRotatedEntityOnTag(refEntity_t *entity, const refEntity_t *parent,
                                          qhandle_t parentModel, char *tagName)
{
    int i;
    orientation_t lerped;
    vec3_t tempAxis[3];

    R_LerpTag(&lerped, parentModel, parent->oldframe, parent->frame,
              1.0 - parent->backlerp, tagName);

    VectorCopy(parent->origin, entity->origin);
    for (i = 0; i < 3; i++) {
        VectorMA(entity->origin, lerped.origin[i], parent->axis[i], entity->origin);
    }

    MatrixMultiply(entity->axis, ((refEntity_t *)parent)->axis, tempAxis);
    MatrixMultiply(lerped.axis, tempAxis, entity->axis);
}

static void UI_SetLerpFrameAnimation(playerInfo_t *ci, lerpFrame_t *lf, int newAnimation)
{
    animation_t *anim;

    lf->animationNumber = newAnimation;
    newAnimation &= ~ANIM_TOGGLEBIT;

    if (newAnimation < 0 || newAnimation >= MAX_ANIMATIONS) {
        Com_Error(0, va("Bad animation number: %i", newAnimation));
    }

    anim = &ci->animations[newAnimation];

    lf->animation = anim;
    lf->animationTime = lf->frameTime + anim->initialLerp;
}

static void UI_RunLerpFrame(playerInfo_t *ci, lerpFrame_t *lf, int newAnimation)
{
    int f;
    animation_t *anim;

    if (newAnimation != lf->animationNumber || !lf->animation) {
        UI_SetLerpFrameAnimation(ci, lf, newAnimation);
    }

    if (dp_realtime >= lf->frameTime) {
        lf->oldFrame = lf->frame;
        lf->oldFrameTime = lf->frameTime;

        anim = lf->animation;
        if (dp_realtime < lf->animationTime) {
            lf->frameTime = lf->animationTime;
        } else {
            lf->frameTime = lf->oldFrameTime + anim->frameLerp;
        }
        f = (lf->frameTime - lf->animationTime) / anim->frameLerp;
        if (f >= anim->numFrames) {
            f -= anim->numFrames;
            if (anim->loopFrames) {
                f %= anim->loopFrames;
                f += anim->numFrames - anim->loopFrames;
            } else {
                f = anim->numFrames - 1;
                lf->frameTime = dp_realtime;
            }
        }
        lf->frame = anim->firstFrame + f;
        if (dp_realtime > lf->frameTime) {
            lf->frameTime = dp_realtime;
        }
    }

    if (lf->frameTime > dp_realtime + 200) {
        lf->frameTime = dp_realtime;
    }

    if (lf->oldFrameTime > dp_realtime) {
        lf->oldFrameTime = dp_realtime;
    }
    if (lf->frameTime == lf->oldFrameTime) {
        lf->backlerp = 0;
    } else {
        lf->backlerp = 1.0 - (float)(dp_realtime - lf->oldFrameTime) / (lf->frameTime - lf->oldFrameTime);
    }
}

static void UI_PlayerAnimation(playerInfo_t *pi, int *legsOld, int *legs, float *legsBackLerp,
                               int *torsoOld, int *torso, float *torsoBackLerp)
{
    pi->legsAnimationTimer -= cls.frametime;
    if (pi->legsAnimationTimer < 0) {
        pi->legsAnimationTimer = 0;
    }

    UI_LegsSequencing(pi);

    if (pi->legs.yawing && (pi->legsAnim & ~ANIM_TOGGLEBIT) == LEGS_IDLE) {
        UI_RunLerpFrame(pi, &pi->legs, LEGS_TURN);
    } else {
        UI_RunLerpFrame(pi, &pi->legs, pi->legsAnim);
    }
    *legsOld = pi->legs.oldFrame;
    *legs = pi->legs.frame;
    *legsBackLerp = pi->legs.backlerp;

    pi->torsoAnimationTimer -= cls.frametime;
    if (pi->torsoAnimationTimer < 0) {
        pi->torsoAnimationTimer = 0;
    }

    UI_TorsoSequencing(pi);

    UI_RunLerpFrame(pi, &pi->torso, pi->torsoAnim);
    *torsoOld = pi->torso.oldFrame;
    *torso = pi->torso.frame;
    *torsoBackLerp = pi->torso.backlerp;
}

static void UI_SwingAngles(float destination, float swingTolerance, float clampTolerance,
                           float speed, float *angle, qboolean *swinging)
{
    float swing;
    float move;
    float scale;

    if (!*swinging) {
        swing = AngleSubtract(*angle, destination);
        if (swing > swingTolerance || swing < -swingTolerance) {
            *swinging = qtrue;
        }
    }

    if (!*swinging) {
        return;
    }

    swing = AngleSubtract(destination, *angle);
    scale = fabs(swing);
    if (scale < swingTolerance * 0.5) {
        scale = 0.5;
    } else if (scale < swingTolerance) {
        scale = 1.0;
    } else {
        scale = 2.0;
    }

    if (swing >= 0) {
        move = cls.frametime * scale * speed;
        if (move >= swing) {
            move = swing;
            *swinging = qfalse;
        }
        *angle = AngleMod(*angle + move);
    } else if (swing < 0) {
        move = cls.frametime * scale * -speed;
        if (move <= swing) {
            move = swing;
            *swinging = qfalse;
        }
        *angle = AngleMod(*angle + move);
    }

    swing = AngleSubtract(destination, *angle);
    if (swing > clampTolerance) {
        *angle = AngleMod(destination - (clampTolerance - 1));
    } else if (swing < -clampTolerance) {
        *angle = AngleMod(destination + (clampTolerance - 1));
    }
}

static float UI_MovedirAdjustment(playerInfo_t *pi)
{
    vec3_t relativeAngles;
    vec3_t moveVector;

    VectorSubtract(pi->viewAngles, pi->moveAngles, relativeAngles);
    AngleVectors(relativeAngles, moveVector, NULL, NULL);
    if (fabs(moveVector[0]) < 0.01) {
        moveVector[0] = 0.0;
    }
    if (fabs(moveVector[1]) < 0.01) {
        moveVector[1] = 0.0;
    }

    if (moveVector[1] == 0 && moveVector[0] > 0) {
        return 0;
    }
    if (moveVector[1] < 0 && moveVector[0] > 0) {
        return 22;
    }
    if (moveVector[1] < 0 && moveVector[0] == 0) {
        return 45;
    }
    if (moveVector[1] < 0 && moveVector[0] < 0) {
        return -22;
    }
    if (moveVector[1] == 0 && moveVector[0] < 0) {
        return 0;
    }
    if (moveVector[1] > 0 && moveVector[0] < 0) {
        return 22;
    }
    if (moveVector[1] > 0 && moveVector[0] == 0) {
        return -45;
    }

    return -22;
}

static void UI_PlayerAngles(playerInfo_t *pi, vec3_t legs[3], vec3_t torso[3], vec3_t head[3])
{
    vec3_t legsAngles, torsoAngles, headAngles;
    float dest;
    float adjust;

    VectorCopy(pi->viewAngles, headAngles);
    headAngles[YAW] = AngleMod(headAngles[YAW]);
    VectorClear(legsAngles);
    VectorClear(torsoAngles);

    if ((pi->legsAnim & ~ANIM_TOGGLEBIT) != LEGS_IDLE
        || (pi->torsoAnim & ~ANIM_TOGGLEBIT) != TORSO_STAND) {
        pi->torso.yawing = qtrue;
        pi->torso.pitching = qtrue;
        pi->legs.yawing = qtrue;
    }

    adjust = UI_MovedirAdjustment(pi);
    legsAngles[YAW] = headAngles[YAW] + adjust;
    torsoAngles[YAW] = headAngles[YAW] + 0.25 * adjust;

    UI_SwingAngles(torsoAngles[YAW], 25, 90, SWINGSPEED, &pi->torso.yawAngle, &pi->torso.yawing);
    UI_SwingAngles(legsAngles[YAW], 40, 90, SWINGSPEED, &pi->legs.yawAngle, &pi->legs.yawing);

    torsoAngles[YAW] = pi->torso.yawAngle;
    legsAngles[YAW] = pi->legs.yawAngle;

    if (headAngles[PITCH] > 180) {
        dest = (-360 + headAngles[PITCH]) * 0.75;
    } else {
        dest = headAngles[PITCH] * 0.75;
    }
    UI_SwingAngles(dest, 15, 30, 0.1, &pi->torso.pitchAngle, &pi->torso.pitching);
    torsoAngles[PITCH] = pi->torso.pitchAngle;

    AnglesSubtract(headAngles, torsoAngles, headAngles);
    AnglesSubtract(torsoAngles, legsAngles, torsoAngles);
    AnglesToAxis(legsAngles, legs);
    AnglesToAxis(torsoAngles, torso);
    AnglesToAxis(headAngles, head);
}

float UI_MachinegunSpinAngle(playerInfo_t *pi)
{
    int delta;
    float angle;
    float speed;
    int torsoAnim;

    delta = dp_realtime - pi->barrelTime;
    if (pi->barrelSpinning) {
        angle = pi->barrelAngle + delta * SPIN_SPEED;
    } else {
        if (delta > COAST_TIME) {
            delta = COAST_TIME;
        }

        speed = 0.5 * (SPIN_SPEED + (float)(COAST_TIME - delta) / COAST_TIME);
        angle = pi->barrelAngle + delta * speed;
    }

    torsoAnim = pi->torsoAnim & ~ANIM_TOGGLEBIT;
    if (torsoAnim == TORSO_ATTACK2) {
        torsoAnim = TORSO_ATTACK;
    }
    if (pi->barrelSpinning == !(torsoAnim == TORSO_ATTACK)) {
        pi->barrelTime = dp_realtime;
        pi->barrelAngle = AngleMod(angle);
        pi->barrelSpinning = !!(torsoAnim == TORSO_ATTACK);
    }

    return angle;
}

qboolean UI_RegisterClientModelname(playerInfo_t *pi, const char *modelSkinName)
{
    char modelName[MAX_QPATH];
    char skinName[MAX_QPATH];
    char filename[MAX_QPATH];
    clientInfo_t ci;
    char *slash;
    qboolean ok;

    (void)filename;
    if (!modelSkinName[0]) {
        return qfalse;
    }

    Q_strncpyz(modelName, modelSkinName, sizeof(modelName));

    slash = strchr(modelName, '/');
    if (!slash) {
        Q_strncpyz(skinName, "default", sizeof(skinName));
    } else {
        Q_strncpyz(skinName, slash + 1, sizeof(skinName));
        *slash = 0;
    }

    memset(&ci, 0, sizeof(ci));
    if (cls.cgameStarted) {
        Q_strncpyz(ci.modelName, modelName, sizeof(ci.modelName));
        Q_strncpyz(ci.skinName, skinName, sizeof(ci.skinName));
        ok = CG_ScanForExistingClientInfo(&ci);
    } else {
        cgs[0] = 0;
        cgs[7] = 0;
        ok = CG_RegisterClientModelname(&ci, modelName, skinName, 0);
    }
    if (!ok) {
        return qfalse;
    }

    pi->headModel = ci.headModel;
    pi->headSkin = ci.headSkin;
    pi->torsoModel = ci.torsoModel;
    pi->torsoSkin = ci.torsoSkin;
    pi->legsModel = ci.legsModel;
    pi->legsSkin = ci.legsSkin;
    pi->sounds[0] = ci.sounds[MAX_CUSTOM_SOUNDS - 1];
    pi->sounds[1] = ci.announceSound;
    pi->sounds[2] = ci.winsSound;
    Com_Memcpy(pi->animations, ci.animations, sizeof(pi->animations));
    return qtrue;
}

static void UI_PlayerInfo_SetWeapon(playerInfo_t *pi, int weaponNum)
{
    gitem_t *item;
    char path[MAX_QPATH];

tryagain:
    pi->lastWeapon = weaponNum;
    pi->weapon = weaponNum;
    pi->currentWeapon = weaponNum;
    pi->realWeapon = weaponNum;
    pi->pendingWeapon = -1;
    pi->weaponTimer = 0;
    pi->weaponModel = 0;
    pi->barrelModel = 0;
    pi->flashModel = 0;

    if (weaponNum == WP_NONE) {
        return;
    }

    for (item = bg_itemlist + 1; item->classname; item++) {
        if (item->giType != IT_WEAPON) {
            continue;
        }
        if (item->giTag == weaponNum) {
            break;
        }
    }

    if (item->classname) {
        pi->weaponModel = RE_RegisterModel(item->world_model[0], 0);
    }

    if (pi->weaponModel == 0) {
        if (weaponNum == WP_MACHINEGUN) {
            weaponNum = WP_NONE;
            goto tryagain;
        }
        weaponNum = WP_MACHINEGUN;
        goto tryagain;
    }

    if (weaponNum == WP_MACHINEGUN || weaponNum == WP_GAUNTLET || weaponNum == WP_BFG) {
        strcpy(path, item->world_model[0]);
        COM_StripExtension(path, path);
        strcat(path, "_barrel.md3");
        pi->barrelModel = RE_RegisterModel(path, 0);
    }

    strcpy(path, item->world_model[0]);
    COM_StripExtension(path, path);
    strcat(path, "_flash.md3");
    pi->flashModel = RE_RegisterModel(path, 0);

    switch (weaponNum) {
    case WP_GAUNTLET:
        MAKERGB(pi->flashDlightColor, 0.6, 0.6, 1);
        break;

    case WP_MACHINEGUN:
        MAKERGB(pi->flashDlightColor, 1, 1, 0);
        break;

    case WP_SHOTGUN:
        MAKERGB(pi->flashDlightColor, 1, 1, 0);
        break;

    case WP_GRENADE_LAUNCHER:
        MAKERGB(pi->flashDlightColor, 1, 0.7, 0.5);
        break;

    case WP_ROCKET_LAUNCHER:
        MAKERGB(pi->flashDlightColor, 1, 0.75, 0);
        break;

    case WP_LIGHTNING:
        MAKERGB(pi->flashDlightColor, 0.6, 0.6, 1);
        break;

    case WP_RAILGUN:
        MAKERGB(pi->flashDlightColor, 1, 0.5, 0);
        break;

    case WP_PLASMAGUN:
        MAKERGB(pi->flashDlightColor, 0.6, 0.6, 1);
        break;

    case WP_BFG:
        MAKERGB(pi->flashDlightColor, 1, 0.7, 1);
        break;

    case WP_GRAPPLING_HOOK:
        MAKERGB(pi->flashDlightColor, 0.6, 0.6, 1);
        break;

    default:
        MAKERGB(pi->flashDlightColor, 1, 1, 1);
        break;
    }
}

void UI_PlayerInfo_SetModel(playerInfo_t *pi, const char *model)
{
    int *p;

    memset(pi, 0, sizeof(*pi));
    UI_RegisterClientModelname(pi, model);
    pi->weapon = WP_NONE;
    pi->currentWeapon = WP_NONE;
    pi->lastWeapon = WP_NONE;
    pi->pendingWeapon = -1;
    pi->newModel = qtrue;
    p = &uiPlayerModelId;
    /* Redundant copies: reusing model keeps the id in r5, as on the disc. */
    model = (const char *)(long)*p;
    pi->id = (int)(long)model;
}

void UI_PlayerInfo_SetInfo(playerInfo_t *pi, int legsAnim, int torsoAnim, vec3_t viewAngles,
                           vec3_t moveAngles, int weaponNumber, qboolean chat)
{
    int currentAnim;
    int weaponNum;

    (void)chat;
    if (viewAngles) {
        VectorCopy(viewAngles, pi->viewAngles);
    }

    if (moveAngles) {
        VectorCopy(moveAngles, pi->moveAngles);
    }

    if (pi->newModel) {
        pi->newModel = qfalse;

        jumpHeight = 0;
        pi->pendingLegsAnim = 0;
        UI_ForceLegsAnim(pi, legsAnim);
        pi->legs.yawAngle = pi->viewAngles[YAW];
        pi->legs.yawing = qfalse;

        pi->pendingTorsoAnim = 0;
        UI_ForceTorsoAnim(pi, torsoAnim);
        pi->torso.yawAngle = pi->viewAngles[YAW];
        pi->torso.yawing = qfalse;

        if (weaponNumber != -1) {
            UI_PlayerInfo_SetWeapon(pi, weaponNumber);
        }

        return;
    }

    if (weaponNumber == -1) {
        pi->pendingWeapon = -1;
        pi->weaponTimer = 0;
    } else if (weaponNumber != WP_NONE) {
        pi->pendingWeapon = weaponNumber;
        pi->weaponTimer = dp_realtime + UI_TIMER_WEAPON_DELAY;
    }
    weaponNum = pi->lastWeapon;
    pi->weapon = weaponNum;

    if (torsoAnim == BOTH_DEATH1 || legsAnim == BOTH_DEATH1) {
        torsoAnim = legsAnim = BOTH_DEATH1;
        pi->weapon = pi->currentWeapon = WP_NONE;
        UI_PlayerInfo_SetWeapon(pi, pi->weapon);

        jumpHeight = 0;
        pi->pendingLegsAnim = 0;
        UI_ForceLegsAnim(pi, legsAnim);

        pi->pendingTorsoAnim = 0;
        UI_ForceTorsoAnim(pi, torsoAnim);

        return;
    }

    currentAnim = pi->legsAnim & ~ANIM_TOGGLEBIT;
    if (legsAnim != LEGS_JUMP && (currentAnim == LEGS_JUMP || currentAnim == LEGS_LAND)) {
        pi->pendingLegsAnim = legsAnim;
    } else if (legsAnim != currentAnim) {
        jumpHeight = 0;
        pi->pendingLegsAnim = 0;
        UI_ForceLegsAnim(pi, legsAnim);
    }

    if (torsoAnim == TORSO_STAND || torsoAnim == TORSO_STAND2) {
        if (weaponNum == WP_NONE || weaponNum == WP_GAUNTLET) {
            torsoAnim = TORSO_STAND2;
        } else {
            torsoAnim = TORSO_STAND;
        }
    }

    if (torsoAnim == TORSO_ATTACK || torsoAnim == TORSO_ATTACK2) {
        if (weaponNum == WP_NONE || weaponNum == WP_GAUNTLET) {
            torsoAnim = TORSO_ATTACK2;
        } else {
            torsoAnim = TORSO_ATTACK;
        }
        pi->muzzleFlashTime = dp_realtime + UI_TIMER_MUZZLE_FLASH;
    }

    currentAnim = pi->torsoAnim & ~ANIM_TOGGLEBIT;

    if (weaponNum != pi->currentWeapon || currentAnim == TORSO_RAISE || currentAnim == TORSO_DROP) {
        pi->pendingTorsoAnim = torsoAnim;
    } else if ((currentAnim == TORSO_GESTURE || currentAnim == TORSO_ATTACK) && (torsoAnim != currentAnim)) {
        pi->pendingTorsoAnim = torsoAnim;
    } else if (torsoAnim != currentAnim) {
        pi->pendingTorsoAnim = 0;
        UI_ForceTorsoAnim(pi, torsoAnim);
    }
}

/* Loads the weapon models from machinegun to BFG and the weapon-change sound once per UI session, so the player
   previews do not stall. */
qboolean UI_PrecacheWeapons(void)
{
    playerInfo_t pi;
    int mode;
    int i;

    if (uiWeaponsLoadedSession == uiLoadCount) {
        return qfalse;
    }
    memset(&pi, 0, sizeof(pi));
    mode = RE_SetResourceTag(3);
    FS_LoadZipFile("models/weapons2/weapons.zip");
    for (i = WP_MACHINEGUN; i <= WP_BFG; i++) {
        UI_PlayerInfo_SetWeapon(&pi, i);
    }
    weaponChangeSound = S_RegisterSound("sound/weapons/change.adp");
    FS_UnloadZipFile("models/weapons2/weapons.zip");
    RE_SetResourceTag(mode);
    uiWeaponsLoadedSession = uiLoadCount;
    return qtrue;
}

int UI_PlayerModelId(int next)
{
    if (next) {
        uiPlayerModelId++;
    }
    return uiPlayerModelId;
}

void UI_DrawPlayer(playerInfo_t *pi)
{
    refEntity_t legs;
    refEntity_t torso;
    refEntity_t head;
    refEntity_t gun;
    refEntity_t barrel;
    refEntity_t flash;
    vec3_t angles;
    int renderfx;

    if (!pi->legsModel || !pi->torsoModel || !pi->headModel || !pi->animations[0].numFrames) {
        return;
    }

    if (pi->pendingWeapon != -1 && dp_realtime > pi->weaponTimer) {
        pi->weapon = pi->pendingWeapon;
        pi->lastWeapon = pi->pendingWeapon;
        pi->pendingWeapon = -1;
        pi->weaponTimer = 0;
        if (pi->currentWeapon != pi->weapon && !pi->chat) {
            S_StartLocalSound(weaponChangeSound, 0);
        }
    }

    memset(&legs, 0, sizeof(legs));
    memset(&torso, 0, sizeof(torso));
    memset(&head, 0, sizeof(head));

    UI_PlayerAngles(pi, legs.axis, torso.axis, head.axis);

    UI_PlayerAnimation(pi, &legs.oldframe, &legs.frame, &legs.backlerp,
                       &torso.oldframe, &torso.frame, &torso.backlerp);

    renderfx = RF_LIGHTING_ORIGIN | RF_NOSHADOW;

    legs.hModel = pi->legsModel;
    legs.customSkin = pi->legsSkin;

    VectorCopy(pi->origin, legs.origin);

    VectorCopy(pi->origin, legs.lightingOrigin);
    legs.renderfx = renderfx;
    VectorCopy(legs.origin, legs.oldorigin);

    RE_AddRefEntityToScene(&legs);

    torso.hModel = pi->torsoModel;
    torso.customSkin = pi->torsoSkin;

    VectorCopy(pi->origin, torso.lightingOrigin);

    UI_PositionRotatedEntityOnTag(&torso, &legs, pi->legsModel, "tag_torso");

    torso.renderfx = renderfx;

    RE_AddRefEntityToScene(&torso);

    head.hModel = pi->headModel;
    head.customSkin = pi->headSkin;

    VectorCopy(pi->origin, head.lightingOrigin);

    UI_PositionRotatedEntityOnTag(&head, &torso, pi->torsoModel, "tag_head");

    head.renderfx = renderfx;

    RE_AddRefEntityToScene(&head);

    if (pi->currentWeapon != WP_NONE) {
        memset(&gun, 0, sizeof(gun));
        gun.hModel = pi->weaponModel;
        VectorCopy(pi->origin, gun.lightingOrigin);
        UI_PositionEntityOnTag(&gun, &torso, pi->torsoModel, "tag_weapon");
        gun.renderfx = renderfx;
        RE_AddRefEntityToScene(&gun);
    }

    if (pi->realWeapon == WP_MACHINEGUN || pi->realWeapon == WP_GAUNTLET || pi->realWeapon == WP_BFG) {
        memset(&barrel, 0, sizeof(barrel));
        VectorCopy(pi->origin, barrel.lightingOrigin);
        barrel.renderfx = renderfx;

        barrel.hModel = pi->barrelModel;
        angles[YAW] = 0;
        angles[PITCH] = 0;
        angles[ROLL] = UI_MachinegunSpinAngle(pi);
        if (pi->realWeapon == WP_GAUNTLET || pi->realWeapon == WP_BFG) {
            angles[PITCH] = angles[ROLL];
            angles[ROLL] = 0;
        }
        AnglesToAxis(angles, barrel.axis);

        UI_PositionRotatedEntityOnTag(&barrel, &gun, pi->weaponModel, "tag_barrel");

        RE_AddRefEntityToScene(&barrel);
    }

    if (dp_realtime <= pi->muzzleFlashTime) {
        if (pi->flashModel) {
            memset(&flash, 0, sizeof(flash));
            flash.hModel = pi->flashModel;
            VectorCopy(pi->origin, flash.lightingOrigin);
            UI_PositionEntityOnTag(&flash, &gun, pi->weaponModel, "tag_flash");
            flash.renderfx = renderfx;
            RE_AddRefEntityToScene(&flash);
        }

        if (pi->flashDlightColor[0] || pi->flashDlightColor[1] || pi->flashDlightColor[2]) {
            RE_AddDynamicLightToScene(flash.origin, 200 + (rand() & 31), pi->flashDlightColor[0],
                                      pi->flashDlightColor[1], pi->flashDlightColor[2]);
        }
    }
}
