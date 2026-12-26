# Recovery history

What each unit needed to match, and the dated logs of the work. For the method, see the [recovery guide](recovery.md).

Offsets, section addresses, differences from id's source, and the source forms each unit needed. Entries aren't in date order. One marked Partial, Open or Next lead was open when it was written; [recovery.md](recovery.md) has the later status. Paths under `build/` are local scratch files.

## Session log 2026-12-16

Matched with R13 `-speed` and promoted, each in its own file under `src/qcommon/`: `Q_strrchr` 0x5bfbe, `COM_SkipPath` 0x5baea, `COM_StripExtension` 0x5bb08, `ShortSwap` 0x5bb80 and `Info_NextPair` 0x5c390. `src/qcommon/q_shared.c` now replaces these files. Names are inferred from behavior and neighbors. `Info_NextPair` splits one `\key\value` pair and advances the caller's cursor.

Leads came from `tools/dev/leaves.py`: BSR targets and MOV.L/JSR targets serve as function starts, and spans without pool loads, calls or FPU words that end in RTS plus padding are leaf candidates.

Partial: 0x5bdd4 (124 bytes) is a printable-string copier with signature `(in, size, out)` that skips leading colour codes and control bytes, then copies printable bytes while skipping `^X` pairs. The best candidate keeps a local cursor and a local copy of the size, uses `for (;;)` for the first loop and an explicit `if (s[1] == '^') break;`. It leaves 10 differing words: SHC puts the output cursor in R12 and the constant 1 in R13, the disc has the reverse, and the 127 constant uses R3 not R2. Declaration and assignment order did not change this.

Second batch: `BG_AddPredictableEventToPlayerstate` 0x485fe (name inferred from its place among bg_misc.c string leads and from the two-slot event ring at struct offsets 108..127), plus unnamed `fn_8c0ae066`, `fn_8c075526`, `fn_8c0ab074` and `fn_8c020412`. The XOR loop needs `unsigned char *` to get MULU.W. The path converter needs a local cursor copied from the argument.

Partial: 0x745a4 (68 bytes) is a selection sort over 8-byte `{unsigned key; int value}` records between two inclusive pointers, moving the largest key to the end. Plain field swaps and struct assignment both miss: the disc hoists `lo + 1` into R13 and swaps the second word through explicit `+4` pointers.

Scanner false starts: 0x76204, 0x9de24, 0x13072, 0x14916 and 0x44c7c are tails of larger functions reached by BSR, not functions.

Third batch, from `tools/dev/leaves2.py` (leaves that may use the FPU or private constant pools): `src/qcommon/axis.c` held the adjacent `AxisClear`, `AxisCopy` and `ProjectPointOnPlane` at 0x5b358 as one 266-byte section, and `AddPointToBounds` sits at 0x5b6c4. `src/qcommon/q_math.c` now holds all four. The projection scales by the inverse squared normal length twice, so it is exact only for unit normals; the host test uses one.

## Linking imports and string sections

`tools/compiler.py` reads SHC's import list (record 0x8c) and its 32-bit absolute fixups (record 0xa0). Each fixup that SHC writes is an 18-byte entry whose kind byte is 02 for an import or 00 for a section. The reader accepts one `P` section and optional `C`, `D` and `B` sections. SHC leaves up to three alignment bytes unwritten before a pool or string; they are filled with zeros. Linking adds each bound address to the addend that SHC left in the slot.

Data fixups: C and D sections may carry the same 32-bit fixups as P (to an import, to a data section as `$C`, `$D` or `$B`, or to `$P` for a function of the unit). The reader returns each fixup as (section, offset, target) and `spans` links every section with its own fixups before the comparison. `probe` reads bindings from P first and follows fixups into each data section once its address is known; a section that no fixup places is an error unless `--section` gives its address. Global data that the unit defines is exported as `"D+0x8"` (section and offset) and binds like a code export. SHC writes the zero tail of a table as a fill record (header 0xc0, offset, count, one pattern byte); the reader accepts only a one-byte pattern.

Alignment rule: SHC assembles a section at offset 0 and the linker places it on a 4-byte boundary, so a unit that has a literal pool must start 4-aligned.

Partial: the q_shared string helpers from 0x5be50 to 0x5c148 (two DC-only text helpers, the ascii tests, `Q_strrchr`, `Q_strncpyz`, `Q_stricmpn`, `Q_strncmp`, `Q_stricmp`, `Q_strlwr`, `Q_strupr`, `Q_strcat`, then a pool) form the nearest aligned span. `build/qspan_best.c` reproduces sizes and most code. `Q_strncpyz` matches with `destsize--; if (destsize >= 0) { strncpy(...); dest[destsize] = 0; }`, and the case converters need an `int c` temporary. The remaining differences are register choice in the two helpers at 0x5be50 (word wrap through `Q_strncpyz`) and 0x5beae (character filter by flag bits): the disc skips R14 in the first and R12 in the second, as if one more variable had been allocated and later removed.

First linked match: `fn_8c02a540` at 0x1a540, now AAS_InitReachability in `src/botlib/aas_reach.c`. It reads and writes fields at 0x0, 0xd4, 0xe4 and 0x10c of the AAS world global at 0x8c156df8. It starts directly after a literal pool, and `tools/dev/callers.py` found no MOV.L or BSR caller. `tools/dev/groups.py` lists 4-aligned groups that end in a literal pool, as further candidates.

Linked batch: `fn_8c046740` 0x36740 (clears four fields of a structure larger than 0x1a6c8 bytes; two MOV.L callers), `fn_8c09fd20` 0x8fd20 and `fn_8c0531d8` 0x431d8. 0x8c0745da and 0x8c074632 look like an allocator and its free routine, but that is a guess.

Not C: 0x45a2c (FRCHG/FSCHG block load), 0x45b98 and 0x45c00 (FIPR vector length), 0x45c18 (cross product through post-increment loads) and 0x47964 (stack copy loop) look hand-written.

First string-section match: `FreeScript` at 0x27e5c owned its 16-byte `C` section at 0x8c0e6ca8; the whole l_script unit now replaces it. It reads `script->buffer` after freeing the script, as the disc does. `fn_8c055e60` at 0x45e60 (timed wait on a flag) needed the timer result in its own variable before the subtraction.

Multi-function unit: `src/botlib/precomp_define.c` covered 0x23fec..0x24244 (600 bytes, nine functions, two literal pools, a 2-byte string section); `src/botlib/precomp.c` now replaces it. Two findings made it match:

* `strcmp` from SHC's `<string.h>` is the builtin `_builtin_strcmp`, which calls the runtime routine `__slow_strcmp1` (0x8c0b7090, the SDK hint) and is not hoisted out of loops. Without SHC headers, `#define strcmp _builtin_strcmp` reproduces it. The host test maps it to GCC's `__builtin_strcmp`.
* SHC with `-speed` inlines a small static function and drops its body. The token free inside `PC_FreeDefine` is such a helper; writing the two statements inline gives different register allocation.

0x8c033a70 is FreeMemory.

Uninitialised data: `src/misc/group_8c03fb1c.c` was the first unit with a `B` section, the 1 KiB argument buffer of `GetArg` at 0x8c228dd4. `src/cgame/cg_main.c` now replaces it and starts with its five helpers (cvar table registration, two guarded reads through a global client pointer, a printf-style error wrapper and an argument fetcher). The error wrapper needs SHC's `va_start`, which rounds `&fmt + 4` up to a longword when it is misaligned; the file spells that out as a macro because SHC's `<stdarg.h>` is not available. Reading a field at offset 0x140 through a struct pointer, not through pointer arithmetic, gives SHC's base-in-R0 addressing.

`src/botlib/aas_flood.c` (0x144f4, 208 bytes) is a recursive AAS area flood fill plus three empty stubs. The Dreamcast `aas_area_t` keeps `areanum`, `numfaces` and `firstface` before the bounds. Taking the face address directly from `abs(...)` without a named `facenum` gives SHC's allocation. The AAS world global at 0x8c156df8 is bound as `_aasworld` everywhere.

## Bot state checks at 0x8944

- (Now part of `src/game/ai_dmq3.c`.) The range matches 336 bytes: BotIsObserver, BotIntermission, BotInLavaOrSlime, EntityIsDead, EntityIsInvisible, EntityIsShooting, EntityIsChatting.
- `level` binds to 0x8c3169d0. Evidence: 0x8c3169d0 has 60 pool references and 0x8c3169f0 (`level.time`, offset 32) has 51. `intermissiontime` is at offset 0xe94.
- The DC game code has MAX_CLIENTS 4, sizeof(playerState_t) 444 and bot_state_t.origin at 0x1314. EntityIsInvisible has no EntityCarriesFlag test.
- Callees with no confirmed name keep `fn_` names: 0x8c093844 (configstring read), 0x8c06c2aa (Info_ValueForKey candidate), 0x8c01f692 (point contents), 0x8c01cf22 (client state).

## Waypoint pool at 0x8a94

- (Now part of `src/game/ai_dmq3.c`.) The range matches 328 bytes: EntityHasQuad, BotCreateWayPoint, BotFindWayPoint, BotFreeWaypoints. The C section at 0x8c0e3be8 holds the two box vectors and the warning string.
- `botai_freewaypoints` binds to 0x8c1565a0. 0x8c01cdb8 is BotAI_Print, and PRT_WARNING is 2.
- Host test note: bot_waypoint_t holds pointers, so host tests must use a struct, not word indexes.

## Rounding mode: -round=zero

- BotGoCamp at 0x8e32 compares with 0.99. The disc pool holds 0x3f7d70a3. `-round=nearest` gives 0x3f7d70a4 for both `0.99` and `0.99f`; `-round=zero` gives 0x3f7d70a3.
- All 58 earlier symbols still match with `-round=zero`. FLAGS in `tools/compiler.py` now use it.
- (Now part of `src/game/ai_dmq3.c`.) `src/game/ai_camp.c` matched 320 bytes: BotCanAndWantsToRocketJump and BotGoCamp. The DC game code reads cvars through `cvar_t *` (bot_rocketjump at 0x8c153320, `integer` at offset 32).
- The DC BotGoCamp has no decisionmaker store and no FloatTime() term in teamgoal_time. Its random term is `rand() * 1.0f / 32767`.
- 0x8bdc..0x8dc4 (BotInitWaypoints to BotWantsToHelp) is now matched in `src/game/ai_dmq3.c`. BotWantsToRetreat calls 0x8c017dc0 with BSR, so that unit starts at 0x7dc0.

## be_aas_entity.c at 0xfba8..0x101fc

- Three units match: `src/botlib/aas_update.c` (0xfba8, 1004 bytes: AAS_UpdateEntity, AAS_EntityInfo, AAS_EntityOrigin, AAS_EntityModelindex), `src/botlib/aas_entity.c` (0xff94, 264 bytes) and `src/botlib/aas_entsize.c` (0x1009c, 352 bytes).
- aas_entity_t is 148 bytes: a 140-byte aas_entityinfo_t, then areas and leaves. aasworld fields: initialized +4, numframes +20, maxentities +0x124, entities +0x12c.
- The DC AAS_UpdateEntity has no unlink path for a NULL state.
- AAS_EntityOrigin matches only with the comma-expression VectorCopy, `((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])`. Three separate statements change the last add's operand order.
- 0x8c0b749c binds as `memset`; it sits with the other C library routines.
- The host test defines a no-op `fn_8c0919d8`, so error paths that print can run.
- `src/botlib/aas_entnext.c` (0x101fc, 376 bytes) matches AAS_InvalidateEntities, AAS_NearestEntity, AAS_BestReachableEntityArea and AAS_NextEntity. The DC file has no AAS_UnlinkInvalidEntities at this place.
- Correction: the earlier unit `fn_8c02034c` (0x1034c, 40 bytes) was the loop tail of AAS_NextEntity, not a function. Its registers came from the code before it. The unit is removed and the new unit owns those bytes.

## be_aas_main.c at 0x107e0

- `src/botlib/aas_main.c` matches 932 bytes, to 0x10b84: AAS_Error, AAS_StringFromIndex, AAS_IndexFromString, AAS_ModelFromIndex, AAS_IndexFromModel, AAS_UpdateStringIndexes, AAS_Loaded, AAS_Initialized, AAS_SetInitialized, AAS_ContinueInit, AAS_StartFrame, AAS_Time, AAS_LoadFiles and AAS_LoadMap.
- `strcpy` is SHC's `_builtin_strcpy`. It passes dest in R0 and src in R1 to `__slow_strcpy` at 0x8c0b7040.
- The DC AAS_Error has a 128-byte buffer and prints it as the format. The DC AAS_ContinueInit only calls 0x8c023636 and then AAS_SetInitialized (inlined); there is no reachability or clustering step.
- aasworld: configstrings at +0x130, CS_MODELS 48, MAX_MODELS 256, indexessetup at +0x1130.
- AAS_StartFrame calls AAS_ContinueInit with BSR, so both must be in one unit.
- 0x8c020a70 is AAS_Time.
- SHC splits a long import list: 0x0c records carry the first parts and one 0x8c record closes the list. `tools/compiler.py` joins them.
- The host test makes no stand-ins for names that a matched C unit exports, unless it skips that unit.
- `src/botlib/aas_setup.c` (0x10b84, 268 bytes) matches AAS_Setup and AAS_Shutdown. The DC defaults are maxclients "4" and maxentities "128". sizeof(aas_world_t) is 0x11d0.
- Next lead: 0x10c90 starts be_aas_move.c (trace call to 0x8c01f650, then AAS_InitSettings at 0x10d0e).

## be_aas_move.c, be_aas_file.c, be_aas_bspq3.c and be_aas_route.c

- Units: `aas_bspq3.c` (0xf650, 1368 bytes), `aas_file.c` (0x10374, 1130 bytes), `aas_move.c` (0x10c90, 8096 bytes, R11, the whole file) and `aas_route.c` (0x12c30).
- `aas_file.c` holds AAS_DumpAASData, AAS_DData and AAS_LoadAASFile. It replaces the fragment unit `fn_8c020412.c`, which was the tail of AAS_DData. Two pad bytes at 0x107de stay on the disc.
- `float _builtin_sqrtf(float);` gives FSQRT. `_builtin_sqrt` fails with "redefined". The host test maps `_builtin_sqrtf` to `__builtin_sqrtf` and links `-lm`.
- AAS_ParseBSPEntities matches only with `entdatasize = strlen(fn_8c091bda()) + 1;` and `entdata = fn_8c091bda();` as separate statements.
- AAS_FreeOldestCache needs `besttime = 2147483647`. The disc has 0x4effffff, which is 2147483647 truncated to a float; 999999999 gives 0x4e6e6b27.
- aasworld fields: unknown10c = numareas + 2, travelflagfortype[32] +0x1134, areaupdate +0x11b4, portalupdate +0x11b8, frameroutingupdates +0x11bc, reversedreachability +0x11c0, areatraveltimes +0x11c4, clusterareacache +0x11c8, portalcache +0x11cc. portalmaxtraveltimes is the separate global 0x8c15800c.
- In `aas_move.c`, VectorScale and VectorMA are block macros with their own `float scale`: `{ float scale = (s); ... }`. Nested blocks share stack space, so each macro and the gap trace overlap on the stack. A plain macro, or one `scale` for the whole function, gives other stack slots.
- AAS_PredictClientMovement uses no callee-saved register, so only the source structure matters. aas_clientmove_t has no endarea field and endcontents is a float. The trace loop handles only the enter-area event. Jump pads (128) and teleporters (256) are tested after the gap test with the area of `org`. The visualize blocks keep their vector copies but draw no line.
- 0x144f4..0x145c4 is be_aas_routealt.c. Far calls inside the route unit use a pool word that points into P itself, so `tools/compiler.py` and `tools/matching.py` accept a fixup to section P and bind it to the unit address.
- botlib: be_aas_cluster, be_aas_debug and be_aas_optimize are not in the DC build; be_aas_routealt is in aas_flood.c.
- `aas_route.c` matches the whole file, 6340 bytes to 0x144f4. Its C section is at 0x8c0e46a4.
- AAS_AreaContentsTravelFlags is an else-if chain of returns. AAS_GetAreaRoutingCache needs the comma VectorCopy.
- AAS_AreaTravelTimeToGoalArea returns int. On a NULL cache it prints "Routing Cache Freed", frees all caches and retries with a goto. It needs `cluster = &aasworld.clusters[clusternum]` in the same-cluster block, `traveltimes[...] != 0` there, the reach index as `reachabilities[...] + firstreachablearea`, and `t += portalmaxtraveltimes[portalnum]` as its own statement.
- AAS_ReachabilityFromNum needs two separate memset blocks. AAS_RandomGoalArea keeps the AAS_PointAreaNum(start) call with an empty body.

## be_aas_sample.c and be_ai_char.c

- `aas_sample.c` is exact with R11 as one unit, 0x145c4..0x15e08 (6212 bytes). AAS_TraceClientBBox and AAS_TraceAreas need `while (1)`: `for (;;)` loads the stack base into r2 where the disc has r3.
- VectorMA has the block-local `scale` here too, which keeps `fmac` with -0.125. frac is computed before the front/back tests. The trace stack holds 64 entries. AAS_AASLinkEntity has a 64 entry stack with no overflow tests.
- `ai_char.c` (0x15e08, 3980 bytes) matches the whole be_ai_char.c. Skills are int, MAX_CLIENTS is 16 and there is no PC_SetBaseFolder. bot_character_t is 716 bytes with 80 characteristics.
- BotLoadCharacter loads only skills 1 and 4 for interpolation and does not call BotDumpCharacter.
- Characteristic_String matches only when strncpy takes an unsigned size. With an int size SHC shares `size - 1` between the call and the store.

## be_ai_chat.c

- `ai_chat.c` (0x16d94, 12772 bytes) matches the whole be_ai_chat.c. The C section starts at 0x8c0e4c34.
- The DC chat state has no `client` field and is 0xb8 bytes. BotEnterChat calls EA_SayTeam (0x8c032faa) or EA_Say (0x8c032f88) directly. BotSetupChatAI loads only the synonyms and the match templates.
- NULL is `(void *)0`. A plain `0` stored to two pointers gives a different register allocation in BotReplyChat.
- BotLoadMatchPieces keeps the upstream `token.intvalue < 0` check on an unsigned value. SHC emits a test of a zero register for it, so the check must stay. The host test now uses `-Wno-type-limits` for this.
- The host test treats `sprintf` as a libc name, as it does `memset`.

## be_aas_reach.c

- `aas_reach.c` (0x19f78, 1520 bytes) holds the whole DC be_aas_reach.c. It replaces the old `fn_8c02a540` unit, which is AAS_InitReachability. The DC file has no reachability computation.
- AAS_BestReachableLinkArea expands AAS_AreaGrounded inline, although the function comes later in the file. `#pragma inline(AAS_AreaGrounded)` after its prototype gives this. The host test uses `-Wno-unknown-pragmas`.
- AAS_BestReachableLinkArea has no AAS_AreaReachability call in its second loop. AAS_AASLinkEntity (0x8c025c26) takes three arguments.
- The aas_reach.c world struct has pointers before `numareas`, so the host test reads it through a mirrored struct and not through word offsets.

## be_ai_gen.c and be_ai_goal.c

- `ai_gen.c` (0x1a568, 496 bytes) matches be_ai_gen.c. GeneticSelection keeps the unused `select = random() * sum`, so the rand call stays.
- `ai_goal.c` (0x1a758, 7380 bytes) matches be_ai_goal.c. It ends at 0x1c42c, where be_ai_move.c starts with BotAllocMoveState.
- The DC goal code is older than 1.32: MAX_AVOIDGOALS is 64, levelitem_t has notteam/notfree/notsingle ints and no flags, and there is no Log_Write. BotInitLevelItems skips entities with spawnflags bit 1 and uses AAS_DropToFloor.
- iteminfo_t has name[80] and model[80] (236 bytes). The default max_iteminfo is "35".
- FreeLevelItem is expanded inline in BotUpdateEntityItems; `#pragma inline(FreeLevelItem)` gives this.
- In BotUpdateEntityItems the level item loop must use `if (modelindex differs) continue;`. The nested `if` form moves the literal pool and turns the loop guard into a branch.

## be_ai_move.c

- `ai_move.c` (0x1c42c, 21644 bytes) matches be_ai_move.c.
- VectorMA and VectorScale copy the scale into a float temporary before use. With a plain macro, SHC folds `-3` into an fsub; the disc loads -3.0 into fr0 for fmac.
- sv_maxstep (0x8c158988), sv_maxbarrier (0x8c15898c) and sv_gravity (0x8c158990) are float globals set from LibVarValue, not libvar pointers.
- crandom() must be written `2.0f * random() - 1` to give the disc fmac with -1.
- BotGetReachabilityToGoal has no entnum or avoid spot arguments, and bot_moveresult_t is 52 bytes.
- GrappleState declares `grapplemodelindex` before `laserhook`; the other order gives section B two addresses.
- The DC build has no BFGJUMP travel: BotTravel_BFGJump only clears the result, and the switches have no BFGJUMP case.
- The host test maps `_builtin_fabsf` to `__builtin_fabsf`, as it does for sqrtf.

## be_ai_weap.c

- `ai_weap.c` (0x218b8, 2008 bytes) matches be_ai_weap.c.
- max_weaponinfo and max_projectileinfo default to "10". LoadWeaponConfig has no PC_SetBaseFolder call.
- 0x8c032ac6 is FuzzyWeight and 0x8c032ade is FuzzyWeightUndecided; be_ai_goal uses the second.

## be_ai_weight.c

- `src/botlib/ai_weight.c` is 0x22090..0x22f88 (3832 bytes), exact with R11. With R13, FuzzyWeightUndecided_r differs ([fr0 fmac class](#shc-51-r11-and-the-fr0-fmac-class)).

## be_ea.c

- `ea.c` (0x22f88, 984 bytes) matches be_ea.c.
- The DC action flags differ: ATTACK 1, USE 2, RESPAWN 4, JUMP and MOVEUP 8, CROUCH and MOVEDOWN 16, MOVEFORWARD 32, MOVEBACK 64, MOVELEFT 128, MOVERIGHT 256, DELAYEDJUMP 512, TALK 1024, GESTURE 2048, WALK 4096. There is no EA_Tell or EA_Action.
- bot_input_t is 40 bytes. botinputs is 0x8c159028; botlibglobals.maxclients is 0x8c159034.

## be_interface.c

- `interface.c` (0x23360, 896 bytes) matches the DC be_interface.c.
- botlibglobals is 0x8c15902c (botlibsetup, maxentities, maxclients, time) and bot_developer follows it at 0x8c15903c.
- Export_BotLibSetup has no logging, timing or defines. Export_BotLibShutdown returns no value when the library is not set up, so the host test uses -Wno-return-type.
- fn_8c033524 adds a global define and always returns 0. fn_8c0336b4 and fn_8c0336ba only call fn_8c03396c (botzone setup) and fn_8c033988.

## l_libvar.c

- `libvar.c` (0x236e0, 650 bytes) matches l_libvar.c without changes. libvarlist is 0x8c159040.
- 0x8c0339ea is GetMemory.

## l_memory.c

- `memory.c` (0x2396c, 344 bytes) matches the DC l_memory.c. It allocates from two zones; g_8c159044 is the 0x133333-byte "botzone" and g_8c159048 is the "botroute" zone (at most 0x100000 bytes), made on first use.
- GetHunkMemory and the route allocator store the result in a local before return; `return f(x);` gives a tail call that the disc does not have.

## l_precomp.c

- `precomp.c` (0x23ac4, 11856 bytes) is all of l_precomp.c and replaces an earlier, partial `precomp.c` and `directive_endif.c`. Later functions call PC_AddDefineToHash and other early ones with `bsr`, so the file is one unit. The DC token_t is 100 bytes (64-byte string), script_t and source_t use 64-byte names, and messages use a 128-byte buffer.
- Data: the builtin template (5 entries, 0x124 bytes into the C section at 0x8c0e5ff8) and the `directives` and `dollardirectives` tables (D section 0x8c0fff74, two arrays of 20). Exports list the two tables as `"D+0x0"` and `"D+0xa0"`.
- DC differences from the GPL source: PC_PrintDefineHashTable is empty; PC_ExpandBuiltinDefine has no __DATE__/__TIME__ cases and returns the address of a local token; PC_RemoveAllGlobalDefines sets globaldefines to NULL; PC_EvaluateTokens has no P_INC/P_DEC case and no divide-by-zero checks; PC_ReadToken does not merge adjacent strings; the allocation messages read "out value space" and "out operator space"; evalfloat uses the FABS builtin.
- Host build: a `__GNUC__`-only pragma silences the dangling local token and the full-buffer strncat. `(void)` casts, a fall-through comment and `(int)`/`(float)` casts for abs/fabs keep the SHA-256 unchanged.

## l_script.c

- `script.c` (0x26914, 5536 bytes) is all of l_script.c and replaces `freescript.c`. It defines `default_punctuations` (D section at 0x8c1000b4, 636 bytes, string pointers into its C section at 0x8c0e6964). Its exports list it as `"D+0x0"`.
- The DC PS_ReadNumber copies the first digit before the loop test, checks `len >= MAX_TOKEN` and keeps the old `c == 'l' || c == 'L' && ...` precedence for the suffixes.
- With the table defined in the unit, SHC merges the `"-"` of ReadSignedFloat/ReadSignedInt with the table's `"-"` itself, as on the disc.
- The host build needs `float *floatvalue` in NumberValue and explicit parentheses for the old `'l'`/`'u'` suffix tests; the SHA-256 does not change.

## l_struct.c and strlen

- `struct.c` (0x27eb4, 2024 bytes) matches the upstream l_struct.c. Its writer calls fn_8c054e86 (fp, fmt, ...) in place of fprintf.
- `src/misc/strlen.c` (0xa77bc, 16 bytes) is the runtime strlen.

## cg_consolecmds.c

- `src/cgame/consolecmds.c` (0x2869c, 872 bytes) is the DC console command file: tcmd, !tell_target, !tell_attacker, !who, !say1..!say4 and CG_InitConsoleCommands. Its 19-entry `commands` table is the D section at 0x8c100330 and holds NULL handlers for server commands; every entry goes through Cmd_AddCommand (fn_8c06cf38).
- Tells go through fn_8c04d614 to the first local client (of four, stride 0xcc0 at g_8c232be0 + 0x9e790) whose state is 9. !who prints the four cgs.clientinfo entries (stride 0x364 at g_8c17d7a0 + 0x1984); SHC unrolls that loop only with an if/else for the name.
- The handler names are guesses after the GPL file, which has no split-screen commands. `cmd[4] != '\0'` and the `(unsigned int)i` loop test are needed for exact code.

## g_utils.c

- `g_utils.c` (0x59524, 2216 bytes) matches the DC g_utils.c. gentity_t is 0x318 bytes, gclient_t is 0x2c0 bytes and MAX_CLIENTS is 4. level is at 0x8c3169d0 with the upstream field order.
- The DC file has no G_EntitiesFree, no target shader remap in G_UseTargets and no entity dump in G_Spawn. The static vectors of G_SetMovedir (D section) and the tv/vtos buffers (B section) link as they are.

## g_trigger.c

- `g_trigger.c` (0x58c94, 2192 bytes) matches the DC g_trigger.c. Sounds use .adp names. multi_trigger has no team checks, trigger_push_touch sets the velocity itself (with a hook free and an EV_JUMP_PAD event below 100 units/s) and SP_trigger_teleport always clears SVF_NOCLIENT.
- The game code uses `random()` as `(1.0f * rand() / 32767)` and `crandom()` as `(2.0f * random() - 1)`.
- VectorScale matches only as a block that reads the scale once: `{vec_t _s = (s); (o)[0] = (v)[0] * _s; ...}`.
- The `rts; nop` at 0x8c06942c is the dead epilogue of func_timer_use, not a function.
- gentity_t fields: r.linked 0x198, r.svFlags 0x1a0, r.contents 0x1c0, absmin 0x1c4, absmax 0x1d0, timestamp 0x274, speed 0x28c, movedir 0x290, nextthink 0x29c, think 0x2a0, touch 0x2ac, use 0x2b0, fly_sound_debounce_time 0x2c0, takedamage 0x2cc, damage 0x2d0, activator 0x2f0, noise_index 0x304, wait 0x308, random 0x30c. g_gravity is a `cvar_t *` at 0x8c316974.

## g_spawn.c

- `g_spawn.c` (0x566ec, 1992 bytes) matches with its `fields` and `spawns` tables (D section 0x8c101e74) and a B section at 0x8c3e63bc. The spawn table binds 47 SP_ functions of other game files by address.
- DC differences: G_NewString copies into a static 6 KB pool (`newStringPool`), and G_SpawnGEntityFromSpawnVars gives the strings back when the entity is not in use. G_CallSpawn skips team items outside CTF. There is no gametype filter and no gravity/dust/breath keys. The entity token reader (fn_8c066bd8) lives in the game and parses `g_8c51e4fc` with fn_8c06bbec. SP_worldspawn clears `g_8c3169cc` when g_restarted is 0.
- The game's gametype cvar pointer is `g_8c316948`, because botlib already binds `g_gametype` (0x8c158984). The host build uses `__builtin_offsetof` for FOFS.

## g_svcmds.c

- `g_svcmds.c` (0x56eb4, 756 bytes) matches the DC g_svcmds.c. It has only Svcmd_EntityList_f, ClientForString, Svcmd_ForceTeam_f and ConsoleCommand. ConsoleCommand knows entitylist, forceteam and addbot. All messages go through Com_DPrintf (0x8c0742c6).

## g_target.c

- `g_target.c` (0x571a8, 2656 bytes) matches the DC g_target.c. Speakers use .adp names, target_remove_powerups has no neutral flag and AddScore takes two arguments.
- VectorMA matches only as a block that reads the scale once, like VectorScale. The laser uses DAMAGE_NO_KNOCKBACK 8 and MOD_TARGET_LASER 21. CS_LOCATIONS is 548, level.locationLinked is at 0xebc and gclient_t.sess.sessionTeam is at 0x244.

## g_team.c

- `g_team.c` (0x57c08, 4236 bytes) matches the older DC g_team.c with its B section (`teamgame`, 8 bytes at 0x8c3e7bc4). Team-state times are floats, AddScore takes two arguments, sounds use .adp names and there is no AddTeamScore, Team_SetFlagStatus, obelisk or one-flag code.
- Team_FragBonuses has no OnSameTeam check and uses CanDamage instead of trap_InPVS. It finds the flag before the carrier and keeps the upstream v1/v1 typo. The capture sound sits inline in Team_TouchOurFlag as a `G_SoundIndex(cond ? red : blue)` call.
- Pickup_Team matches only with `return ((team == cl->sess.sessionTeam) ? Team_TouchOurFlag : Team_TouchEnemyFlag)(ent, other, team);`.
- The host test treats `strchr` as a C library routine.

## g_session.c

- `g_session.c` (0x56400, 748 bytes) matches the DC g_session.c. Sessions store six fields (no teamLeader), G_ReadSessionData scans straight into the client, and G_InitWorldSession prints nothing. In team games the team comes from the `team` key, then from a `red`/`blue` model skin, then from PickTeam.
- The skin test matches only as `if ((p = strchr(value, '/')) != NULL)` with `p + 1` passed to both Q_stricmp calls.

## g_missile.c

- `g_missile.c` (0x5358c, 3288 bytes) matches the DC g_missile.c. It runs from G_BounceMissile to fire_grapple. There are no metal-step impacts and no target_ent clears, and the rocket lives 10 s.
- The DC playerState_t has stats[16] at 0xb8, persistant[16] at 0xf8 and powerups[16] at 0x138. Accuracy hits live in `ps.persistant[PERS_ACCURACY_HITS]` (13). A plain `accuracy_hits` field at the same offset compiles with other registers.

## g_mover.c

- `g_mover.c` (0x54264, 8604 bytes) matches the older DC g_mover.c with its B section (`pushed` and `pushed_p`). It has doors, plats, buttons, trains, static, rotating, bobbing and pendulum movers. There are no rotating doors and no spectator door triggers, and sounds use .adp names.
- pushed_t keeps deltayaw as a float. G_TryPushingEntity turns entities with AngleVectors, and G_MoverPush gets the list from trap_EntitiesInBox. Use_BinaryMover reverses from `level.time - ent->s.time`, not from `s.pos.trTime`.

## g_misc.c

- `g_misc.c` (0x52f4c, 1600 bytes) matches the DC g_misc.c from SP_info_camp to SP_shooter_grenade. locateCamera has no swing-camera flag, so it never writes `s.powerups`. There is no BFG shooter.
- InitShooter calls the C library `sin` with a double M_PI, which gives the truncated float 0x40490fda. The host test treats `sin` as a C library routine.

## g_items.c

- `g_items.c` (0x50958, 4172 bytes) matches the DC g_items.c with its B section (`itemRegistered`). It runs from Pickup_Powerup to G_RunItem. The DC gitem_t is 52 bytes.
- Pickup_Powerup gives a permanent powerup (0x7fffffff) when bit 0x80000 of dmflags (the cvar at 0x8c31695c) is set and bit 0x8 of svFlags is clear. Its denied-reward loop has no team check and sets PERS_REWARD_COUNT and PERS_REWARD.
- ClearRegisteredItems falls through into RegisterItem for its last call. Items have no ammo cap other than 200 and G_RunItem uses MASK_SOLID.

## g_combat.c

- `g_combat.c` (0x4fa80, 3800 bytes) matches the DC g_combat.c from AddScore to G_RadiusDamage, with the static death-animation counter as its B section (0x8c316544).
- player_die has no kill log and clamps the obituary killer to four clients (MAX_CLIENTS 4). It always sends EV_DEATH1 and has no impressive reward. Gauntlet and excellent rewards use PERS_REWARD and PERS_REWARD_COUNT.
- G_Damage has no MOD_FALLING check for the battlesuit and no accuracy code. CheckArmor calls the C library `ceil`. The host test treats `ceil` as a C library routine, and LookAtKiller keeps its unused `angles` with a `(void)` cast.

## g_main.c

- `g_main.c` (0x519a4, 5544 bytes) matches the DC g_main.c from G_Error to G_RunFrame. Its D section (0x8c101c40) is the 35-entry cvar table and its size. Its B section (0x8c316948) holds the cvar pointers, a warmup flag, `level`, `g_entities` and `g_clients`.
- The cvar table must come before the functions: SHC then emits the code strings first and merges "0", "1", "2" and "" with the table's strings, as on the disc.
- The DC build has no log file. G_LogPrintf is empty and LogExit takes no string. ExitLevel restarts the map when nextmap equals mapname. The tournament code sends commands through 0x8c06cb4e and 0x8c06cc00.
- UpdateTournamentInfo needs a separate `buflen` and never adds it to `msglen`. CheckTournament matches only with `va("%i", level.warmupTime = -1)`. CheckIntermissionExit keeps a compare of `pers.connected` with an empty body.
- tests/semantics.c uses the `level` from g_main.c.

## g_cmds.c

- `g_cmds.c` (0x4e940, 4416 bytes) matches the DC g_cmds.c from DeathmatchScoreboardMessage to ClientCommand. Its B section is the ConcatArgs buffer (0x8c316144) and its D section is the seven `gc_orders` string pointers (0x8c101c24).
- The DC build has no give, where or vote commands and no chat log. ClientCommand first matched with an empty `else if (0)` branch before the final `unknown cmd` print; without it, that draft swapped R2 and R3 in the call. The later cleanup left no dead lines in `src/game/`.
- The `gc` order check compares `(unsigned)order`, which is what the C conversion does anyway; the cast only keeps the host build free of sign-compare warnings.

## g_client.c

- `g_client.c` (0x4d1f4, 5964 bytes) matches the DC g_client.c from SP_info_player_deathmatch to ClientDisconnect. Its D section is `playerMins` and `playerMaxs` (0x8c101c0c), just before the g_cmds table.
- The DC entityState_t is 0xcc bytes (it ends at torsoAnim). entityShared_t starts with an unused entityState_t, as in id's g_public.h, so `r.linked` sits at 0x198. CopyToBodyQue's `body->s = ent->s` copies 0xcc bytes.
- clientPersistant_t has netname[32], maxHealth and an unknown int; the last two are at 0x204 and 0x240 in gclient_t. ClientUserinfoChanged fills the unknown int from the `client` userinfo key for a local client and sends it as `\client\%d` in place of `\skill\%s`.
- There is no TeamCount, TeamLeader or password check. Bodies sink 100 ms after death and unlink after 1.5 s. ClientCleanName uses NONAME, has no black-colour test and compares lengths with `==`, the second test after the copy.
- ClientSpawn caps start health at 200 and has bits of the cvar at 0x8c31695c for 150 armor (0x10000), infinite ammo (0x100000) and all registered weapons (0x40000). ClientUserinfoChanged sets a 150 handicap with bit 0x20000. None of these apply to bots.
- ClientConnect matches only with `ent->client = level.clients + clientNum; client = ent->client;`.

## g_bot.c

- `g_bot.c` (0x4c914, 2272 bytes) matches the DC g_bot.c from G_GetArenaInfoByMap to G_InitBots. The bot and arena info strings are built in: its D section holds 32 bot and 38 arena string pointers (0x8c101af4), and its C section holds their text after the code strings (0x8c0ebf50). The B section is `botBeginDelay` and a four-entry spawn queue (0x8c316120).
- There is no file loading, no minimum-player check, no bot list and no G_RemoveQueuedBotBegin. G_AddBot allocates the client slot first, picks a team only in GT_TEAM and GT_CTF, puts tournament bots on team `s` and returns quietly when a bot has no aifile.
- G_InitBots sets the frag and time limits with the cvar call at 0x8c074eba (float values). Svcmd_AddBot_f cleans the name with 0x8c06bdd4 and treats a team of `?` as empty.
- The two lookup loops need different bounds to get SHC's pointer loop: `(unsigned)n < sizeof(g_arenaInfos) / sizeof(g_arenaInfos[0])` with `!Q_stricmp(...)` for arenas, and `n < MAX_BOTS` with a `value` temporary for bots.

## g_active.c

- `g_active.c` (0x4b7e0, 4404 bytes) matches the DC g_active.c from P_DamageFeedback to ClientEndFrame. Its C section is the sound names and drop text (0x8c0ebecc); its D section is the static touch `range` (0x8c101ae8).
- G_TouchTriggers has no jump-pad prediction. When bit 0x10000 of dmflags (the cvar at 0x8c31695c) is set, ClientTimerActions gives non-bot players 2 armor a second, up to max health. Holdable item 1 teleports to a spawn point and item 2 restores max health.
- The armor regen test must be nested inside the bot and dmflag test; with `&&` SHC loads the two stats in another order.

## g_weapon.c

- `g_weapon.c` (0x59dcc, 3928 bytes) matches the DC g_weapon.c from the empty Weapon_Gauntlet to FireWeapon. Its B section (0x8c3e7d34) is `s_quadFactor`, `forward`, `right`, `up` and `muzzle`.
- This is an early version: spreads use `rand()`, ShotgunPattern ignores its seed, accuracy counts live in `ps.persistant[12]` and `[13]`, and an impressive rail sets the reward count, reward and impressive count (persistant 5, 6 and 9). There is no kamikaze, nailgun or prox launcher code.
- VectorMA and VectorScale must be the block macros with a `_s` temporary. ShotgunPattern needs the dead `oldScore` read of `persistant[PERS_SCORE]` to get the original register choice.

## q_math.c

- `src/qcommon/q_math.c` (0x5ad24, 3088 bytes) matches the DC q_math.c from rand to PerpendicularVector. It replaces the earlier axis.c and bounds.c units, because RotatePointAroundVector and AnglesToAxis reach PerpendicularVector and AngleVectors with `bsr`, so they must be one unit. Its D section (0x8c102154) is the rand seed, vec3_origin, axisDefault and bytedirs.
- rand is the ANSI LCG (seed 1, `>> 16 & 32767`). There are no colour tables, Q_rand, BoxOnPlaneSide or VectorNormalize here; VectorNormalize, CrossProduct, VectorLength and MatrixMultiply sit near 0x8c055b98.
- Sines and cosines come from `_builtin_fsca(long, float *, float *)` with degrees scaled by 65536 / 360. tests/semantics.c has a host stand-in for it.
- RotatePointAroundVector sets only `zrot[2][2]` to 1 and writes the three dst rows out by hand; AngleVectors uses `-sr * sp * cy + cr * sy` style terms without `-1 *` factors; AngleMod returns the expression directly.

## q_shared.c

- The names and C types of the character tests and comparisons are inferred. The character tests use explicit conditional returns. The comparison loops load both bytes before checking the count, and the case-insensitive loop uppercases ASCII letters only when the two bytes differ. Returning directly on a zero count, instead of breaking the loop, affected SHC's register allocation.
- `src/qcommon/q_shared.c` (0x5b934, 4612 bytes) matches the DC q_shared.c from Com_StringContains to the zone setup at 0x8c06cac2. It replaces the filter.c, skippath.c, stripext.c, shortswap.c, ascii.c, strrchr.c, compare.c and infopair.c units, because SkipWhitespace, Q_strncpyz, Q_stricmpn, Com_sprintf and Info_RemoveKey are reached with `bsr`. Its B section (0x8c3e7d68) is com_token, com_lines and the `va` and Info_ValueForKey buffers; its D section (0x8c102920) is their two indexes. Its C section starts at 0x8c0eef2c.
- Com_Filter has only `*` and `?`. COM_ParseExt reports no errors. There are three extra string filters: 0x8c06bdd4 strips colour codes and leading blanks, 0x8c06be50 wraps lines at a width and 0x8c06beae keeps the characters its flags allow.
- Loops that stop on a zero character must be written `while (1) { c = *s; if (!c) break; ... }` (or with the size test in the `while`); a `&&` loop condition gives a rotated loop. The colour filter needs a `len` copy of `size` and an explicit `break` when `s[1]` is a second `^`.
- After Info_Print the file holds a small zone allocator (`ZONE` and `FREE` block tags, 8-character zone names): Zone_Check, a stats print, a 16-byte-header alloc and free, a 32-byte-header alloc, free and realloc, and the zone setup, which reaches Q_strncpyz with `bsr`.
- The zone setup needs `size - (long)block + (unsigned long)buf` for the first block size; the allocs need `size <= rover->size` and the 32-byte alloc repeats `(byte *)rover + 32` for memset and the return.
- Q_strncpyz decrements `destsize` before the test; Info_SetValueForKey scans `tvalue` with a `char` and a pointer next to the index.

## cmd.c
- `src/qcommon/cmd.c` (0x5cb38, 1732 bytes) matches the DC cmd.c from Cbuf_Init to Cmd_Init. Its B section (0x8c3e8b6c) is cmd_wait, a 28-byte msg_t command buffer with 1024 bytes of text, an unused word, cmd_argc, cmd_argv, cmd_tokenized, cmd_functions and the Cmd_Args buffer.
- There are no exec, vstr or echo commands; Cmd_Init adds only `!help` (Cmd_List_f) and `wait`. Command names that start with `!` are public; the others are hidden unless the cvar at 0x8c3e9e18 is set, and a `\` command fails on a hidden name when that cvar is 0. Cmd_AddCommand keeps the caller's name pointer and Cmd_RemoveCommand frees only the node.
- Cmd_Args adds a space unless `i == cmd_argc`, so its result ends in a space.
- Cmd_Wait_f, Cmd_ExecuteString and Cmd_List_f must call `Cmd_Argc()` (SHC inlines it). Cmd_ExecuteString needs a `while (*prev)` loop with the match handled inside an `if` and `if (cmd->function) { cmd->function(); return; } break;`.
- 0x8c06cd94 is Cmd_ArgvBuffer; the game and cgame units called it `Argv`.

## cm_load.c

- `src/qcommon/cm_load.c` (0x5d1fc, 4740 bytes) matches the DC cm_load.c from CMod_LoadShaders to CM_ModelBounds. Its B section (0x8c3e9c98) is `cm` (188 bytes), the four trace counters, the three cvars, cmod_base, box_model, box_planes and box_brush.
- The loaders read the BSP in place with no LittleLong or LittleFloat, call 0x8c0ad838 first and allocate with 0x8c074566 (size, "map"). Shaders, submodels, nodes, leafs and planes reject an empty lump in the "funny lump size" test; leaf brushes, leaf surfaces and shaders are copied with one memcpy. Visibility ends with a call to 0x8c07d552.
- CM_LoadMap computes no checksum and sets `*checksum = 0`. It doesn't call FS_FreeFile, and it makes all three cvars CVAR_CHEAT. CM_InitBoxHull sets no `dist` and calls SetPlaneSignbits only for the negative planes; CM_TempBoxModel copies mins and maxs only into box_brush.
- CMod_LoadPatches needs `count` declared before `dv` and must read `in->shaderNum` twice.

## cvar.c

- `src/qcommon/cvar.c` (0x64a48, 2452 bytes) matches the DC cvar.c from Cvar_ValidateString to Cvar_Init. Its B section (0x8c3e9f0c) is cvar_modifiedFlags, cvar_vars, `cvar_indexes[400]`, cvar_numIndexes and the static 1024-byte buffer of Cvar_InfoString.
- The DC cvar_t is 40 bytes with no hash links. Cvar_FindVar skips a leading `\` and hides cvars without flag 0x800 unless `developer` is set; Cvar_List_f and Cvar_CommandCompletion apply the same rule.
- Two extra functions follow Cvar_InfoString: 0x8c07525c builds the userinfo of one player from the `<name><player>` cvars, and 0x8c0752d0 writes the archived cvar pairs of one player, ended by 0xff 0xff 0.
- Cvar_List_f must test `!dev` in the loop, and 0x8c0752d0 must load `cvar_vars` before the suffix and index `name[len - 1]` directly. 0x8c07525c needs a string local set by `if (!v) ... else ...`.

## common.c

- `src/qcommon/common.c` (0x64280, 1992 bytes) matches the DC common.c from Com_Printf to Com_Init. Its B section (0x8c3e9e18) holds the cvar pointers, com_frameTime, com_errorEntered, abortframe, mainzone, the two hunkUsed_t blocks and the hunk globals.
- The DC build has no journal, command line or memory dumps. Com_Printf and Com_DPrintf format into 128 bytes; Com_DPrintf runs only when the "raster" cvar is set and prefixes `^5`. Com_Error prints through Com_DPrintf and longjmps with the error code.
- The zone is 48 KB from the hunk. Z_Free skips the shared "", "0" and "1" strings. Hunk_Alloc returns the current low mark for size 0; the high side holds only temp memory.
- Com_Init installs abortframe twice and uses the second setjmp result to choose the menu (0x8c0aea14) before it enters Com_Frame, which never returns.
- Com_InitZoneMemory must spell its size `48 * 1024` with a `buf` local, or SHC expands it into Com_Init. Z_Free must call 0x8c07444e, whose expansion stops the tail call. Com_EventLoop declares bufData, buf and ev in that order.

## files.c

- `src/qcommon/files.c` (0x653dc, 4960 bytes) matches the DC files.c from FS_HashFileName to FS_InitFilesystem. It replaces the `fn_8c075526` unit, which is FS_ReplaceSeparators. Its B section (0x8c3ee198) is fsh[8], the 8-entry read cache, the six cvars, fs_searchpaths, then FS_BuildOSPath's two buffers and toggle.
- fileHandleData_t is 88 bytes with no zipFilePos or streamed fields. A pak keeps 4 search slots, made empty by FS_InitFilesystem; FS_LoadZipFile reads the whole zip with FS_ReadFile and opens it from memory. FS_ReadFile reads disc files in 2 KB sectors and caches up to 8 buffers, which FS_FreeFile reference-counts.
- FS_Write needs `unsigned` block and remaining. FS_ReadFile needs a separate `ph` pointer set by `if (!buffer) ... else ...`, no `fh` local, and `else if (!h)`. FS_FileIsInPAK needs a `pak` local. FS_UnloadZipFile needs nested ifs and `buf = (pack = search->pack)->buf`. FS_LoadZipFile declares gi, filename_inzip and file_info in that order.

## net_chan.c

- `src/qcommon/net_chan.c` (0x67ef4, 2012 bytes) matches the DC net_chan.c from NET_SendPacket to Netchan_Process. Its B section (0x8c3eefe4) is three ints (only the first is used, set by 0x8c0781a6 from 0x8c057fb0) and NET_AdrToString's buffer.
- netadr_t has the types bot, bad, loopback and ip, and every function takes it by pointer. Loopback packets go straight to 0x8c04e968 (from the server socket) or 0x8c09440e. There is no showpackets or showdrop output; the debug prints use Com_DPrintf.
- The scramble seed is `data * 3 ^ cursize * 123 ^ 0x87243987` with a 69069 generator. Scramble XORs before it transposes. Fragments carry no unsent-fragment state, and Netchan_Process sets no `bit` field.
- The netsrcString table (0x8c105da0) and its strings stay disc data, because no code references the table. BigShort (ShortSwap) must be declared `int ShortSwap(int)`, and the port compares must be written as `== ... return qtrue`.

## unzip.c

- `src/qcommon/unzip.c` (0x686d0, 13980 bytes) is the upstream unzip.c with the zlib 1.1.3 inflate code. It runs from the zip zone helpers to zcfree. Its B section (0x8c3ef030) holds the zone, its hunk buffer and the count of open zip files.
- The zone is 0x20000 bytes of temp hunk memory, made on first use. unzClose frees the zone when the last zip closes. unzOpen and unzReOpen take a FILE handle, and unzReOpen copies the 128-byte unz_s. The tmpFile fields and the Get/SetCurrentFileInfoPosition functions are not present.
- The DC computes the crc of each file and checks it in unzCloseCurrentFile. It has crc32 and get_crc_table, so the crc table (0x8c0f06b0) is in section C. inflate_set_dictionary, inflate_blocks_sync_point, inflateInit_, inflateSetDictionary, inflateSync and inflateSyncPoint are present. The two inflate_blocks helpers are not static. zmemcpy is memcpy (0x8c0b7398). inflate_blocks has no `tl = td = NULL`. zcalloc and zcfree use the zip zone.
- Zip_InitZone ends with `return;` so SHC does not inline it. unzlocal_getShort and unzlocal_getLong come before the zone helpers. SHC counts the dropped bodies of these functions when it chooses between bsr and jsr, and unzCloseCurrentFile needs bsr. SHC cannot initialize a union, so inflate_huft's word is a struct.

## cm_test.c

- `src/qcommon/cm_test.c` (0x62878, 2004 bytes) is the upstream cm_test.c from CM_PointLeafnum_r to CM_WriteAreaBits. The `rts` after CM_PointLeafnum's tail jump belongs to that function. It is not a separate empty function.
- BoxOnPlaneSide is at 0x8c055c9c. The clipMap_t layout is the same as in cm_load.c.

## cm_polylib.c

- `src/qcommon/cm_polylib.c` (0x611d8, 5792 bytes) is the upstream cm_polylib.c without pw and the winding counters. 0x8c0711d8 makes the "winding" zone from a buffer that cm_patch.c gives it. AllocWinding and FreeWinding use this zone, and AllocWinding stops with ERR_FATAL when the zone is full.
- The DC has the older bounds. WindingBounds starts at plus or minus 99999, BOGUS_RANGE is 8192, and BaseWindingForPlane scales by 8192. c_removed and the two static `dot` floats are in section B after the zone pointer.

## bg_misc.c

- `src/game/bg_misc.c` (0x48084, 2010 bytes) runs from BG_FindItemForPowerup to BG_PlayerStateToEntityState. It replaces the old bg_event.c unit. SHC puts the pool of BG_EvaluateTrajectoryDelta inside BG_PlayerStateToEntityState, so the file must be one unit.
- The item code is older. BG_CanItemBeGrabbed takes no gametype argument and always checks the CTF flags. There are no persistant powerups, IT_TEAM is 7, and an unknown type prints nothing.
- BG_PlayerStateToEntityState copies no velocity, loopSound or generic1. It always takes the last event, with no entityEventSequence. BG_TouchJumpPad and the ExtraPolate variant are not present.
- VectorMA and VectorScale must be the block macros with a `_s` temp, as in the other game units.

## sv_world.c

- `src/server/sv_world.c` (0x851b0, 3028 bytes) runs from SV_ClipHandleForEntity to SV_PointContents. It is the upstream file without capsule support: no SVF_CAPSULE, and the CM trace calls have no capsule argument.
- All prints go through Com_DPrintf (0x8c0742c6), including the sector list and the MAXCOUNT warning.

## sv_game.c

- `src/server/sv_game.c` (0x831f4, 1468 bytes) runs from SV_GameError to SV_GameCommand. There is no game VM: SV_InitGameVM calls G_InitGame directly, and SV_ShutdownGameProgs calls G_ShutdownGame and then the bot library shutdown when bot_enable is set.
- SV_GameError and SV_GamePrint come first and have no callers, because the old syscall table is gone. SV_EntityContact has no capsule argument.
- SV_GameCommand checks com_sv_running before sv.state. SHC leaves a dead `rts` after its tail jump, so the file has no extra function at 0x8c093772.

## sv_init.c

- `src/server/sv_init.c` (0x837b0, 2800 bytes) runs from SV_SetConfigstring to SV_Shutdown. SV_Startup is folded into SV_SpawnServer, and there is no SV_ChangeMaxClients or SV_ClearServer.
- SV_SpawnServer saves the bots that are connected and adds them back with `addbot` commands. It loads `maps/<map>/bsp.zip` and, with bot_enable, the aas and botfiles zips before CM_LoadMap. It runs G_RunFrame and SV_BotFrame directly.
- SHC places stack arrays and structs in reverse order of declaration, so SV_SpawnServer declares its own from systemInfo down to cmd. The bot check must be two nested ifs, or SHC shares the client address between the two tests.

## sv_main.c

- `src/server/sv_main.c` (0x842a0, 1364 bytes) runs from SV_AddServerCommand to SV_Frame. The cvar definitions are not in this unit. There are no master servers, no rcon and no out-of-band commands other than getchallenge and connect.
- SV_PacketEvent takes the sequence from the loopback path and finds the client by port only. The client loop ends with `break`, not `return`, which keeps the disc's register use.
- SV_Frame checks cl_paused, runs SV_BotFrame before the frames, and uses a fixed 50 msec frame with no sv_fps.

## sv_ccmds.c

- `src/server/sv_ccmds.c` (0x81fb4, 2036 bytes) runs from SV_GetPlayerByName to SV_AddOperatorCommands. SV_GetPlayerByName takes a slot number as well as a name, and it cleans names with fn_8c06bdd4.
- Most commands print with Com_DPrintf. The serverinfo, systeminfo and dumpuser output and the player lookup use Com_Printf. SV_ConSay_f is present but not registered.
- SV_Map_f sets bot_enable and g_gametype 2 for `spmap`, and passes a killBots flag to SV_SpawnServer. SV_MapRestart_f returns without a message when the server is not running.

## sv_client.c

- `src/server/sv_client.c` (0x827a8, 2636 bytes) runs from SV_GetChallenge to SV_ExecuteClientMessage. There are no challenges, downloads, pure checks or flood control. SV_DirectConnect always takes the first free slot and calls Com_Error when the server is full or the game rejects the client.
- SV_ExecuteClientCommand sends both `userinfo` and `disconnect` to SV_UpdateUserinfo_f, as two separate ifs. Nothing calls SV_Disconnect_f, so it must not be static, or SHC drops it.
- SV_UpdateUserinfo_f calls ClientUserinfoChanged before SV_UserinfoChanged. The client_t fields between name and deltaMessage are still unknown.

## sv_bot.c

- `src/server/sv_bot.c` (0x819d8, 1500 bytes) runs from BotImport_Print to SV_BotGetSnapshotEntity. The botlib imports are plain exported functions, not a table of pointers.
- BotImport_Print formats with Q_vsnprintf. The host build stubs that call, because its variadic arguments are not on the stack.

## sv_snapshot.c

- `src/server/sv_snapshot.c` (0x847f4, 2492 bytes) runs from SV_SendMessageToClient to SV_SendClientMessages. It has no rate control and no delta from old frames.
- SV_SendClientMessages builds bot snapshots one at a time with SV_BuildClientSnapshot. It collects the other clients in an array of four and gives them one shared snapshot, built in the frame of the first client.
- SV_WriteSnapshotToClient writes the reliable commands of every client, tagged with the client port. Then it writes one entity list, and for each client a port, the last command and a playerstate. The shared builder does not sort the entity numbers.
- The invert loops differ: the single builder uses `x = x ^ -1` and the shared builder uses `x ^= -1`. SV_SendClientSnapshot is not static, because sv_init calls it.

## cg_main.c

- `src/cgame/cg_main.c` (0x2fb1c, 5040 bytes) replaces the old group_8c03fb1c.c unit: CG_RegisterItemSounds calls ErrorDrop with BSR, so the helpers at 0x2fb1c are the start of cg_main.c. B is 1024 bytes at 0x8c228dd4, C 3371 bytes at 0x8c0e7984.
- After the helpers come the DC map loader (fn_8c03fc14, aas/bsp/texture zips), CG_RegisterItemSounds, CG_RegisterItemVisuals (moved from cg_weapons.c), CG_RegisterSounds, then CG_RegisterGraphics split into RegisterModels, RegisterGraphics and RegisterMedia (each opens its own zip), CG_RegisterClients, CG_ConfigString (fn_8c040c34), CG_StartMusic (fn_8c040c68), CG_Init and a per-client init. There is no vmMain or CG_Shutdown.
- The `giTag` test in CG_RegisterItemSounds must be a `switch`, and `zipName[64]` must come before `items[257]` in CG_RegisterMedia. cgs_t is 13636 bytes; configstrings come from g_8c232be0, with their offsets at +2296 and their text at +6392. The cvarTable names start right after the C section, so the table (0x8c100448) may belong to this file as D data.

## cg_marks.c

- `src/cgame/cg_marks.c` (0x30ecc, 1832 bytes) is the 1.17 cg_marks.c, from CG_InitMarkPolys to CG_AddMarks. Its B section (0x8c2291d4) holds cg_markPolys, then cg_activeMarkPolys, then cg_freeMarkPolys, so the declarations must come in that order.
- CG_ImpactMark adds `dir` to each fragment point (VectorAdd, not VectorCopy). VectorScale must be the block macro with a `_s` temp: the expression macro negates 20 three times and changes the register choice of the whole function.
- The DC calls the renderer directly: fn_8c084fbc takes the trap_CM_MarkFragments arguments and fn_8c086c72 the trap_R_AddPolyToScene arguments. cg_addMarks is a plain int at 0x8c228d50, cg.time is at 0x19c30 behind the `g_client` pointer, and energyMarkShader is at 0x3380 in the cgs block at 0x8c17d7a0.

## cg_ents.c

- `src/cgame/cg_ents.c` (0x2c674, 5360 bytes) is the 1.17 cg_ents.c. Its C section (101 bytes) starts at 0x8c0e709c. S_AddLoopingSound takes no velocity, plasmaBallShader is a global at 0x8c180afc and cg_simpleItems a plain int at 0x8c228d58.
- CG_CalcEntityLerpPositions interpolates only when `eType != ET_PLAYER || g_8c2d136c == 1`; g_8c2d136c is the number of local players. CG_AddPacketEntities skips the client's own entity through a `number` local. weaponInfo_t is 132 bytes and itemInfo_t 24.

## cg_event.c

- `src/cgame/cg_event.c` (0x2db64, 5324 bytes) is the 1.17 cg_event.c, from CG_PlaceString to CG_CheckEvents. Its B section (0x8c15965c) is the 32-byte CG_PlaceString buffer, and its C section starts at 0x8c0e7104.
- MAX_CLIENTS is 4. CG_CustomSound (fn_8c0415f4) takes a sound index, not a name: death 0 to 2, jump 3, pain 4 to 7, gasp 9, fall 11, taunt 12. Config string sounds go through fn_8c041626. The footstep table has two sounds per type. Names are copied with fn_8c0af84c(src, 32, 11, dest), and the print formats hold the `^7`.
- CG_Obituary sets a killer field (0x1a6bc) when the local player dies and calls fn_8c0466a4. `message2 = ""` must come after the attacker name block. CG_UseItem does not mask the event bits. CG_ItemPickup holds the pickup for 3000 ms, delays the weapon switch by 1000 ms and calls fn_8c043764(clientNum, 9). EV_NOAMMO plays noAmmoSound.
- EV_PLAYER_TELEPORT_IN calls fn_8c0466e4 for the local player's cg; with more than one local player (g_8c2d136c) it takes the pointer from cgs (0x32b4). That pointer needs a local, or SHC loads it twice.

## cg_effects.c

- `src/cgame/cg_effects.c` (0x2b920, 3412 bytes) is the 1.17 cg_effects.c, from CG_BubbleTrail to CG_GibPlayer. Its C section starts at 0x8c0e7080.
- CG_SmokePuff has no Q_random seed and no RagePro path: the rotation is `random() * 360`. CG_GibPlayer has no cg_blood or cg_gibs check. CG_Bleed reads cg_blood through the cvar_t pointer at 0x8c228d44.

## cg_players.c

- `src/cgame/cg_players.c` (0x315f4, 8560 bytes) is the 1.17 cg_players.c without CG_LoadDeferredPlayers and with a DC model cache (CG_CopyCachedModel). C is 1007 bytes at 0x8c0e8788; D holds cg_customSoundNames (13 entries) and movementOffsets at 0x8c1004dc.
- clientInfo_t is 868 bytes, with deferred at offset 124, modelName at 128, an LCD icon at 280, 13 sounds from 808, and the announce and wins sounds at 860 and 864. The cache is 4 entries of 744 bytes at cgs+0x2714; maxclients is cgs+28. CG_RegisterClientModelname takes a LOD and loads inside `lod_%d.zip`; CG_LoadClientInfo pauses the music while loading. CG_NewClientInfo resets each local cg's predictedPlayerEntity and defers only when not loading.
- The cache loops need `match = base, i = 0` and `!inUse || Q_stricmp(...)` chains; the local cg loop needs `if (!cg) continue;` or SHC unrolls it. Shadows use the int at 0x8c228d4c and trace with NULL mins/maxs.

## cg_playerstate.c

- `src/cgame/cg_playerstate.c` (0x33764, 2572 bytes) is the 1.17 cg_playerstate.c plus a DC rumble helper first (fn_8c043764, which shares CG_CheckAmmo's pool). Its C section starts at 0x8c0e8b78.
- CG_CheckAmmo plays noAmmoSound only when lowAmmoWarning was 0. attackerTime and rewardTime are time + 2000, weaponSelectTime time + 1000; v_dmg_time and damageTime are floats. CG_CheckLocalSounds calls the rumble helper (type 8) before CG_PainEvent, sets cg field 0x1a750 per reward and plays non-team lead sounds only with one local player. The warmup test needs a local `s = fn_8c040c34(CS_WARMUP)`.

## cg_servercmds.c

- `src/cgame/cg_servercmds.c` (0x36758, 2020 bytes) is the 1.17 cg_servercmds.c without CG_ParseTeamInfo, CG_SetConfigValues and CG_AddToTeamChat. Its C section starts at 0x8c0e8d88. fn_8c046740, just before it, belongs to cg_scoreboard.c: this file calls it with JSR, not BSR.
- Scores live in a global at 0x8c228d64 (numScores +4, teamScores +8, 24-byte entries from +16); CG_ParseScores needs a `score_t *` and an argument counter set before the loop. CG_ParseWarmup fills the "FIGHT!" centerprint inline. CG_MapRestart calls fn_8c046740(cg) and starts music when every local client is active. CG_ServerCommand keeps only cp, cs, print, chat, tchat, scores and map_restart; chat sounds play only with one local player.

## cg_snapshot.c

- `src/cgame/cg_snapshot.c` (0x36f3c, 1664 bytes) is the 1.17 cg_snapshot.c, from CG_ResetEntity to CG_ProcessSnapshots. Its C section starts at 0x8c0e8e38.
- The DC file drops the NULL snap checks in CG_TransitionSnapshot and the `cg.snap == NULL` check in CG_ProcessSnapshots. processedSnapshotNum is in cg (offset 4), and the snapshot traps take a local number from cg offset 12. CG_ReadNextSnapshot picks `dest` once, before its loop.
- Entity transitions run only while g_8c232bdc differs from the client field at 0x8c232be0+0x98; CG_ProcessSnapshots copies that field at the end. CG_TransitionEntity skips player and invisible entities owned by another local player (g_8c180a54) when g_8c2d136c > 1. That test must be one `&&` chain, or SHC shares the constant 1 and swaps the index registers. The currentValid clear must index cg_entities directly, not through `cent`.
- CG_SetNextSnap calls fn_8c0466e4(cg) when the followed client changes. demoPlayback is the field at 0x8c232be0+0x8cc.

## cg_predict.c

- `src/cgame/cg_predict.c` is 0x34170 to 0x34f0c (3484 bytes), from CG_BuildSolidList to CG_PredictPlayerState. B (2276 bytes at 0x8c2322f8), C (135 bytes at 0x8c0e8b88). It is exact with R11.
- R13 cannot give the CG_InterpolatePlayerState origin and velocity lines (fr0 fmac class).
- VectorScale must be the block macro with `_s`. CMD_BACKUP is 64, demoPlayback is g_8c2334ac, cgs.dmflags is cgs+8. cg_errorDecay is g_8c228d30 (value at +28), cg_showmiss g_8c228d38, cg_predictItems g_8c228d48. GetCurrentCmdNumber is fn_8c04b760(localNum), GetUserCmd fn_8c04b6e8(localNum, n, cmd), PM_UpdateViewAngles fn_8c05a888.

## cg_view.c

- `src/cgame/cg_view.c` matches 0x375bc to 0x3859c (4064 bytes), from CG_OffsetThirdPersonView to CG_DrawActiveFrame. Its D section is 24 bytes at 0x8c100690; there is no C section.
- The DC file drops the testmodel/testgun commands, CG_AddTestModel and CG_CalcVrect (the refdef is fixed at 640x480), the run/bob/fov cvars, the RagePro check and the underwater warp. The third-person view orbits during demos (`75*sin(time*0.05)`). CG_ZoomDown_f/CG_ZoomUp_f take `cg_t *`; CG_DrawActiveFrame(localClient, serverTime) sets g_client from g_8c180a54.
- CG_CalcFov needs the one-expression tail with `x` inlined into the atan2 call; a separate `x` swaps the 67.5/22.5 loads. CG_DrawActiveFrame matches only with g_8c180a54 declared as `struct { cg_t *c; } g_8c180a54[]` (records with the cg pointer first); as a plain `cg_t *[]` SHC swaps r2/r3 and fills the jsr delay slot.

## cg_scoreboard.c

- `src/cgame/cg_scoreboard.c` (0x34f0c to 0x36758, 6220 bytes) is exact with R11 and absorbs the old src/misc/fn_8c046740.c. C is 374 bytes at 0x8c0e8c10, D 192 bytes of vertex tables at 0x8c1005d0. The DC file is a rewrite with layouts for 1, 2 and 3-4 local players.
- fn_8c04504c (1 player): the handicap text is drawn at `y + 10`, not `y + 5`. With `y + 5`, the mismatch looks like a stack slot problem. `v->s = v->t = 0` as one statement and `flags` set with `if/else` gave the last slots.

## cg_draw.c

- 0x28a04 to 0x2b920 (12060 bytes) is one unit, the DC cg_draw.c, with 25 functions (cg_drawtools is not a separate file here). B is the static lagometer (1544 bytes at 0x8c159054), C starts at 0x8c0e6fc4. `src/cgame/cg_draw.c` is exact with R11.
- The name tag fn_8c0392c8 needs a dead `if (0) { color = color | 0xffffff00; }` between the two colour lines (inferred). The HUD fn_8c039baa is exact with `black = 255;` set just before the spectator test; the follow color keeps its own literal 255.
- CG_DrawStatusBar is exact when scores1, scores2, gametype, statusShader (0x33e4) and armorModel (0x32cc) are members of cgs (0x8c17d7a0), the flag shaders stay separate globals, and the active color is an `if/else`.
- Forms that fixed the status bars: a nested `if (g_client->itemPickupTime) { v = g_client->itemPickup; if (v) ... }`, a local for `powerups[i] - time` in the loop, a color local for the flag pulse, and `if/else` for y. The 3-4 player bar compares health with stats[0], not stats[6]. CG_DrawWarmup has no `default: break;` in its switch. The 2-player bar needs `y = y - 52`, the 3-4 player bar `y -= 52`.
- predictedPlayerState is at cg+0x19c4c; the attacker is its persistant[7]. Flag shaders are cgs+0x33ec/0x33f0. The weapon table is at 0x8c226d30 (132-byte stride), item icons at 0x8c22753c (24-byte stride). fn_8c038ae4 is CenterPrint. CG_Draw3DModel is at 0x8c038ca8, CG_DrawFlagModel at 0x8c038e98, CG_AddLagometerFrameInfo at 0x8c03a1a8 and CG_Draw2D at 0x8c03b7bc.

## cg_weapons.c

- `src/cgame/cg_weapons.c` is 0x3859c to 0x3b69c (12544 bytes), exact with R11; cl_cgame code follows. Its C strings run from 0x8c0e8f04.
- CG_DrawWeaponSelect (0x3a408) is a DC rewrite with 1/2/3-player sizes.
- CG_DrawWeaponSelect needs colorSel and colorHi written inline (`(int)(alpha * 255) | 0xc0c00000`) and `w = 32; h = 32;` as separate statements. CG_Tracer is in the fr0 fmac class, so it needs R11.
- The weapon commands sit at the end and take a localNum (g_8c180a54[localNum]); CG_RegisterItemVisuals lives in cg_main.c. Brass and tracer cvars are plain ints (g_8c228d54, g_8c228d60). cg_event, cg_ents, cg_main and cg_view import CG_RailTrail, CG_GrappleTrail, CG_RegisterWeapon, CG_AddViewWeapon, CG_OutOfAmmoChange, CG_FireWeapon, CG_MissileHitWall, CG_MissileHitPlayer, CG_ShotgunFire and CG_Bullet from this file.

## ui_gameinfo.c

- `src/ui/ui_gameinfo.c` (0x8e7bc, 1024 bytes) is what is left of the 1.17 ui_gameinfo.c: UI_GetBestScore, UI_SetBestScore, a DC level helper (fn_8c09e974), UI_LogAwardData, UI_GetAwardLevel and UI_NewGame. Its C section starts at 0x8c0f6444. The arena and bot file loading is gone; arenas are a static info-string table at 0x8c101b74 used by the SP level code before this file.
- Best scores accept only places 1..4, and UI_SetBestScore reads the skill with Cvar_VariableIntegerValue. UI_NewGame resets g_spSkill, g_spScores1-5 and g_spAwards. fn_8c09e974 finds the last level (0..19) won in first place at a skill and returns `level / 4 + 1`. It needs an `int score` temporary and `scores[]` declared before `key[8]`.
- 0x7128a is not ui_video: it is R_Register in tr_init.c.

## SHC 5.1 R11 and the fr0 fmac class

- The first two units, the ASCII tests and string comparisons, matched with Kodachi 5.0 R32 and 5.1 R03, R04, R08, R11 and R13, and with stock 5.1 R13 under Wibo. Small functions like these don't distinguish the releases.
- The game was very probably built with SHC 5.1 Release 11, the release in the Katana R11b SDK (`UtlDevHitachi`). R11 gave the same bytes as R13 for the units matched by then, and it also made cg_localents.c, cg_predict.c, cg_weapons.c, bg_pmove.c and ai_weight.c exact from their R13 near misses.
- The cause is `fmac fr0,Fm,Fn` with an fr0 operand that an FP op computes (`fmov X,fr0; fadd Y,fr0`, a load then an op, or `fabs`). R13 also gives the operand a home register, so it copies the other operand first or leaves a dead `fmov fr0,fr3`. R11 builds it in fr0, as the disc does.

## ui_spskill.c and ui_splevel.c
- `src/ui/ui_spskill.c` (0x8ce98, 536 bytes) is the DC skill menu; UI_SPSkillMenu is fn_8c09d02a. C is 115 bytes at 0x8c0f6130, D 404 bytes at 0x8c109060. The DC "SELECT DEVICE" menu before it is `src/ui/ui_device.c` (see below).
- `src/ui/ui_splevel.c` (0x8d0b0..0x8e7bc, 5900 bytes) is exact. C at 0x8c0f61a4, D 380 bytes at 0x8c1091f4, B 404 bytes at 0x8c51edc8. UI_SPLevelMenu is fn_8c09e6f2. The frame and real time are members of g_8c232be0, and the sounds are read at each call, not kept in locals. DrawLevels does `n /= 4;` before both va() calls and sets `style` in each branch. SetupLevels uses `cheat ? 0 : 1` and sets `last` before `level`. Two dead stores in DrawLevels are inferred.

## ui_sound.c

- `src/ui/ui_sound.c` (0x98fc4, 1788 bytes) is the DC sound menu (a ui2 rewrite, not the 1.17 file); its init is fn_8c0a9588. B 8 bytes at 0x8c522ea4, C 420 bytes at 0x8c0f7fd4, D 420 bytes at 0x8c10c36c. g_8c232c80 is g_8c232be0.realtime, g_8c17d91c is cgs+0x17c, fonts are structs, fn_8c0aef24 takes an `unsigned int` colour, and the slide-out is `1 - (realtime + start) * 0.003f` with an int `1`.

## ui helper library gap (0x9d958..0xa6834)

- Units: U1 helper library 0x9d958..0x9f8b0; U2 title/intro/demo 0x9f8b0; U3 network account settings 0xa0e80; ui_connect 0xa2614; U5 internet server list 0xa2b54; ui_confirm 0xa4434; U7 internet server menu 0xa474c; U8 on-screen keyboard 0xa54ec; ui_backdrop 0xa637c..0xa6834.
- The helper library is two units split at 0x9ed34 (calls across use jsr; fn_8c0aea14's pool closes the first file). The first one is `src/ui/ui_atoms.c` (0x9d958, 5084 bytes), exact with R11 and R13; it replaces src/ui/fn_8c0ae066.c. In fn_8c0adac8 320 is a literal, `src` is taken before `len`, and `x = 320 - w` is assigned inside the call; Menu_DefaultKey ends in `return sound ? .. : 0` without a break; fn_8c0aea14 sets a page local by if/else. Two dead `if (0)` lines are inferred.
  - ui_atoms: C 486 at 0x8c0f8798, D 152 at 0x8c10c968, B 592 at 0x8c525a88.
  - `src/ui/ui_font.c` (0x9ed34, 2938 bytes; D 3888 at 0x8c10ca00, glyph tables and 55 font_t) is exact with R11. Glyphs go through a row pointer, `color & 255` is inline, and the `^` colour case has `idx = n; idx -= '0';` and a `code = idx;` local (inferred) that breaks a rank tie of s0/t0/s1.
  - cls fields are at +0x9e77c (controller) and +0x9e790 (locals); 1/75 is `0.013333333f`.
- `src/ui/ui_internet.c` (U3, the internet account screen, 0xa0e80, 6036 bytes) is exact with R11. C 0x8c0f8ad8..0x8c0f98f8, D 0x8c10da3c..0x8c10e644, B 0x8c5267cc (438-byte dial record) ..0x8c5269a0. It shares its types and list code with ui_seganet.c. `strcmp` is the builtin here (its address is loaded at each call). The menu key fn_8c0b2230 reads the item flags and the top row directly in each case, without locals.
- `src/ui/ui_connect.c` (0xa2614, 1344 bytes): B 20 at 0x8c5269a0, C 1719 at 0x8c0f98f8, D 396 at 0x8c10e644. The first switch's `default: text = "";` has no `break`.
- `src/ui/ui_title.c` (U2, 0x9f8b0, 5584 bytes) is exact with R11. D is 0x8c10d930..0x8c10da3c, B 0x8c525cd8..0x8c5267cc (three 768-byte model structs, refdef).
- `src/ui/ui_lobby.c` (U5, the internet server list, 0xa2b54, 6368 bytes) is exact with R11. C 0x8c0f9fb0..0x8c0fa364, D 0x8c10e7d0..0x8c10ea44 (menu_t at 0x8c10ea18), B at 0x8c5269b4. It works on a server buffer at *g_8c5269b4 (72-byte records at +0xbce8, order table at +0x521e8). The list key handler fn_8c0b3534 reads the globals in each case, without locals, and tests `if (!g_8c5269d0 && g_8c5269c4)` around each case body. The list draw fn_8c0b3a08 joins its state tests with `else if`, writes `flag | 8` inline and scrolls by `frametime * 0.099999994f`. The menu key fn_8c0b4260 uses `break`, not a `goto` to the sound call.
- `src/ui/ui_servers.c` (U7, 0xa474c, 3488 bytes) is exact with R11.
- `src/ui/ui_keyboard.c` is exact with R11. The pushes of call arguments in both arms of an `if` mean that the source has the full call in each arm; SHC merges the tails.
- `src/ui/ui_backdrop.c` (0xa637c, 1208 bytes) is exact with R11; fn_8c0b65a4 passes a copy of `f` to the colour call. `src/ui/ui_confirm.c` (0xa4434, 792 bytes) is exact with R11.

## ui gap 0x85d84..0x8a2a4

- sv_world.c's C section ends at 0x8c0f410b. Units: SegaNet registration/dial-up 0x85d84..0x88698 (10516); "ARENA LORDS" ending 0x88698..0x8960c; cheats panel 0x8960c; internet server info 0x89c08..0x8a2a4 (VMU unit follows).
- `src/ui/ui_seganet.c` (0x85d84, 10516 bytes, 46 functions; C at 0x8c0f4110, D 4576 at 0x8c1073fc, B 480 at 0x8c51ea44) is exact with R11. The scroll steps are `frametime * 0.001f * 100` (or 150) inline in both branches: the odd constants 0x3dcccccb and 0x3e199998 are that folded product. In fn_8c097a0e `y` is set before the `i = -1` of the loop, which lowers the clash sum of `item`. The button draw sets "CANCEL" in each branch; the string order proves it.
- `src/ui/ui_cheats.c` (0x8960c, 1532 bytes; g_8c31695c is dmflags, g_8c2d468c cl_cheats) and `src/ui/ui_serverinfo.c` (0x89c08, 1692 bytes; rows need `y += 20`, limits need if/else not `?:`). Their close functions must be non-static or SHC inlines them.
- `src/ui/ui_lords.c` (0x88698, 3956 bytes; C 1602 at 0x8c0f54c8, D 1852, B 92) is exact with R11. UI_PlayerInfo_SetInfo takes a vec3_t and gets NULL. The realtime expression is written twice with a separate `n = t % 96`, and the maze joins its tests as `(a || b) && (x ^ y)`.
- ui_lords fn_8c098958 writes `(int)(realtime * 0.04f)` twice, indexes g_8c51f1f4 directly, and sets `x = 0` before y. fn_8c098bfc needs `float org[6]`. `vec3_t org[2]` gives 4 bytes less.
- The SHC register allocator keeps one value for each constant and type. A pointer zero and an int zero are separate values, so a pointer or char parameter splits a shared 0.

## ui_vmu.c

- The DC VMU unit is 0x8a2a4..0x8c068 (7620 bytes, 19 functions): VMU check screen with countdown, port select (A-D, two slots each), and the SETTINGS / SAVED GAMES slot menu (save/load of name, cvars, binds or SP records). The D order rules out a split. C 924 bytes at 0x8c0f5ca0, D 344 bytes at 0x8c108e6c (shader tables, helpbox, three menu_t), B 36 bytes at 0x8c51ecd4 (g_8c51ecd4 is the selected port). Exports fn_8c09bf7c and fn_8c09bfdc(player, mode).
- `src/ui/ui_vmu.c` is exact with R11. The same draw call stands in both branches of `if (!found)`, the colours are unsigned, and the final button colours have their own int. Every DrawSlots branch sets the shader first. The skill test is `!(skill < 1 || skill > 5)`. The bind loop needs `if (!bind) continue;`.

## ui_device.c

- The DC "SELECT DEVICE" menu is 0x8c068..0x8ce98 (3632 bytes). C 242 bytes at 0x8c0f603c, D 156 bytes at 0x8c108fc4 (shader table and menu), B 208 bytes at 0x8c51ecf8 (ready count, port locks g_8c51ecfc[4], device records). The entry is fn_8c09ce2a. `src/ui/ui_device.c` is exact with R11 and R13: both loops of Device_DrawReady index `devices[i]`. A walking `dev` pointer adds a value and moves the 342 constant into a register.
- Device_DrawReady uses the constants 167, 472, 102 and 342 with three free callee-saved registers, so one extra local changes which of them is reloaded. Similar constant choices in cg_scoreboard (0x808080ff against 2) and CG_DrawCenterString (0 against 320) may have the same cause.
- The Device_Move retry loop needs `if (slot > numSlots - 1 || g_8c51ecfc[slot]) goto next;`, which turns off strength reduction for it.

## ui_arenaopts.c

- 0x908b8..0x91568 (3248 bytes, 17 functions) is the DC arena options / reset menu. C 608 bytes at 0x8c0f6618 ("%d" to "QUAD FACTOR"), D 772 bytes at 0x8c109460 (shaders, items, menu_t, ten 20-byte option data structs, option table at 0x8c1096c4), B 12 bytes at 0x8c51f118. The only export is the init fn_8c0a14de.
- `src/ui/ui_arenaopts.c` is exact with R11 and R13. The option list draw at 0x90fbc uses an `int color` with `color & ~0xff` inline in both gradient calls instead of a fade local, no y or data locals, and frac as a local.

## ui_setup.c

- The DC setup hub is 0x996c0..0x99b70 (1200 bytes): key 0x996c0, draw 0x9981c, frame 0x99af0, init export fn_8c0a9b04(player, a). C 552 bytes at 0x8c0f8178, D 508 bytes at 0x8c10c510, B 12 bytes at 0x8c522eac.
- `src/ui/ui_setup.c` is exact with R11 and R13. fn_8c0aed34 takes (from, to, float frac), 320 is a literal, sin * 200 + 500, fx and fy are separate float locals, scale = 1 / z comes after the width and height loads, and sin() * 0.15 + 0.85 is a local. Float constants must be written so SHC truncation gives the disc bits (0.003f, 1.2566358447f, 0.0174532765f, 1.5707949995f).

## ui_chat.c

- `src/ui/ui_chat.c` (0x99b70, 5372 bytes, to 0x9b06c) is the DC chat and console overlay: Message_Key, the "TO ..." chat modes, Con_Linefeed, notify draw, solid console draw, Console_Key, completion, ToggleConsole, Con_Init (fn_8c0aae50) and CL_ConsolePrint (fn_8c0aaefa). C 411 bytes at 0x8c0f83a0, D 44 bytes at 0x8c10c70c (console font, g_8c10c734), B 11056 bytes at 0x8c522eb8.
- In the solid console draw, `(int)y`, `(int)(y + 280)` and `h * 16` must be inline so SHC spills them as CSE temps; the loop needs `for (...; i++, row--, yy -= h)` with a `continue`. The scroll step is `0.11999999f`. CL_ConsolePrint needs `if (!c) break;`.

## ui_field.c, ui_players.c and ui_loading.c

- `src/ui/ui_field.c` (0x9b06c, 1816 bytes) is the DC text field: length of a 16-bit string (fn_8c0ab06c), set (fn_8c0ab086), clear (fn_8c0ab114), draw with the hint marquee (fn_8c0ab132) and key handler (fn_8c0ab338). C is 32 bytes at 0x8c0f853c. It replaces the fragment unit fn_8c0ab074.c. R11 and R13 give the same bytes.
- field_t is 176 bytes: label, hint, flags, font, color, color2, maxchars, width, cursor, scroll, changed, blink, then `short buffer[64]` at +48 (colour in the high byte).
- The key handler needs `memmove(f->buffer + f->cursor ..)` pointer sums, `g &= 8; g |= key - 149;` and an else-if chain for the Enter case.
- The draw needs `if (focus) .. else ..` for the colour, a `char *s` for the cursor glyph, the hint text through `p` in an if/else, and the terminator stored through `p = (char *)buf`.
- `src/ui/ui_players.c` (0x9b784, 5504 bytes, R11 and R13) is the 1.17 ui_players animation code with DC changes: playerInfo_t gains an id and origin before legsModel and three handles after the animations (0x300 bytes); models load through the cgame loaders (fn_8c041a58 or fn_8c0420c2) into a stack clientInfo_t; SetWeapon resets all weapon fields after `tryagain`; UI_DrawPlayer only adds entities. Needed: UI_TIMER_GESTURE 4139, `_builtin_strcpy`, an unused `filename[64]` in RegisterClientModelname, uis as a struct (`g_8c232be0.frametime`, else SwingAngles multiplies in the wrong order), and SetModel storing the id through `model` (r5).
- `src/ui/ui_loading.c` (0x9cd04, 3156 bytes, R11) is the DC loading, connect and versus screen (state struct g_8c5259fc of 140 bytes). The hint list has no function in 0x9cd04..0x9d838.
- Needed in ui_loading: the full `if/else` nest in fn_8c0ad780 (no early `return`), and `return 0;` first in fn_8c0ad7ce. `strcmp` is `_builtin_strcmp`; its address is loaded again at each call.

## ui_gametype.c, ui_startserver.c, ui_botselect.c, ui_select.c and ui_controls.c

- `src/ui/ui_gametype.c` (0x93d8c, 636 bytes) is the DC "SELECT GAME" menu: C 364 bytes at 0x8c0f6db8, D 396 bytes at 0x8c109b40 (menu, gametype names g_8c109c9c, "ffa"/"tourney" table g_8c109cb4), no B. Init fn_8c0a3fe4. C order matched only with all data definitions before the functions: SHC emits code strings first, then data-initializer strings in definition order.
- `src/ui/ui_startserver.c` (0x92478, 3052 bytes, to 0x93064) is the DC start server / arena select menu: C 574 bytes at 0x8c0f6a44, D 456 bytes at 0x8c1098ac, B 488 bytes at 0x8c5207c0. Exports fn_8c0a2478 (next arena map name), fn_8c0a26a8 (start server through the fade helper) and the init fn_8c0a2e98. Use separate calls in if/else, not `?:`, and `!f` for float zero tests.
- 0x91568..0x92478 (3856 bytes) is the CPU bot select unit: B 5788 bytes at 0x8c51f124, C 460 at 0x8c0f6878, D 328 at 0x8c109764. `src/ui/ui_botselect.c` is exact with R13 and R11: the menu time is a plain member, the five mode tests are one `||` condition, and `help = NULL` comes before `next = 0`. It needs `#define strcpy _builtin_strcpy`.
- 0x93064..0x93d8c (3368 bytes) is "SELECT PLAYERS": C 308 bytes at 0x8c0f6c84, D 204 bytes at 0x8c109a74 (colour table g_8c109b20), B 4148 bytes at 0x8c5209a8 (slots, 161 model records, gametype g_8c5219d8). `src/ui/ui_select.c` is exact: in the key handler fn_8c0a34fc case 97 is a plain `ret = 1;` and the last switch case has no `break`.
- Double literals (`0.85`, `0.15`) truncate to the disc float bits; the `f` forms round differently. `if (f)` gives the disc fr2/fr3 order.
- `src/ui/ui_controls.c` (0x9690c..0x9858c, 7296 bytes) is exact with R11: B 52 bytes at 0x8c522e00, C 2051 at 0x8c0f74d0, D 6620 at 0x8c10a5b8. Exports include fn_8c0a821c (presets loader) and fn_8c0a84e8. In fn_8c0a7470 the colour is an `int` set with `?:`, `color & ~0xff` is inline, and the scroll step is `0.11999999f`. fn_8c0a821c indexes `g_8c10bf80[i]` in both loops (the second runs from 0 and prints `i + 1`), with no walking pointer. Several empty or dead `if (0)` blocks are inferred.

## g_arenas.c and g_mem.c (absent)

- Neither is a DC unit: g_active.c ends where g_bot.c starts (0x4c914) and g_main.c where g_misc.c starts (0x52f4c). The podium code and G_Alloc are gone; UpdateTournamentInfo was rewritten into g_main.c, and G_NewString uses its own pool.

## cm_patch.c

- `src/qcommon/cm_patch.c` is 0x5e480..0x611d8 (11608 bytes, 26 functions), exact. It replaces the former `signbits.c` unit (its static CM_SignbitsForNormal). B 92 bytes at 0x8c3e9dac, C 494 bytes. Planes and facets live in a temp-hunk `patchWork_t *pw` (0x8c3e9dfc); MAX_MAP_BOUNDS is 4096; no capsules.
- In CM_PatchCollideFromGrid, `gridPlanes` must point to a struct that holds the [129][129][2] array. SHC then hoists the `i * 1032` row offset, as it does for `grid->points`. A plain array pointer does not give this.

## DC network code (0x41054..0x431d8)

- A NexGen-stack rewrite; lilium-arena-classic's net_ip.c (protocol 43) only confirms names. Units: modem (MDM_Connect) 0x41054..0x41708; LAN (LAN_Connect) 0x41708..0x41fa0; net core 0x41fa0..0x42b00 (C 395 at 0x8c0ea56c, D 20 at 0x8c101018 masters and ip_socket, B 4572 at 0x8c2e130c); IMF 0x42b00..0x431d8.
- The IMF range is two files: calls between them use jsr, not bsr. `src/misc/fn_8c052ef8.c` (0x42ef8..0x431d8, 736 bytes, 9 functions, R11; B 8 at 0x8c2e24fc, C 36 at 0x8c0ea6f8) is exact. It needs result variables (`r = ...; if (r == 0)`) and `else if` in fn_8c052ef8.
- `src/dc/dc_flash.c` is the flash settings file, 0x42b00..0x42ef8 (1016 bytes, 8 functions, B 20 at 0x8c2e24e8), exact with R11 and R13; blocks 96..105 of flash bank 2 hold a 600-byte record with 'SEGA' magic. For the loop bound, use `n = imfBlocks()` with a `#pragma inline` static helper that returns 10. SHC inlines it after loop optimization, so the entry test and `cmp/eq r10,r14` stay. The read loop fn_8c052bf6 needs an if/else with two fn_8c055d78 calls, fn_8c052b00 a `switch` on the fmMngInit result, and fn_8c052ddc an early return plus `ok = fn_8c0520e6(...)`. One empty `if (0) { }` block is inferred, before the second `format` test. It flips one r2/r3 choice.
- LAN 0x41708..0x41fa0 (R11; C 534 at 0x8c0ea354 = the const ngRtInit option table then strings, D 40 at 0x8c100ff0, B 1832 at 0x8c2e0be4): `src/dc/dc_lan.c` is exact. fn_8c051708 needs the assignment to `seed` inside the first store, `*(seed = &addr[0]) ^= addr[1];` (inferred). fn_8c05176e/fn_8c051774/fn_8c051788 are `#pragma inline`. In fn_8c0519a6 the result chain `rc = xt = fn(...)` and `else return -11` fixed the registers.
- `src/dc/dc_modem.c` is the modem unit, 0x41054..0x41708 (1716 bytes, 5 functions, R11), exact; C is 266 bytes, D 656 (chat script, ngRtInit options, error names) and B 13400. MDM_Connect needs an unused `int[3]` for its 12-byte frame, and the reply buffer is 76 bytes.
- fn_8c0511f2 needed an `if/else` with two stores for the error code (not a ternary), two nested tests for state 5, and a one-member struct for the address copy.
- `src/dc/dc_net.c` is the net core, 0x41fa0..0x42b00 (2912 bytes, 15 functions), exact with R11 and R13.
- SHC rotates the scratch registers r1..r3, and tests that it folds together change which one comes next. When only r1/r2/r3 differ, change the shape of an earlier test: split `a && b` into nested ifs, join two tests with `||`, swap the sides of `==`, or invert `if/else`. The empty `if` branches in dc_net.c are inferred in this way.
- Two copy forms also change the code: a one-member struct copy (`struct in_addr`) loads the next address into a new register, and `*(int *)&x` on an `unsigned int x` reads the local through its address.

## DC system layer (0x43224..0x48084)

- Not GPL code: Katana-based dc_*.c files ("dc/dc_logo.c" names the folder). Map: vibration helpers 0x43224; VMU save 0x432e0..0x43be8; dc_logo 0x43be8; dc_audio 0x43e7c; dc_file 0x44600; dc_init 0x44f68; maple input 0x45278..0x45950; dc_main 0x45950; hand-written SH-4 math (.s: ftrv matrices, VectorNormalize, BoxOnPlaneSide, memcpy) 0x45a2c..0x45e60; dc_gl 0x45e60..0x47964; dc_stack.s 0x47964..0x47990; dc_strip 0x47990..0x47fae, with a printf stub at 0x47fa4; TMU1 timer 0x47fb0..0x48084.
- `src/dc/dc_main.c` (0x45950, 220 bytes, C 72 at 0x8c0eaa50): texture memory report, fn_8c05597c (Sys_Error-style) and main.
- `src/dc/dc_vib.c` (0x43224, 188), `src/dc/dc_logo.c` (0x43be8, 660), `src/dc/dc_audio.c` (0x43e7c, 1924) and `src/dc/dc_init.c` (0x44f68, 784) are exact. The vibration pair is its own unit; its port table g_8c1010c0 is the maple unit's D.
- `src/dc/dc_vmu.c` (0x432e0, 2312 bytes, 16 functions; B 1704 at 0x8c2e2504, C 56) is exact with R11.
- `src/dc/dc_file.c` (0x44600, 2408 bytes) is exact with R11. DC_read is fn_8c054b00.
- `src/dc/dc_maple.c` (0x45278, 1752 bytes) is exact with R11 and R13. The keyboard press loop and the pad release path load `key = table[i].key` before CL_KeyEvent; in the keyboard function this puts 255 in r8. The device type function uses `else if` for 0x200 and 0x40. One dead write of `key` before the `st[3]` test is inferred; it ranks the two table pointers.
- `src/dc/dc_gl.c` (0x45e60..0x47964, 6916 bytes) is exact with R11; it replaces fn_8c055e60.c. Its dead `if (0)` blocks in fn_8c0579b0 and fn_8c056538 are inferred. Rotate uses `65536.0f / 360.0f` and a local `matrix_t *m` set before `cur`; TexImage calls fn_8c0b884c in its own 6969 case. Then hand-written asm fn_8c057964 (0x47964..0x47990) and `src/dc/dc_strip.c` (0x47990, 1566 bytes, exact with R11).
- `src/dc/dc_math.s` (0x45a2c, 1076 bytes, 13 entries) and `src/dc/dc_stack.s` (0x47964, 44) are exact assembly units. Evidence: FRCHG/FSCHG pair loads into XMTRX, FTRV and FIPR, a `stc sr` T-bit read in BoxOnPlaneSide, a jump table through `mova`, and a `nop` pad after the first pool. fn_8c055d78 is the same sized copy as kmyMemCopy; fn_8c055a52 has no caller. fn_8c057964 copies the stack, from r15 up to 0x8c00f400, to the memory below r4 and moves r15 there.
- `src/dc/dc_timer.c` (0x47fb0, 212 bytes) is exact with R11. TSTR must go through a byte variable (`tstr = TSTR; tstr &= 3; TSTR = tstr;`), so that SHC keeps it in r5 and shares the constant 4.

## cl_parse.c

- Client code fills 0x3b69c..0x41054: cl_cgame, cl_keys, cl_input, cl_main, cl_parse at 0x3fb0c, then snd_dma from 0x40688 (S_FindName).
- `src/client/cl_parse.c` (0x3fb0c, 2940 bytes, C 617 bytes at 0x8c0e9e5c). Split screen: parse functions take `localClient_t *lc` (cls.locals[n], 3264 bytes apart; cl at +3256, clc at +3260); gamestate, baselines and parseEntities stay in cls (0x8c232be0). DC-only CL_ParseLocalSnapshots (svc 8) and CL_ParseLocalCommandString (svc 9); no download or pure-pak code. svc_strings (0x8c100d38) is not in this unit.

## snd_dma.c, cl_keys.c and the client gap

- `src/client/snd_dma.c` (0x40688, 2508 bytes) is a DC rewrite for AICA channels; `.wav` names load `.adp` files. B 26676 bytes at 0x8c2d6f58, C 225 at 0x8c0ea164. The DC network code starts at 0x41054. Needs `#define strcpy _builtin_strcpy` and index loops in S_StopAllSounds (fn_8c050b08).
- `src/client/cl_keys.c` (0x3c2d0, 1672 bytes): C 742 at 0x8c0e9680 (key names only), D 1544 at 0x8c1006a8. Key state is per player in cls.locals[] (keys at +16, 12 bytes each). fn_8c04c298 ("sv_serverid") is left to cl_cgame; the 34-pointer table g_8c100cb0 is taken as cl_input's D.
- `src/client/cl_cgame.c` (0x3b69c, 3124 bytes, C 512 at 0x8c0e9480) ends with fn_8c04c298. CL_SetCGameTime needs `return;` and a separate `if (state == CA_PRIMED)`.
- `src/client/cl_input.c` is 0x3c958..0x3d4a8 (2896 bytes; CL_WritePacket's pool runs past CL_SendCmd). No code in the unit refers to its D table g_8c100cb0 (136 bytes), so the probe needs `--section D=0x8c100cb0`.
- `src/client/cl_main.c` is 0x3d4a8..0x3fb0c (9828 bytes, 37 functions, C 1231 at 0x8c0e998c, no D), exact with R11. `fn_8c081c58(splitscreen > 1)` is needed for the `va` pool binding. CL_ReadDemoMessage, CL_ConnectionlessPacket and fn_8c04eacc first matched with dead statements for the r2/r3 and r8 choices; the final cleanup list has none in this file.
- Open: DC network 0x41054..0x431d8, and svc_strings (D 0x8c100d38, C 0x8c0ea0c8) as a data-only unit.

## tr_backend.c

- 0x6bd6c..0x6d094 (4904 bytes, 19 functions) is DC tr_backend.c with the tr_cmds.c code folded in; tr_bsp.c starts at 0x6d094. B 752976 bytes at 0x8c3ef03c (backEnd g_8c3ef03c, then g_8c3ef54c), C 431 bytes at 0x8c0f0f20, D 176 bytes at 0x8c106f00 (s_flipMatrix, then the 1/2/4-player viewport table g_8c106f40).
- `src/renderer/tr_backend.c` is exact with R13 and R11. The thick-line quad fn_8c07ce6e takes `(polyVert_t *points, int numPoints, float width, int color)` and walks a copy `p = points` with `i++, p++`. SetViewportAndScissor must not be static, and `tess.indexes` must be `unsigned int`.

## tr_bsp.c

- `src/renderer/tr_bsp.c` is 0x6d094..0x6eee0 (7756 bytes, 21 functions), exact with R11. C 567 bytes at 0x8c0f10d0, D 4 bytes at 0x8c106fb0 (skipData), B 272 bytes at 0x8c4a6d8c (s_worldData, fileBase, counters, startMarker). Hunk_Alloc takes a name; surf->shader holds `(shaderNum << 16) | lightmapNum` until fn_8c07ebc0 resolves it; no R_LoadEntities or patch stitching.
- R_LoadFogs needs three dead statements to get the register and spill order of the disc (see "Dead copies" below).

## tr_curve.c

- 0x6eee0..0x700cc (4588 bytes) follows the tr_bsp.c pool. C is "patch" at 0x8c0f1308, D the MakeMeshNormals neighbors table at 0x8c106fb4. R_SubdividePatchToGrid (0x70010) is a DC wrapper that copies `points` into a temp `ctrl[65*65]` and calls fn_8c07f808, which holds the GPL body with R_CreateSurfaceGridMesh inline.
- `src/renderer/tr_curve.c` is exact with R11 and R13. In fn_8c07f808 the grid size is computed inside the Hunk_Alloc call; the GPL `size` local changes every spill slot order.

## tr_image.c

- `src/renderer/tr_image.c` (0x700cc, 4364 bytes, to 0x711d8) follows the tr_curve pool. B 5120 bytes at 0x8c4a6e9c (hashTable, CommaParse com_token), C 740 bytes at 0x8c0f1310, no D. It loads `.pvr` files: fn_8c08033c is the PVR upload, fn_8c080686 reloads a discarded image, fn_8c080dfa is the skin loader split out of RE_RegisterSkin. R_CreateImage takes (name, pic, w, h, wrapClampMode).
- Forms: `hSkin = fn_8c080dfa(name); return hSkin;` (a direct return becomes a tail call), `FS_ReadFile(&filename[0], ...)`, the R_ImageList_f `default:` has no `break`, and tolower is `_ctype[(c) & 0xff]`.

## tr_marks.c, tr_model.c, tr_noise.c, tr_scene.c and tr_mesh.c

- Disc order after tr_main.c: tr_marks (0x74b44, 3748), tr_mesh (0x759e8, 1224), tr_model (0x75eb0, 2632), tr_noise (0x768f8, 744), tr_scene (0x76be0, 2020), tr_shade (0x773c4..0x789f0), tr_shader from 0x789f0.
- tr_model.c is a DC rewrite with an LRU model cache; model_t is 108 bytes and RE_RegisterModel takes (name, lod). tr_noise needs `rand() * 1.0f / (float)RAND_MAX` and has no srand. In tr_scene the DC trRefdef has four extra ints at +16..+28 (viewport offset and screen size); RE_AddPolyToScene has no numPolys argument.
- `src/renderer/tr_mesh.c` (0x759e8, 1224 bytes, R11) is exact. No LOD or shadow code. A dead copy of the frame modulo (found by the permuter) first fixed the r4/r5 swap in the RF_WRAP_FRAMES check; the final cleanup list has none in this file.

## tr_shade.c

- 0x773c4..0x789f0 (5676 bytes, 13 functions): B 108036 at 0x8c4b49e0 (tess, setArraysOnce, texCoordsArray), C 130 at 0x8c0f1e14, D 4 at 0x8c106ff8 (constantColor255). No video maps, strip elements, polygon offset or additive dlights.
- `src/renderer/tr_shade.c` is exact with R13 and R11. ProjectDlightTexture needs a dead `if (0) { clipBits[i] = 255; continue; }` right after `clipBits[i] = clip;`. The dead branch is inferred, not in the GPL source. It emits no code, but its second use of 255 lifts that constant to priority 10, above a, b and c (9), so it gets r8. It also ranks the clipBits address and `i` as on the disc, and its `continue` gives the unguarded loop entry. Pass `texCoordsArray[0]` and `hitIndexes`, as the GPL source does.
- Dead blocks: an empty `if (0) { }` or a dead use of a local fixed tr_shade, cm_trace, dc_flash, dc_maple, ui_playersetup, ui_botselect and ui_sppostgame.
- `build/rt/lever.py` tries such blocks at every statement of a function, and `build/rt/want.py` names the priority change that gives a wanted register order.
- `build/rt/climb.py` does a random search over declaration orders, dead statements and listed source forms. It found the tr_curve fix.
- Register trace: `-extra=mdl=2000000` makes the stock R11 shcmdl print each value's priority, profit, life range, clashes and slot (`pregno`) to stdout; on a small test the object was identical with and without it. Integer slots 1..11 are r4..r7, then r14 down to r8. SHC sorts by profit and fills the slots in that order. Compare the ranking with the disc's registers to see which value lacks a use. The Kodachi source explains the rules (`binaries/shcmdl/include/shcmdl_regalloc.h`).
- Rank arithmetic: profit is the priority minus floor(sum of clashing priorities / clash count). A shift of a few units in that sum moves a value over a boundary, so one extra or missing use far away in a function can change its registers. The same trace prints the sums; measure them for each edit and combine the edits that add up.
- Stack slots: values left in memory get their addresses in the order of reference count, weighted by one more than the loop depth. Values that share a slot add their counts, and later table entries come first among ties. A slot order that does not fit usually means a wrong variable in the draft.
- Search speed: put many renamed copies of one function in a compile. SHC shares literal pools between functions, so resolve pools over the whole object and align the instructions before the comparison.

## tr_shade_calc.c and tr_shader.c

- `src/renderer/tr_shade_calc.c` (0x7b430, 8394 bytes; the 2 bytes at 0x7d4fa are padding): C 149 at 0x8c0f340c, D 60 at 0x8c1072a4 (edgeVerts, lightOrigin).
- `src/renderer/tr_shader.c` (R13) is 0x789f0..0x7b430 (10816 bytes): C 5489 at 0x8c0f1e98, D 680 at 0x8c106ffc, B 8552 at 0x8c4cefe4. The q3map_sun block needs `VectorScale` with a scale copy (`{vec_t _s = (s); ...}`); the copy takes fr15 and moves 180 to fr14 and M_PI to fr13. DC changes: one-argument generateHashValue, nodepthtest stage flag, outerbox-only sky parms, only scripts/shaders.txt.

## tr_sky.c, tr_surface.c and tr_world.c

- `src/renderer/tr_sky.c` (0x7d4fc, 5812 bytes): B 8036 at 0x8c4d114c, C 80 at 0x8c0f34a4, D 240 at 0x8c1072e0. fn_8c08dd98 is a DC sky-box vertex setup. tr_shade_calc.c ends at 0x7d4fc (RB_CalcDiffuseColor at 0x7d3bc).
- `src/renderer/tr_surface.c` (0x7ebb0, 9556 bytes) is exact. No fixup in P or C points at rb_surfaceTable (D, 44 bytes), so the probe needs `--section D=0x8c1073d0`.
- `src/renderer/tr_world.c` (0x81104, 2260 bytes, to sv_bot at 0x819d8): C 49 bytes at 0x8c0f3564.
- A struct copy of a char-padded refEntity_t emits `__slow_mvn`; the disc calls `__quick_mvn`, so the pad must be `int pad0[35]`.

## tr_main.c

- `src/renderer/tr_main.c` (0x7272c, 9240 bytes, to 0x74b44). B is only tr (g_8c4a83ec, 0xbdbc bytes), C 188 bytes at 0x8c0f1a98, D is entitySurface at 0x8c106ff4. s_flipMatrix (0x8c106f00) is in tr_backend.c. smpActive, r_fastsky, SF_POLY, R_DebugPolygon and MD4 are gone; sort shifts are shader 22, entity 12, fog 3.
- R_SetupFrustum needs a separate `ang` for `_builtin_fsca`; qsortFast keeps the dead `sizeof != 8` Com_Error for its C string; an empty non-static R_DebugGraphics sits before R_RenderView.

## tr_init.c

- `src/renderer/tr_init.c` (0x711d8, 3180 bytes) follows the tr_image.c pool; tr_light.c starts at 0x71e44 (R_TransformDlights). Reference: GPL tr_init.c/tr_local.h (1.17 has no renderer). C 1188 bytes at 0x8c0f15f4, B 336 bytes at 0x8c4a829c (glState, 28 bytes, then the cvar pointers in tr_local.h extern order, then those only tr_init.c declares), no D.
- R_Init builds the function tables with `_builtin_fsca((long)(i*65536.0f/1023.0f))`. DC additions: fn_8c081c58 (detail toggle of r_lodCurveError/r_subdivisions) and fn_8c081d34 ("Discarding: %s" purge by tag).

## tr_light.c

- `src/renderer/tr_light.c` (0x71e44, 2280 bytes, text only); tr_main.c starts at 0x7272c (R_CullLocalBox). LogLight, R_LightForPoint and r_debugLight are gone; dlight_t is 40 bytes and dlightBits is one int; floor is fn_8c0b72a0. VectorScale/VectorMA must be the `{vec_t _s = (s); ...}` block macros.

## ui_playersetup.c

- 0x94008..0x95814 (6156 bytes, 24 functions) is the DC player setup unit: C 1110 bytes at 0x8c0f6f24, D 1740 bytes at 0x8c109ccc (colour maps g_8c109ccc/g_8c109ce8, sex names g_8c109f48, model table g_8c109f54), B 5112 bytes at 0x8c5219dc (crosshair shaders, preview refdef, 161 model records). Exports fn_8c0a5072, fn_8c0a51a0, fn_8c0a521a (model and skin parse) and the init fn_8c0a5722(player, mode).
- `src/ui/ui_playersetup.c` is exact with R13 and R11. The menu time must be a plain struct member (an array element changes the scratch order), and the slash cut is `*p++ = 0`. `57.2957802f` gives the disc bits 0x42652ee1.

## Source forms that moved the last registers in the ui units

- `y = y + 60;` and `y += 60;` give different stack slot weights. `line[i] = c; i++;` and `line[i++] = c;` give different register ranks.
- `info = cls.gameState.stringData + offsets[n]; Info_ValueForKey(info, ..)` matches with the local, as in the GPL source.
- `k = e->key; key = k;` changes the ranks. An unsigned index such as `(unsigned int)(CS_PLAYERS + i)` changes the address form.
- `x = 106; left = x;` before a loop and `x = left;` at the row end give the disc order of the constants.
- `(void)local;` or `(void)&local;` on a struct stops a tail call. Use `(void)sizeof(local);` for an unused local.

## Method: ranks and scheduler order

- The order SHC gives instructions can be calculated. `-extra=asm=8` writes the scheduler tables to `\tmp\dbgfile`; the Path column is the height. SHC sorts each window (32 instructions at most) by height with an unstable quicksort (kodachi `superscalar_sort.c`). Replay that sort to see which statement order gives the disc order.
- When only equal ranks are in the wrong order, start from the clean source, combine equivalent spellings in pairs, filter them with a simulated rank list and compile only the hits.
- A copy into a new local just before the last use adds one low rank and can move a tie without new code. `x = n; x -= k;` and `x = n - k;` give different rank lists.
- Fast stubs can lie: emptied callees are inlined. Keep the bodies of same-file callees, use prototypes for the others, and confirm in the whole unit.
- An unused constant load just before a call is probably a missing argument. `A = B = 0` and two statements weigh the constant differently.

## ui_playersettings.c

- 0x95814..0x9690c (4344 bytes) is the DC in-game player settings unit: C 337 bytes at 0x8c0f737c, D 544 bytes at 0x8c10a398 (items, menu_t at 0x8c10a58c), B 44 bytes at 0x8c522dd4. Exports fn_8c0a670a (must not be static, or SHC inlines it) and fn_8c0a6860 (imported by ui_pause.c).
- `src/ui/ui_playersettings.c` is exact with R13 and R11. The menu time must be a plain struct member, and the first three clamp calls share `float min; min = 0;`. The float constant is `2.6119404f`.

## ui_alert.c

- 0x8fd50..0x908b8 (2920 bytes) is one DC unit: alert screen, the title box helper fn_8c09fecc and a popup list-menu stack (push fn_8c0a0202 takes a `listmenu_t *`, pop fn_8c0a029a, clear fn_8c0a0348, active fn_8c0a0810, draw fn_8c0a0832, key fn_8c0a0852, reset fn_8c0a089a). C 184 bytes at 0x8c0f6560, D 44 bytes at 0x8c109434, B 48 bytes at 0x8c51f0e8. The list item is 12 bytes (text, disabled, colour).
- `src/ui/ui_alert.c` is exact with R11. Separate `if (..) break;` statements, `q.y[1] = q.y[0]` and `v[4].s = 1 - (v[3].s = ...)` were needed.

## ui_pause.c

- `src/ui/ui_pause.c` (0x987b4, 2064 bytes) is the DC pause menu with the list menus (game over, setup, team and CTF orders, targets, vote, restart, exit, team, paused). fn_8c0a8e00 opens game over, fn_8c0a8e14 the vote menu, fn_8c0a8e78 is the pause init. B 96 bytes at 0x8c522e44, C 767 bytes at 0x8c0f7cd4, D 940 bytes at 0x8c10bfc0. Each switch case calls fn_8c0a0348 itself; Team_Event reads the local client inside each va(); Pause_Key uses early returns.
- `src/ui/ui_fade.c` (0x9858c, 552 bytes) is the separate unit before it: fn_8c0a858c (`Com_Error(4, 0)`) and the fade helper fn_8c0a8732(mode, func, arg), called with JSR by about 20 ui units. B 16 bytes at 0x8c522e34, D a menu_t at 0x8c10bf94. The texture coordinates must be inline (`0.5f - t * 0.5f`), it needs `s0 = s1 = 0;`, and the shader is set before vol in every branch.

## ui_center.c and ui_sppostgame.c

- `src/ui/ui_center.c` (0x8f8b8, 1176 bytes) is a DC-only "CENTER DISPLAY" menu after ui_sppostgame: a static draw and key handler and fn_8c09fd20, which replaces the old src/misc/fn_8c09fd20.c unit. C is 50 bytes at 0x8c0f652c, D 44 bytes at 0x8c109408. realtime is read as g_8c232be0+0xa0.
- `src/ui/ui_sppostgame.c` (0x8ebbc, 3324 bytes) is exact with R11 and R13. C starts at 0x8c0f64f8, D at 0x8c1093a0 (the offsets, medalLocations, postgameMenu). UI_SPPostgameMenu_f is at 0x8c09f4f4.
- In MenuDraw, `if (winnerSound == g_8c180cc8) { fn_8c053e7c(15); goto draw; } fn_8c053e7c(16);` stopped SHC from merging the two music calls into one jsr. `break` instead of `return` in the `t <= 0` test fixed an r2/r3 swap in the awardSounds test.
- The last fixes: `ps->clientNum` and `g_8c180ba0.medals[medal]` as struct members, and an inferred empty `if (0) { }` before `amount = ...` in MenuDraw.
- `src/ui/ui_gameinfo.c` also holds `ui_medalNames` (D, 24 bytes at 0x8c109388). Its strings (0x8c0f64b8..0x8c0f64f8) end that file's C section, where SHC emits initializer strings. No fixup in P or C points at D, so the probe needs `--section D=0x8c109388`.

## cg_localents.c

- `src/cgame/cg_localents.c` is 0x2f030 to 0x2fb1c (2796 bytes), from CG_InitLocalEntities to CG_AddLocalEntities: the 1.17 file with DC types. It is exact with R11; R13 differs in 8 words of CG_AddMoveScaleFade and CG_AddScaleFade.
- SINK_TIME is 500. The B section (0x8c15967c) holds cg_localEntities, then the active and free lists. cgs.media offsets: bloodTrailShader 0x3364, bloodMarkShader 0x3370, gibBounce1Sound to gibBounce3Sound 0x348c to 0x3494. cg.frametime is at 0x19c2c and refdef.vieworg at 0x1a148. Calls: CG_SmokePuff 0x8c03bbc4, CG_Trace 0x8c0444bc, S_StartSound 0x8c050994, RE_AddRefEntityToScene 0x8c086e92, RE_AddLightToScene 0x8c086f0e.

## msg.c

- `src/qcommon/msg.c` (0x6673c to 0x67ef4, 6072 bytes) matches with an unused `int c; c = msg->cursize;` right after the assert in MSG_WriteDeltaEntity (upstream has it; SHC drops it but it changes the registers).
- The DC assert calls 0x8c054f68 (file, line), which prints "FAILURE: File: %s Line: %d". The folded assert in MSG_WriteDeltaEntity leaves "qcommon/msg.c" in section C. The dead call changes SHC's registers and lets it merge the shared `MSG_WriteBits(msg, ..., 1)` tail, so it must stay. The object reader now accepts an import with no fixup for such a call.
- Before that fix, with the assert at the top, the numFields check after the memset loop and no `cv` local, only registers differ: numFields is r9 (disc r10), and toF and trunc in the second loop swap r10 and r12. Declaration order, operand order and the float test form do not change this.

## cm_trace.c

- `src/qcommon/cm_trace.c` (0x6304c, 4658 bytes and 2 of padding) is exact with R11 only; R13 differs in CM_TransformedBoxTrace. In CM_TraceThroughTree, `offset = tw->maxOffset;` replaced an inferred dead `if (0) { frac = tw->trace.fraction; }` before the first recursive call. The register order there depends on ties; the match needs `side` in r8 and `p1 + 4` on the stack.

## bg_slidemove.c

- `src/game/bg_slidemove.c` (0x4ad68, 2680 bytes) is the 1.17 bg_slidemove.c: PM_SlideMove and PM_StepSlideMove. The two debug prints go through Com_DPrintf, and its C section (0x8c0ebeac) holds their strings.
- pm is at 0x8c316090 and pml at 0x8c316094. The DC pmove_t has 32 touch entities, so mins is at 0xb0 and trace at 0xd4.

## bg_pmove.c

- `src/game/bg_pmove.c` is 0x48860 to 0x4ad68 (9480 bytes); 0x4885e is padding after bg_misc. It is the 1.17 file with DC types and is exact with R11. The movement constants are literals, so the only D data is `c_pmove` (0x8c101ae4); pm and pml are its B section (0x8c316090) and its C section (0x8c0ebe6c) holds five debug strings.
- R13 hoists an extra `fmov` in PM_WaterMove and PM_FlyMove; R11 does not.
- `build/pf.py FILE START END [FUNC]` compares a unit function by function (statics made global only for the offsets) and prints a diff for FUNC.

## ai_team.c

- `src/game/ai_team.c` (0xe820, 3630 bytes) is an older ai_team.c than 1.17: no CTF task preferences, no passive/aggressive strategy, no `lastflagcapture_time` and no caps on the defender and attacker counts. The empty BotTeamOrders sits at 0x8c01f346. The two bytes at 0xf64e are padding before aas_bspq3.
- The DC bot_state_t has `cs` at 0x1848 and `teamleader` at 0x1918, followed by askteamleader_time, becometeamleader_time, teamgiveorders_time, numteammates, redflagstatus, blueflagstatus, flagstatuschanged, forceorders and flagcarrier (0x1958). BotTeamAI keeps the upstream write of `teamleader[32]`, which clears the first byte of askteamleader_time.
- The bot code calls the engine and botlib directly: SV_GetConfigstring, Cvar_VariableIntegerValue, AAS_Time, AAS_AreaTravelTimeToGoalArea and the botlib chat functions. `gametype` is the bot AI's own int at 0x8c153318.

## ai_chat.c

- `src/game/ai_chat.c` (0x80, 8796 bytes) is the 1.17 ai_chat.c without BotVisibleEnemies and without the powerup check in BotValidChatPosition. BotChat_HitNoDeath and BotChat_HitNoKill test `BotEntityVisible(bs->client, bs->eye, bs->viewangles, 360, bs->enemy)` where 1.17 calls BotVisibleEnemies.
- `strcpy` is `_builtin_strcpy`: the "[world]" copy in BotChat_Death is inline. `bot_nochat` and `bot_fastchat` are `cvar_t *` at 0x8c153328 and 0x8c153324.
- DC bot_state_t offsets: thinktime 0x1310, origin 0x1314, eye 0x1330, inventory 0x1340, lastkilledplayer 0x1750 to botsuicide 0x1760, chatto 0x1788, lastchat_time 0x17b8, character 0x183c, enemy 0x1850, viewangles 0x1868, ltgtype 0x1880.

## ai_cmd.c

- `src/game/ai_cmd.c` (0x22dc, 8368 bytes) is an older ai_cmd.c than 1.17: no BotMatch_TaskPreference, no GFL_DROPPED test in BotGetItemTeamGoal, no `lastflagcapture_time`, and the MSG_CTF case sits after MSG_ENTERGAME. TEAM_DEFENDKEYAREA_TIME and CTF_GETFLAG_TIME are 240. BotMatch_WhatAreYouDoing reads the NETNAME variable before the helping and accompanying chats.
- BotGPSToPosition has no hint. Leaving it out shows up as a pool difference in the function before it.
- DC bot_state_t: defendaway_time 0x17e4, arrive_time 0x17f8, ltgtype 0x1880, teammate 0x1884, teamgoal 0x1888, subteam 0x195c, formation_dist 0x197c, checkpoints 0x1a1c, patrolpoints 0x1a20, curpatrolpoint 0x1a24, patrolflags 0x1a28.

## ai_dmnet.c

- `src/game/ai_dmnet.c` (0x438c, 14900 bytes) is an older ai_dmnet.c than 1.17: no AIEnter_Battle_SuicidalFight, no BotFindEnemy call at the top of AINode_Battle_Fight (and its enemydeath delay is 1.5), no CTF test in BotNearbyGoal or in the LTG_RUSHBASE carrier check, GFL_AIR is 16, defendaway_range is 300, and AINode_Battle_Retreat returns 1 when BotLongTermGoal fails. Retreat and NBG test only MOVERESULT_MOVEMENTVIEW.
- The DC bot_state_t has the 32-bit 1.17 layout up to camp_range (0x1808). After it, one float, viewanglespeed, lastflagcapture_time and ctfstrategy are gone, and the six unused fields are `unknown1[0x30]`. ainode is at 0x130c, ms at 0x1840, gs at 0x1844 and ltgtype at 0x1880.

## ai_dmq3.c

- `src/game/ai_dmq3.c` (0x7dc0, 20472 bytes) runs from BotCTFCarryingFlag to BotShutdownDeathmatchAI and is exact with R11. It replaces the ai_botstate.c, ai_waypoint.c and ai_camp.c units, because BotCTFSeekGoals calls BotAggression with BSR, and the code from 0x8dc4 on calls BotSetupForMovement, BotAggression and BotGoCamp the same way.
- It is older than 1.17. BotCTFTeam reads the skin after `/` and compares it with "red" and "blue". BotCTFSeekGoals has no flag status logic: it picks GETFLAG, DEFENDKEYAREA or a 60 s roam with `random()` thresholds 0.33 and 0.66, after BotAggression >= 50.
- ClientName and ClientFromName clean names with fn_8c06bdd4 instead of Q_CleanStr. stristr uses the `_ctype` toupper macro. MFL_WALK is 256.
- BotBattleUseItems has no BotCTFCarryingFlag check. BotWantsToRetreat and BotWantsToChase have no enemy EntityCarriesFlag test.
- BotRoamGoal uses a float loop counter, random signs and `700 * sign * random() + 50` offsets. crandom() is `2.0f * random() - 1`.
- BotFindEnemy loops to MAX_CLIENTS, has no EntityCarriesFlag test and uses `f = 90 + dist / 3` (dist capped at 810). BotSameTeam uses 128-byte info buffers.
- Its D section (0x8c0ff9c0) holds VEC_UP, MOVEDIR_UP, VEC_DOWN and MOVEDIR_DOWN.
- BotAIBlocked keeps the 1.17 test `movetype != MOVE_CROUCH ||` before the first BotMoveInDirection. It folds away but changes the register order. BotAIBlocked also needs the 1.17 declarations.
- VectorScale matches only with the scale in a variable, and every VectorScale and VectorMA in the file has one (BotRoamGoal `len`, BotEntityVisible `scale`, `s = 0.5;`, `s = -dist;`, `s = 5;`). The original macros probably held a local.
- Raw word counts include pool fixups and shifts, so score near misses by aligned instructions.
## ai_main.c

- `src/game/ai_main.c` (0xcdb8, 6760 bytes) runs from BotAI_Print to BotAIShutdown, right after the ai_dmq3 pool; no BSR crosses either end. B is 44 bytes at 0x8c1565bc, C 604 bytes at 0x8c0e406c. It is older than 1.17: no BotTestSolid, reports, interbreeding end-match code or vmCvars; bot_thinktime and memorydump are `cvar_t *`, and botlib and engine calls are direct.
- BotAI returns 19 when the client is not set up and BotAIShutdownClient 23 when it is already down. BotAI_Print uses a 128-byte buffer and has no default case. BotChangeViewAngles uses factor 0.25 and maxchange 300; BotUpdateInput(bs, time) sets serverTime again after the conversion; the regular update interval is +1.
- BotAIStartFrame's last loop must be `if (!bs || !inuse) continue; if (connected == CON_CONNECTED) {...}`; a second `continue` changes the whole register allocation. BotAIShutdown must return 0 inside the restart branch.

## SDK region: syMmu

`src/sdk/shinobi/syMmu.c` matches 0x1183f8..0x118508 (272 bytes, four functions, no fixups) with R13 `-speed`. The sySq code at 0x10fa36.. calls it. Hardware registers must be plain `Uint32 *`: with `volatile`, SHC schedules the MMUCR load and the loop setup in a different order (25 words differ). The module's version string and `sygMmuVer` data are not yet owned. The JSR and SA2 decomps gave the logic only; the C is written independently.

## SDK region: sySq and the size strategy

`src/sdk/shinobi/sySq.c` matches 0x10f9f4..0x10fb60 (364 bytes, four functions, a 100-byte `B` section at 0x8c5302bc) only with `-size`. With `-speed`, SHC rotates the init loops and unrolls the finish loop (384 bytes). The JSR build also compiles its Shinobi SDK with `-size`. syMmu matches with both strategies and stays on `-speed`.

## SDK region: Shinobi modules

All of these match with `-size` (`"strategy": "size"`). `tools/dev/find.py SRC [STRATEGY]` compiles a candidate and finds each function on the disc with fixup slots masked; `tools/dev/sdkpromote.py SRC [STRATEGY] [OFFSET]` probes and promotes. JSR and SA2 gave the logic for the module versions Q3 links; the C is written independently. A module's build string is included only where it is a `char[]` inside the compared C section; the Q3 build dates (Sep 29 2000) are used.

| Unit | Offset | Bytes | Note |
|---|---|---|---|
| syTmr | 0xa6834 | 940 | |
| syBrd (syCblCheckBroadcast, syCblCheck) | 0xa6be0 | 140 | |
| syCbl | 0xb5228 | 36 | |
| syStart (strt2) | 0x108340 | 424 | Host test skips it (declares `void main`). |
| ov | 0x1084e8 | 828 | `ovg_libhdl` is in section `DSGLH`, at 0x40. |
| pdKbd | 0x10a9c0 | 472 | pdSetKbdData and pdSetKbdDataNull are exported in this version. |
| syChain | 0x10b25c | 1220 | |
| syMalloc | 0x10b720 | 1188 | Host test skips it (defines malloc and free). |
| syRtc | 0x10bbc4 | 1604 | Q3's syRtcExecServer has an extra block: unless the byte at 0x8c004020 is 'K', it clears two bytes at an address built from a volatile stack word. |
| syHw | 0x10c208 | 312 | The register table is copied from the disc. |
| pdLcd | 0x10c340 | 112 | |
| pdTmr alarm (fn_8c11d59c) | 0x10d59c | 100 | SA2 pdTmrAlarm logic; that name is not in config. |
| fmMng | 0x10d600 | 1888 | Opens with a static function. The map byte stays uninitialized, as on the disc. |
| syCfg | 0x10dd60 | 584 | `fn_8c0531d8` now imports syCfgInit, syCfgGetSoundMode and syCfgExit by name. |
| syBt | 0x10dfa8 | 108 | |
| pdVibMx | 0x10e014 | 212 | |
| pdMouse 2.02 (fn_8c11e0e8) | 0x10e0e8 | 476 | The loop must be `for (i = 0; i < 4; i++, m++)`. It calls the unnamed pdPnt 2.02 functions at 0x117124... |
| gdDec (gdDecSubcode) | 0x10e2ec | 470 | The 512-byte CRC table is the C section at 0x13e3e0. |
| gdctl (gdFsGetGdDcf) | 0x10e4c4 | 872 | 20 static gdc_* functions; the 80-byte function table is the C section at 0x13e5e0. Also matches with `-speed`. |
| pdTmr | 0x11612c | 632 | |
| fmcrc | 0x116534 | 60 | |
| syBtCfg | 0x116570 | 252 | |
| pdVib | 0x11666c | 1144 | pdVibIsReady needs a dead `volatile Uint32 p; p = port;`. Only pdVibIsReady and pdVibStart have names in config. |
| syExtInt | 0x116ae8 | 656 | SHC drops syExIntDeleteHandler's tail call into syExtIntDeleteHandler, so both names share one address. |
| syExtChk | 0x116d78 | 940 | Version 2.02 with the zip, usb and lan devices only. The G2 read status goes into a local before the test, and the write helpers end with `if (st != 0) { return 0; } return 1;`. |
| pdPnt 2.02 | 0x117124 | 1116 | Its functions have no names in config. The servers step their pointers in the loop increment. |
| gdfshn | 0x109b7c | 2978 | gdFsReqRd32 has a Q3-only hardware check. It matches only with `*tbl`/`*st` instead of `tbl[0]`/`st[0]`, `*tbl = *tbl * 2000` instead of `*=`, and `(Uint32)&p & 0xff000000`. |
| vmsapi (bu) | 0x10c510 | 3240 | The queued calls store the parameters, then the extra fields, then the function code last. In buExecServer the two stores of the Q3 addition take 0 from a local: with six literal zeros SHC keeps 0 in r8. The version word is 0x10047 although the build string says 1.51. |
| syIntChkDump | 0x117d58 | 708 | Address checker trap dump. The event code check is a `switch` (the disc tests it in r0). The 69-entry register address table and the strings are the C section at 0x8c14eb14. The serial print helpers at 0x8c134998.. have no known names. |

The host test defines `_builtin_get_imask`, `_builtin_set_imask` and `_builtin_get_vbr`.

C with `#pragma inline_asm`: syCache 2.01 (0x10ed7c..0x10f704) and syIntCtrl (0x10f7fc..0x10f9f2). See "Approved exceptions, 2026-12-22".

Not C in the SDK: 0x11763c..0x117c00 (1476 bytes) is a C++ modem.lib module (a static initializer at 0x117bd0 runs from the syStart constructor table; it calls osifHookTimerIntr and DspDbSetApi). A C source with the mangled names stands in for it, see "SDK region: modem.lib (SHC 5.0 R27)". 0x117c00..0x117d58 is NexGen `in_cksum` (assembly).

## SDK region: Kamui2

Kamui2 C: `kamui/fn_8c0d9e50.c` (0xc9e50, 20 bytes, size) holds the register write (returns 1) and read at 0xa05f8000 plus an offset, with one shared pool.

Kamui2 C (R11b, "kamui2 Ver 16,5,4,1 Build:Sep 26 2000"), speed strategy, written from the disc because the SA2 Kamui is a newer API: kmChangeStripDepthCompareMode (0xa7aec, 48), fn_8c0b7b1c (0xa7b1c, 68), kmChangeStripTextureSurface (0xa7b60, 108), fn_8c0b7bcc (0xa7bcc, 52), fn_8c0b7c00 (0xa7c00, 36), fn_8c0b7c24 (0xa7c24, 348; the device init object with five callbacks and the version strings), kmEndScene (0xa83d4, 76), fn_8c0b8420 (0xa8420, 40), fn_8c0b8448 (0xa8448, 20) and fn_8c0b845c (0xa845c, 28).

Kamui2 C, size strategy (speed does not match here): fn_8c0cb3ac (0xbb3ac, 576; the 4-entry slot pool at 0x8c52ad68, with volatile globals and `KmPool *volatile p` in fn_8c0cb578 for its parameter spills), fn_8c0cb5ec (0xbb5ec, 60; four stubs returning 120 and a wrapper) and kmWaitVBlank (0xbb658, 128; the counter pointers must be `volatile unsigned long *volatile`).

Kamui2 ends at 0xbe14c; Audio64 follows from 0xbe160 and NexGen from 0xbed28.

Kamui2 C, 0xb7e28..0xba498 (speed unless noted): fn_8c0c7e28, fn_8c0c7e80, kmyCopyFromFrameBuffer, kmyCopyFromTexture, kmyEnableASyncCopy, fn_8c0c85a4, kmyEnableInterrupt, kmySeparatePassInfo, kmySetBGPlane, fn_8c0ca260, fn_8c0ca34c and kmyWaitVBlank (size). The register shadows (0x8c52aad0, ab0c, ab68 and so on) must be volatile. The host test now defines `_builtin_get_cr` and `_builtin_set_cr`.

Kamui2 C, 0xa899c and 0xca1b0..0xcb40c (speed): fn_8c0b899c (with fn_8c0b8a2e; needs `int` parameters on fn_8c0cde4a and `register` locals), kmyClip, kmyCopyToFrameBuffer, fn_8c0da2f4, fn_8c0da304, fn_8c0da314, fn_8c0da324, fn_8c0da69c, fn_8c0da6a8, kmyGetNativeBufferStatus, fn_8c0da700, fn_8c0da7a8, kmyRender, kmyReset, fn_8c0db2d8, kmySetDMAErrorCallback, fn_8c0db308, fn_8c0db30c, kmySetFlickerFilterMode and fn_8c0db40c. Reading the handle into a local pointer first (`c = h->ctx;`) fixed several register choices. Callees at hinted addresses must use the hint name (kmyiCheckNativeHandle, kmyCopyToFrameBuffer), because two names may not share an address.

Matched: Kamui2 fn_8c0dbef8 (0xcbef8, 288, size; with fn_8c0dbfb4), kmyiCheckNativeHandle (0xcb784, 48, size), kmyGeneratePassInfo (0xca334, 52), kmyAllocateFrameBuffer (0xc9e64, 92) and fn_8c0db370 (0xcb370, 52). The fixes were dead `if (0)` blocks, of which two lines remain in kmyAllocateFrameBuffer, and constants held in a local (`one = 1`, `k = 0x100000`, `register KMDWORD z = 0`).

Matched: Kamui2 kmyCopyToTexture (0xb7f48, 344), kmyGetDisplayRegionSize (0xb8fac, 60), kmyAllocateSmallVQArea (0xb7c28, 512, size; three static helpers), fn_8c0ca19c (0xba19c, 40) and fn_8c0ca1c4 (0xba1c4, 40). The last four keep one dead line each.

Matched: Kamui2 fn_8c0db474 (0xcb474, 40; the store order fixes the pool loads) and fn_8c0db448 (0xcb448, 44; the handle parameter is reused for the zero).

Matched: Kamui2 kmyRenderPacket (0xcace0, 236, size; seven functions) and kmyGetDMAHandle (0xca40c, 300, size). kmyRenderPacket needs `extern volatile` on g_8c52ad68 so the loop reloads the packet base, and a local state pointer in fn_8c0dace0 and kmyReleaseRenderPacket. kmyGetDMAHandle needs `count < 32` cases with one `break` each and a dead `if (0) { n += n; }` after kmyZeroMemory. fn_8c0cb3ac.c now calls kmyGetRenderPacket and kmyReleaseRenderPacket by name.

Matched: Kamui2 fn_8c0b8860 (0xa8860, 316, with fn_8c0b88fe; the copy-back twin of fn_8c0b899c), fn_8c0b8838 and fn_8c0b884c (0xa8838/0xa884c, 20 each; `int r = call(); return r;` stops the tail call).

Direct `g_8c527644.x` access and `KmRec x170[2][8]` helped fn_8c0b8094 and fn_8c0b8260; see "Kamui2 late matches" for the forms that matched.

Matched: Kamui2 fn_8c0b7f3c (0xa7f3c, 344, size). `register` changes the code in R11: `register unsigned long *sq` gives the disc registers in the store queue loop. An extra `mov r3,r2 .. mov r2,r3` in address arithmetic means a nested struct member at offset 0 (`x170[x40].r[n].w[i]`).

Matched: Kamui2 kmdk list fn_8c0da828 (0xca828, 208, size; its version strings are the C section at 0x8c0fce74), fn_8c0da368 (0xca368, 164) and fn_8c0b8764 (0xa8764, 156). A dead block that copies one of the function's own statements (`if (0) { l->walk = fn_8c0da828; }`) changes SHC's register choice where `x += x` blocks do not.

Matched: Kamui2 kmSetHSyncCallback and kmSetVSyncCallback (0xbb628/0xbb640, 24 each, `debug`: the 8-byte frame with a tail call is `-debug` code), kmyAllocateArea (0xb7b7c, 172, size; the bit tests as `(flags & 1) != 0` stop SHC reusing one value), fn_8c0db538 (0xcb538, 212, size; the flicker field must not be volatile), fn_8c0db60c (0xcb60c, 224, size), kmyMoveParameterBoundary (0xca7b4, 116, speed; `s->start = s->boundary - 256`) and fn_8c0db3a4 (0xcb3a4, 104, speed).

Some other Kamui2 members are `-debug` too: parameters homed and reloaded from the stack point to it. Parameters the disc keeps on the stack across the first call come from local copies made after it; a tail block shared by several loops is a label inside the last loop.

The Kamui2 objects 0xbb018..0xbe14c are matched, see "Kamui2 late matches".

Kamui2 C (speed): fn_8c0c79b4 (0xb79b4, 456; the Q3 form of SA2 kmAdjustDisplayCenter, with g_8c52aab0 as one volatile struct so member addresses derive from each other), fn_8c0ca068 (0xba068, 44; now in fn_8c0c9d6c.c) and fn_8c0ca094 (0xba094, 264; the 252-byte local needs named fields, stored in disc order).

Partial: in `build/k_f/`, kmyAllocateSmallVQArea (0xb7c28, size, 2 words, r2/r3; needs SA2 kmiVQalloc forms and an import for `__quick_odd_mvn` 0x8c0c5274), fn_8c0ca19c and fn_8c0ca1c4 (r2/r3), fn_8c0c912c (the disc reloads h and n from stack slots) and the 0xb80a0..0xb8568 region-array object (SA2 kmiCreateRegionArray; far off). Not started: 0xba518..0xbab54, 0xb8628..0xb8fac and 0xb918c..0xb946c.

Kamui2 C (size): fn_8c0c9328 (0xb9328, 216; DMA state reset and interrupt handlers) and fn_8c0c9400 (0xb9400, 144; four callback helpers).

Kamui2 C (speed unless noted): fn_8c0da238, fn_8c0db49c, fn_8c0dc058 (size; needs `changed = p->dirty; changed &= ~p->mask;`), fn_8c0dc19c, raHStripBuffer (kmiHolizontalStripBufferArray), kmiGetITPCurrent, fn_8c0df0a8, kmySetBackGroundDepth, kmySetCheapShadowMode, kmySetCullingValue, fn_8c0df1b4, kmySetYCoefficient and kmyclamp (kmySetColorClampMAX and MIN).

Partial: in `build/k_g/`, the 0xcbef8 object (one register), 0xca9dc (two register pairs), 0xcf0d4, 0xca538 (`__quick_evn_mvn` table copy with speed scheduling) and 0xcb7b4..0xcb940 (loops neither unrolled nor hoisted). Not started: the memory manager 0xcb954..0xcbef8 and 0xcb1e8. 0xce9a8..0xcf058 is runtime math, not Kamui2.

The Kamui2 video object 0xba518..0xbaec4 (SA2 video_kamui_lib) is matched, see "Kamui2 late matches".

Kamui2 C (size): the memory manager fn_8c0db954 (0xcb954, 1444; eight exports, the list helpers global so outside objects can `jsr` them; heap struct g_8c118278), fn_8c0db090 (0xcb090, 584; sync status and h-blank line setters; needs a local `one = 1`, `register` on status and a never-true `(!mode) & 0x20` test) and the VQ slot free fn_8c0c89d8 (0xb89d8, 324).

Matched: the Kamui2 allocator object 0xb8b1c..0xb8fac (1168 bytes, size; the SA2 move_frame forms are kept). See "Kamui2 late matches" for fn_8c0c8c48.

Negative: the SA2 Kamui flags (`-speed -noloop -macsave=0 -extra=a=800`) match no Q3 Kamui2 function. `-extra=a=800` pads each P section, and without it the bytes equal `speed`. `-optimize=0` matches two 14-byte wrappers (0xa8838, 0xa884c; `build/rt_d/opt0/`), but they need no new strategy: `int r = call(); return r;` matches them too.

Matched: Kamui2 kmChangeStripClampUV (0xa7a84, 72), fn_8c0b7acc (0xa7acc, 32), kmChangeStripBlendingMode (0xa79d8, 172, size; its table initializer is the C section at 0x8c0fa8e8), fn_8c0b8478 and its twin fn_8c0b84f0 (0xa8478/0xa84f0, 120) and kmFreeTexture (0xa8800, 56). The first three each keep a dead `if (0)` line. fn_8c0b8478 and fn_8c0b84f0 use the global struct directly and need none. kmFreeTexture assigns both calls to one local, which stops the tail call.

Partial: Kamui2 near misses in `build/nm_3/`. kmSetDisplayMode (0xa7d80, `k7d80b.c`) has one instruction pair out of order. kmSetVirticalFilterMode (0xa7e9c, 160, size) is matched: use `g_8c527644.x` directly, without a pointer local. 0xa8acc (`o8.c`, 16/116 words) is the SA2 kmSetVertex SEND macro shape. kmStartStrip (`ss4.c`) swaps r11/r12. 0xa8764 (`k8764.c`) is 2 words off.

## SDK region: names from the R11b ELF libraries

The `Libraries/Mwerks/*.elf.lib` files of the Katana R11b SDK are ar archives of ELF objects with symbols and relocations. A masked search of their code sections gives the exact name, size and neighbours of nearly all open SDK code on the disc. The object header names the tool: `A_SH` (assembler), `C_SH` (compiler) or `CPP_SH` (C++).

## SDK region: modem.lib (SHC 5.0 R27)

- The C++ modem.lib modules lie within 0x11763c..0x13da00, among other SDK units. C and C++ front ends give the same code, so a C source with the mangled names stands in.
- SHC 5.0 Release 27 (Katana R4) with the `modem` strategy (`-size -round=nearest -macsave=0 -extra=a=400`) gives the `mov Rn,r0; nop` pattern. `-extra=a=400` adds the SH-4 `nop` after a copy into r0 outside a delay slot. Without this option R27 has no `nop`, and no option gives the pattern with R04, R08, R11 or R13.
- `build/mdm/offsets.txt` maps each module to its offset. `build/mdm/libmap.txt` lists the sections, exports and imports of the R11b modem.lib. The SA2 `sdk/modem` files give the logic; the disc version is a little different.
- Some modules also have a C++ constructor pointer in `_INIT_`, and some a destructor pointer in `_END_` (0x108300 to 0x108334). Each unit defines its own pointers after `#pragma section SG_INIT_` or `SG_END_`.

## Dead copies and register choice

`if (0) { x = 0; }` changes the weight of a variable. A dead copy of a nearby statement that accesses memory, for example `if (0) { lc->clc->serverAddress.type = 2; }`, can rotate the r2/r3 temporaries or give a constant a register. `switch (0) { default: ret = 1; }` and `if (1) { }` add a block boundary, which changes delay slot filling and tail sharing. The same constant set in each branch makes SHC hoist it to a register.

## SDK region: hand-written assembly

These modules are assembly in the SDK. SA2 keeps the Shinobi ones as `.src` files, and each one uses instructions or a layout that SHC does not emit from C. Each `.s` unit is written from the disc instructions.

| Unit | Offset | Bytes | Evidence |
|---|---|---|---|
| runtime/__bfxbu.s | 0xb524c | 26 | Bit-field helper with a non-standard register interface. SA2 keeps `__bfxbu.src`. |
| shinobi/mpasm.s | 0x124ca8 | 20 | SWAP.B/SWAP.W loop that reverses the byte order of longwords in place. JSR keeps `mpasm.src`. |
| nexgen/ngip_cksum_s.s | 0x117c00 | 344 | ADDC carry chain and a jump into an unrolled loop, which SHC does not emit. R11b NexGen member with the Hitachi assembler id. |
| shinobi/syIntChkIsr.s | 0x10f704 | 248 | Bank register saves, FRCHG, a jump to the boot ROM hook. R11b member `syIntChkIsr_`. |
| shinobi/lcdasm.s | 0x111810 | 176 | DT loops with post-increment loads. R11b member `lcdasm_`. |
| shinobi/gdc_lib.s, kcfg.s, sybtfl.s | 0x1163a4 | 260, 60, 80 | Jumps through the boot ROM vectors at 0x8c0000bc, b0 and b8. R11b members `gdc_lib_`, `kcfg_`, `sybtfl_`. |
| kamui/kmiMemCopy.s | 0x117580 | 188 | FSCHG pair moves. R11b Kamui2 member `kmiMemCopy`. |
| shinobi/syIntIsr.s | 0x11801c | 988 | VBR entry stubs, MOVA to data inside the code, RTE. Its data words (syIntLastStack and the others) are part of the unit. |
| shinobi/vmsasm.s | 0x11a484 | 48 | Post-increment copy loop, SWAP.B. SA2 `vmsasm.src`. |
| kamui/kmiasmcallback.s | 0x11aae0 | 124 | Stack switch with full FPU save. R11b Kamui2 member `kmiasmcallback`. Its two stack words are imported as `_g_8c549444` and `_g_8c549440`. |
| nexgen/ngos_shc_s.s | 0x10e2e0 | 12 | ngBSwap16 and ngBSwap32. The R11b member has only the assembler's tool id (A_SH), and R11, R13 and R27 emit no SWAP for six C forms. |
| audio64/acutils.s | 0xbebc0 | 204 | acDebugBreak, acCkset_imask, acOCBI, acOCBP and acOCBWB. A_SH tool id, BRK, OCBI/OCBP/OCBWB. |
| shinobi/strt1.s | 0x0 | 48 | The program entry. SA2 and JSR keep `strt1.src`. |

## SDK region: sh4nlfzn runtime assembly

`src/sdk/runtime/` holds the runtime members that SA2, JSR and SA1 all keep as `.src` files: `__divls` 0xa6c6c, `__divlu`, `__modls`, `__modlu`, `__q_mvn` 0xa6f48 (17-entry jump table), `__s_mvn`, `__s_scpy`, `__strcmp` (to 0xa7138), `longjmp` 0xa72f0, `setjmp` 0xa7650, `__q_fmvn` 0xb5268, `__q_scpy` 0xb530c, `__bfsbu` 0xc8e6c, `__bfswu` 0xce94c, `__bfslu` 0xd0f20 and `__divws` 0xd2aac. Sizes and exports follow `config/sdk-hints.tsv`. The zero-divisor paths store 0x44e in `_errno` (0x8c527348); longjmp's value word is imported as `_g_8c526c08`.

The other sh4nlfzn members in the hints are C in all three reference decomps. They are matched as C units (next section).

## SDK region: sh4nlfzn runtime C

Hitachi built its C runtime with default optimization, not with the game's `-speed`. Two fixed strategies in `tools/compiler.py` give these flags:

* `runtime`: `-cpu=sh4 -endian=little -fpu=single -round=nearest`. Use it for the string and float members.
* `runtime64`: `-cpu=sh4 -endian=little`. Use it for members that work in double precision, such as `_unpack`, which takes a double. The FPSCR writes around the calls in `_unpack` come from this mode.

| Unit | Offset | Size | Strategy | Notes |
| --- | --- | --- | --- | --- |
| memcmp, memcpy, memmove | 0xa7364, 0xa7398, 0xa7458 | 52, 190, 68 | runtime | memcpy copies longs, shorts or bytes, backwards when s1 >= s2. |
| strncat, strncmp, strncpy, strrchr, strstr | 0xa77cc, 0xa7804, 0xa7844, 0xa7874, 0xa78b4 | 54, 62, 46, 64, 124 | runtime | strstr calls strlen and memcmp. |
| _in_coss, _in_sins | 0xb6cf4, 0xb6f68 | 264, 276 | runtime | Octants of pi/4 through `_in_fmods`. The cosine series at 0x8c0d8ea4 has no hint name, so it is imported as `fn_8c0d8ea4`. |
| _a_sins, _i_asins, _i_atans, _i_fmds, _i_ldes, _in_exps | 0xc8ec4 to 0xc9390 | 36, 244, 484, 244, 192, 376 | runtime | Inline float classify, truncate and Horner helpers. The coefficient tables are the units' `C` sections. |
| _a_atans | 0xce984 | 36 | runtime | |
| _add, _div64, _lsft, _lsfts, _rsfts, _sub, _rsft | 0xd0f58 to 0xd2dac | 72, 404, 70, 76, 86, 120, 74 | runtime | Byte-array arithmetic. `_lsfts` and `_rsfts` have no return for a shift of 8. |
| _unpack | 0xd19ac | 264 | runtime64 | Calls `_mvito4b` at 0x8c0e2c0c. |
| fn_8c0e0fa0, fn_8c0e0fc0 | 0xd0fa0, 0xd0fc0 | 30, 256 | runtime | Two members with no hint name: an all-zero byte test and the 10^n scale of an unpacked double. The shift helper at 0x8c0e187c takes an `int` bit count; with `short` SHC drops the sign extension. |
| fn_8c0e15d0, fn_8c0e1640, fn_8c0e16ac, fn_8c0e1978 | 0xd15d0 to 0xd1978 | 112, 108, 36, 52 | runtime | No hint names: the fraction multiply (`*bexp = *bexp + aexp`, not `+=`), the float pack, the 5^n table copy (its 28-entry table is the C section) and a second memcmp. |
| fn_8c0e2b40, fn_8c0e2c28 | 0xd2b40, 0xd2c28 | 204, 152 | runtime | The 8x8-byte fraction multiply needs the product in its own `unsigned short` before `t += prod`. The 10^n builder needs `p++` before `i++` and `m >>= 1` before `k++`. |
| fn_8c0e2afc | 0xd2afc | 68 | runtime64 | Double classify (0 finite, 1 NaN, 2 infinity). It needs `p--;` as its own statement. |
| _mvito4b, fn_8c0e333c | 0xd2c0c, 0xd333c | 28, 30 | runtime | Big-endian stores of a long and a short. They need an index loop (`to[i] = *from >> (24 - i * 8)`); a pointer loop adds an entry test. |
| abs | 0xa7138 | 14 | runtime | |
| atof, atoi, memset, sprintf, sscanf, strcat, vsprintf | 0xa71e8 to 0xa7980 | 12, 12, 24, 60, 60, 30, 40 | runtime | sprintf and sscanf use the project's VA_START form. strcat copies through `unsigned char` locals. The host test skips the units that call the conversion engines below (atof, atoi, sprintf, sscanf, vsprintf). |
| fn_8c0b79a8, fn_8c0b79c0 | 0xa79a8, 0xa79c0 | 24, 24 | runtime | Wrappers of 0x8c0ca19c (mode 0, and mode 11 with 0x8c527fa8). Names unknown. |
| fn_8c0c6bc0, fn_8c0c6bdc | 0xb6bc0, 0xb6bdc | 28, 88 | runtime | The arc cosine and two-argument arc tangent kernels. The pi and -pi constants at 0x8c0fce18 and 0x8c0fce48 have no known names. |
| fn_8c0d8ea4, fn_8c0d9374 | 0xc8ea4, 0xc9374 | 32, 28 | runtime | The cosine series (the twin of `_app_sins`, its table is the C section at 0x8c0fcd40) and the log10 kernel (log10(e) times the log kernel). |
| fn_8c0c5374 | 0xb5374 | 3712 | runtime | The scan engine under sscanf, one object with five static helpers (integer, float, set, next byte, put back). Logic follows the `_fmtin` C in the sonic-adventure reference. |
| fn_8c0c61f4, fn_8c0c6934, fn_8c0c6b3e, fn_8c0c6b96, fn_8c0c6ba6 | 0xb61f4 | 2508 | runtime | The print engine under sprintf and vsprintf, one object with its integer, write, terminate and error helpers. Logic follows the sonic-adventure-2 `_fmtout`. It needs both structs reached through pointer locals, `bp = &buf[0]`, a dead `if (0)` in the stream checks, and FPSCR PR cleared in three statements after the float call. The host link skips it, because the FPSCR intrinsics have no host form. |
| fn_8c0c6c34, fn_8c0c6c94, fn_8c0c6dfc, fn_8c0d9508, strchr | 0xb6c34, 0xb6c94, 0xb6dfc, 0xc9508, 0xa77a0 | 96, 96, 364, 300, 28 | runtime | The ceil, floor, power and log kernels and strchr. Each matched once shaped like the sonic-adventure-2 reference: an inlined truncation helper with a sign test nested around `x != r`, an else after each early return in the power and log kernels, the mantissa rewritten through `*(long *)&m`, and a separate cursor in strchr with the c test first. |
| fn_8c0e16d0, fn_8c0e187c, fn_8c0e2cc0 | 0xd16d0, 0xd187c, 0xd2cc0 | 340, 132, 236 | runtime | 10^n, the sticky bit and rounding, shaped like the sonic-adventure-2 `_power`, `_setsbit` and `_rnd`: a 9-byte product with an unused 12-byte array for the frame, a `register` cursor with for loops, and empty if and else arms around the round-up tests. |
| fn_8c0e1254 | 0xd1254 | 744 | runtime64 | The decimal exponent estimate of a double (`_log10` in the sonic-adventure reference) with its static frexp and modf splits, in the reference's shape. |
| fn_8c0c707c, fn_8c0c72e8, fn_8c0c76f0 | 0xb707c, 0xb72e8, 0xb76f0 | 540, 1032, 708 | runtime | The tan kernel (P/Q rational by quarter of pi/2; the fmods result in its own float read through `*(long *)&y`, else after each return, octants 2 and 3 share `neg++`), strtod under atof (written from the disassembly; double is float here, so the 8-byte layout writes pass the end of `double d`, and the f/l suffix needs an empty if) and strtol under atoi (the SA2 shape). |
| fn_8c0d9634, fn_8c0d96c0, fn_8c0d96e8 | 0xc9634, 0xc96c0, 0xc96e8 | 140, 40, 1896 | runtime, runtime, runtime64 | The digit-string to float builder (`_stf` in the sonic-adventure events), the 512-byte format limit check (`_strchek`, errno 0x450) and the float formatter with its static round helper (`_xtostr`, double precision). |
| fn_8c0de9a8, fn_8c0deb68 | 0xce9a8, 0xceb68 | 448, 172 | runtime | An 8-byte integer times 10^n as a float, and times 10 plus a digit (`_calcfpow` and `_calcint` in the sonic-adventure events), in the reference's shape: a 20-byte fraction for the frame and a dead `if (0)` that moves two registers. |
| fn_8c0ded44 | 0xced44 | 788 | runtime64 | A double as an integer of n digits and a decimal scale (`_xti` in SA2), in the reference's shape with its `goto retry` loop and copies before each memcmp. |
| sin, cos, ceil and six unnamed float wrappers | 0xa7148 to 0xa7930, 0xb7298 | 80 each | runtime | Each calls its kernel and sets errno to 0x44d (NaN) or 0x44c (infinity). `errno` must be `volatile`: otherwise SHC loads its address once. The names come from the game's imports; 0xa7198 is the two-argument wrapper that g_utils calls as `fn_8c0b7198(y, x)`. The host test skips sin, cos and ceil, which clash with the host libm. |

The float units import the runtime constants (`_IFNANS` at 0x8c0fcdf8 through `_NLOGE2S`) by their library names. Some Q3 coefficients differ by one ulp from SA2's (`_in_exps`, `_i_atans`). Take them from the disc bytes.

Partial: the integer-to-digits helper at 0xcec14 (`_its` in SA2, `build/rt4/its.c`). The SA2 shape gives a 48-byte frame; the disc has 44, keeps 8 - skip in a register and makes each zero fresh where R13 keeps 0 in r8. Update: `build/nm_8/its5.c` has the 44-byte frame and is 8 words off. It uses a `len = 8 - skip;` local and two dead `if (0)` blocks. The two loop temporaries take stack slots @16/@20 in the opposite order.

Matched: qsort at 0xa7504 (332 bytes, runtime, R11), `src/sdk/runtime/qsort.c`. SHC computes an expression in the register of its target, so the midpoint assignment is inside the `pv` expression. The comma form `(mid = .., j = hi, i = lo, mid)` is inferred; it gives the scheduler the order that the disc has. `(void)&mid;` gives the stack slot order.

The host test gives the exports of assembly units inert stand-ins, as for other bound imports, and maps `_builtin_tas` for kdapi, mpapi and mpdrv.

## SDK region: Audio64

No reference decomp has Audio64. The C is written from the disc. Its error strings give the function names. The units match with `-size`: most with R13, but accmdqueue, amvoice, amheap, ac and amsound with R11. With `-speed`, SHC inlines small functions of the same file, but the disc calls them with BSR. With `-size`, SHC also keeps some common subexpressions in stack slots, as the disc does. The small modules below give the same bytes with both strategies.

| Unit | Offset | Bytes | Note |
|---|---|---|---|
| audio64/amerror | 0xbec8c | 156 | The state is one static struct: an unused word, the 256-byte text and the code. |
| audio64/a64dma | 0xbe160 | 40 | a64DmaResumeAll and a64DmaSuspendAll return nonzero when syG2DmaResumeAll or syG2DmaSuspendAll returns 0. |
| audio64/acerror | 0xbe704 | 160 | The ac-layer twin of amerror. Its text and code are at 0x1b8 and 0x2b8 in the shared ac global struct at 0x8c526c0c. No string names the functions, so they keep `fn_` names. |
| audio64/acg2 | 0xaabf8 | 1020 | G2 access to AICA memory with DMA suspended and the FIFO drained. Its D section is one volatile word at 0x8c10f390. acCkset_imask is imported from the assembly unit `audio64/acutils.s`. |
| audio64/acint | 0xaaff4 | 792 | ARM interrupt and polled message dispatch. Its D section at 0x8c10f394 holds the statics; the polling rate starts at 1. |
| audio64/acsystem | 0xab30c | 1516 | The volume lookup takes a `Uint32` and copies it into a `Uint8` local only on the table path; with a `Uint8` parameter SHC also extends the plain return. Its D section is the installed flag and the 256-byte volume table. Four helpers print acSystemGetIntArrayStartOffset strings, so they keep `fn_` names. |
| audio64/aminit | 0xcc28c | 236 | amInit and two unnamed helpers (shutdown and the state address). |
| audio64/ambank | 0xd1ae0 | 2620 | Two more MIDI fetchers reuse the amBankFetchMidiPpqn strings, so they keep `fn_` names. Each function uses if/else chains, not `switch`. |
| audio64/a64file | 0xd2df8 | 1348 | GDFS file access. The B section is a 40-byte static: 8 handles, a chain handle and a ready flag. a64FileLoad is `Open && Read && Close`; the free-slot loop needs an unsigned index. |

Negative: a second permuter pass (seed 17, 600 to 900 s each) improved none of these, all matched since. Words off at the time: cg_draw fn_8c038a04 2, ui_atoms fn_8c0adfa0 2, fn_8c0ae846 2, fn_8c0aea14 5, _amHeapAllocFromTop 2, _amHeapAllocFromBottom 12, kmyAllocateNativeCommandBuffer 5, acDigiSetSampleRate 2.

Matched: acCmdQueue at 0xbe188 (1404 bytes, size, R11, `src/sdk/audio64/accmdqueue.c`). The checks are an assert macro with a ternary: `(x) ? (void)0 : acDebugBreak()`. With an `if`, SHC keeps the acDebugBreak address in r13; with the ternary it loads the address again before each call, as the disc does. In the direct send function the table pointer is `volatile Uint32 *`.

Matched: acTransfer at 0xbe7a4..0xbebbc (1048 bytes, size), `src/sdk/audio64/actransfer.c`.

amVoice at 0xd0ae8 (1080 bytes, size) is exact with R11 and is now `src/sdk/audio64/amvoice.c`. The dispatcher fn_8c0e0b5c needs a ternary on userCallback.

Matched: amHeap at 0xcf27c (3012 bytes, size, R11), `src/sdk/audio64/amheap.c`. The fingerprint is read through a local pointer (`mark = (Uint32 *)&fingerprint[0]; ... *mark`); this fixed the r9/r10 swap in _amHeapAllocFromBottom. The unused read in `(block.start, *mark)` makes SHC load r4 before r5. The volatile local `blk`, `volatile` on `alignment` and on the first `heap.top` read, and one dead `if (0)` block are inferred; the match fails without any one of them. amHeapPurge needs two separate ifs, amHeapFree a nested if.

Matched: the ac object at 0xa8f00..0xaabf8 (7416 bytes, size, R11; acSystem, acDigi, acDsp, acMidi and acCd), `src/sdk/audio64/ac.c`. SHC shares literal pools across its functions, so it is one unit. 0x8c526c10 is a `Uint32 *` to the driver area at +4 in the ac global; the counter at 0x8c10f388 is `volatile`. The dead blocks are inferred. Lessons:

- `ipc[58] + (Uint32)ipc` stores and reloads the pointer as the disc does. The same read as a struct member at 0xe8 gives a register copy.
- SHC folds a float condition later than an integer one. `flag = 0.0f ? 1 : 0;` gives its own `mov #0`. A plain `= 0` was the third use of 0 in acDigiMultiPlay and made SHC keep 0 in a saved register.
- `if (0.0f) { port = pitch; }` keeps `pitch` live in r4; the same code under `if (0)` does not. At the start of an else it also shifts the scratch registers r1 to r3 (acDigiOpen).
- A nested `?:` in a comparison gets a scratch register (r3). The same value in a local gets r4 or r5 (sample count in acDigiOpen, with separate tests for types 2 and 3).
- In acDigiOpen only the NULL address error (with the `err:` label) and the sampleRate error use `code`/`msg`. The others are direct calls.
- `z = 0; fnum = octave = z;` gives the zero stores in the disc order.
- acDigiPlayWithParameters needs `if (0) { pan++; }`, `v = v ^ 0xff` (not `^=`) and its order of the locals.
- acDigiSetFilterEnvelope also matches without dead code: `hi = lpslnk & 0x18; hi |= (1 & (voff ^ 1)) << 5;` and `(a4 << 16) | (b0 << 10) | b3 | (b1 << 5)`.
- 0xa9e06 is acDspSetQSoundAngle. The amSound message has this name; two of its own messages say acDigiSetQSoundAngle.

Matched: amUtil at 0xd251c (1424 bytes, size, `src/sdk/audio64/amutil.c`). amUtilGetMsPerIrq needed `a` in the multiply and `b` in the second divide. The jump stubs at 0xbe14c (`fn_8c0ce14c.c`, 20 bytes) pass through to syChainAddHandler and syChainDeleteHandler.

Matched: kmyAllocateNativeCommandBuffer at 0xc9ec0 (104 bytes, size, R11). It has the form of kmyAllocateFrameBuffer. A plain `KMDWORD aligned` gets its own stack slot, which explains the reload after `*first = 0`. One inferred dead block (`if (0) { *first = 1; first += 1; }`) selects the scratch register.

Matched: amSound at 0xcfe40 (3240 bytes, size, R11), `src/sdk/audio64/amsound.c`. amSoundPlayRaw was the last function. Its lessons:

- `address &= C;` and `address = address & C;` give a different number of variables. That changes the tie in the stack slot sort, so it can swap two slots far from the statement.
- The parameters that are copied to locals, and the order of the copies, set the load order at the function start. Here only aicaAudioType and mixerChannel are copied, in that order. Simulate the scheduler (kodachi `superscalar_sched.c`: height sort, then two instructions for each cycle), list the input orders that give the disc order, and make only those forms.
- Two zero locals: the order of the assignments sets the store order only. The slots are a separate tie.
- Parameters that are used again as loop values (type as loop end, sizeInBytes as loop middle) give r12 and r8.
- Score a form behind the real unit text. Stubs for the callees give false results.
- Inferred: a dead `if (0) { pan = 0; }` and `volatile Uint32 retries` in the close-all helper.

## SDK region: NexGen

Some members of NexGen.lib are built with `-size -debug` (`"strategy": "debug"`). `-debug` keeps parameter stack homes and drops tail calls; its symbol records are skipped when the object is read. ngIfGetOption matches with a local (`err = netp->cntl(...); return err;`). Matched: ngIfSetAddr (0xadbe4, 68), ngIfGetOption (0xadc40, 34) and ngIfGetPtr (0xadc64, 60; `strcmp` is `_builtin_strcmp`).

NexGen objects matched with `debug` (one unit per library member; unnamed functions use `fn_8c...`): 0xadca0, 0xae6d4, 0xaec34, 0xaec54, 0xaecbc, 0xaed04 (varargs fcntl), socket/sendto/recvfrom, 0xb1b8c..0xb1c3c, ngExit, ngPppStop, 0xb2ec4, ngPppGetState, 0xb5030, 0xb5194, 0xbed28, the mdmOpt stubs, ETD_DlcWait, ngArpRequest, 0xbfacc, ngEtherInput, ngIfBufAttach, ngSoIsConnected, ngSoLookup, ngDevioIntr, 0xc2014, ngPppifInit, ngPppifOpen, 0xc497c (PPP phase events), 0xc6da0, ngInetATON and 0xcc87c. Forms that matter: assignment inside the test (`if ((so = f()) == 0)`), `int r; r = f(); return r;` to stop a tail call, local pointers for hoisted global addresses, and varargs prototypes, where SHC passes the last named parameter on the stack too.

Matched: 0xaef3c (TCP template, 332). SHC packs bit-fields from the top bit, so `off`/`x2` are `unsigned int` bit-fields after a 24-bit pad in a union with the byte. Also ngSockBufAlloc, ngSockBufFree, ngPppifClose, 0xbfcc0 (Ethernet output) and 0xcc934. The buffer-enqueue macro sets the tail in both branches; `x &= ~A; x |= B;` and direct global queue access matter.

Also matched: 0xb2560, 0xb27b8, 0xb3a34, 0xb3c54, 0xb3d88, 0xb4a2c, 0xc0574, the connect function 0xc0920, 0xc0de4, 0xc0e28, 0xc0ef4, 0xc1128, 0xc1158, 0xc74c4 and the socket option object 0xccc30. SHC does not rescan a macro name passed as an argument; casting optval to a struct stops hoisting of `optval+4`; `goto again` loops stop invariant hoisting. The ppp FSM object 0xc4adc (16 functions), 0xc17b0, 0xc2270, 0xc2430, 0xc245c, 0xc2488 and ngSoAlloc/ngSoFree also match. ngRawPrintf (0xcd8e4, 1160) matches. The PPP option get/set function 0xc2db4 (1352, size; LCP and IPCP sub-structs through local pointers set in pool order) matches. Four `size` objects at 0xc24f4 (iov scatter copy), 0xc25a4, 0xc25b8 (Park-Miller rand) and 0xc25e4 (varargs ngRawPrintf wrapper) match; NexGen mixes `debug` and `size` members, and members with tail calls are `size`. tcp_output 0xc11b4 (1532) matches with `unsigned char` bit-fields: SHC calls `__bfsbu` for them and `__bfslu` for `unsigned int` ones. NexGen files mark such fields with `BF_EXT`, defined as `__extension__` under GCC and empty under SHC, so the C89 host build accepts them. The dialer object is one unit, 0xc7604..0xc8e6c. 0xb506c gets the disc layout only with `-speed`.

Partial NexGen (drafts in `build/ng_A`..`build/ng_D`, see each RESULTS.txt): modem driver 0xab8f8 (`build/ng_D/modem_best.c`, right size; fn_8c0bbb70 needs `m = old; m &= ~0x78;` and still swaps r6/r7 between `dev` and the constant 8 in 64 declaration, clear and compare forms), ETD 0xac124 (size, 17 of 20), ARP 0xad644, rawip 0xae73c, ip_input 0xadf6c (size), udp_usrreq 0xb1782 (part of the size TCP object from 0xaf088), PPPoE 0xb2f6c, DHCP 0xb3dd0, IP output 0xbffa4, CHAP 0xc353c (10 of 11), IPCP 0xc3c60 (7 of 8), VJ 0xc5994, DHCP 0xc690c, flash config 0xc6ed8 and the dialer 0xc7604 (16 of 28). The common blocker: the disc loads global addresses into callee-saved registers at entry and picks other r1/r2/r3 temporaries. The buffer-enqueue macro, with the tail set in both branches, later gave the entry loads.
Negative: on four of these drafts, `-loop`, `-noloop`, `-rtnext`, `-nortnext`, `-inline`, `-aggressive=1..3` and `-structreg=1..2` (added to `-size -debug`) change no byte. `-goptimize` adds object records the reader does not accept.

Partial (`build/ng_A`..`build/ng_D`, RESULTS.txt in each): the 0xadcb8 ifnet object, 0xcc720, 0xcc7d0, ngDevcbAlloc/Free, 0xcd718, 0xb3898, 0xb506c (looks like `-speed`), the LCP object 0xc437c (fn_8c0d4494 spills the other variable), dns_util (dns_read_name, one register), the VJ compression object 0xc5994 (BSD slcompress) and DHCP 0xc690c. Most differ only by r1/r2/r3 choice. 0xcdd6c..0xce94c is an MD5 object without parameter homes.

Partial: 0xab8f8..0xadbe4 is NexGen, not Audio64. It has four objects: the NexGenModem "Trisignal" serial driver (0xab8f8..0xac124), the ETD LAN driver (0xac124..0xad0c0; its strings are in the D section at 0x8c10f4d0), the DCLAN glue (0xad0c0..0xad644) and ARP (0xad644..0xadbe4). `build/nm_12/dclan.c` (size) is 1420 bytes against 1412: open, close and two callbacks are exact. In start, receive and send-done, the disc loads constants and the free queue into callee-saved registers at entry, and R13 does not.

Later NexGen matches (all `size`): 0xc207c (dio ioctl, 500), 0xc22e8 (328), 0xc33dc (PPP output, 352), 0xc6248 (PPPoE discovery, 1244), 0xc6dd8 (256) and 0xcc490 (IP option control, 656). Forms:
* An embedded assignment, `(drv = dev->drv)->ioctl(drv, 0, 10, val)`, stores the pointer on the stack and uses it from a register. The host build needs a comma form under `#ifdef __GNUC__` (`-Wsequence-point`).
* `volatile` on the fields that an interrupt changes (`rd`, `count`, `owpos`, `ocnt`) gives the load order of the disc.
* Dead copies of the function's own statements, placed at its start, put global addresses and constants into callee-saved registers at entry.

## Host test, 2026-12-22, 20:35

`tests.test_host` passes, and `match` is verified. New units had added about 385 gcc messages, and these had stopped the test before the link and the behavior checks.

* Source: (void) uses, casts and prototypes, each kept only when SHC gave the same object. Where a fix changes the bytes, or the original code is the cause, the file has a `#ifdef __GNUC__` pragma with the reason. `-Werror` and the test flags did not change.
* Harness: dc_main.c is skipped (it declares `void main`), exports of skipped units get stand-ins, and semantics.c defines fsrra, ftrv, prefetch and the fpscr builtins.
* Original bugs that gcc shows: DC_read prints an unset `err`, `ret` in fn_8c054c8a can be unset, and the scoreboard passes an unset colour to its team score line.
* Files with `#line` report other path names in the gcc output.

## Status 2026-12-22, 16:06

4,123 of 4,123 hinted functions (100%), 758,600 of 758,600 function bytes; `match` verified.

syIntInit (0x10f81c) was the last one. SHC hoists the address of the third store in source order, and the disc hoists the second. The cast `(void (*)(void))syIntMasterISR` on the stored handler gives the disc order. Without effect: all 576 pairs of store orders, the order of the extern lines, and unused locals. Method: put 100 variants of the function in one file, compile once with `-code=asmcode`, and read the store order from the listing. This tests about 5,600 forms in 74 seconds.

Plain forms that replaced dead `if (0)` and `if (0.0f)` lines: the same statements in both arms of an `if` (SHC merges equal tails), and one local for a constant that is used in many places. kmyGetDisplayRegionSize keeps its dead line; the exact form without it needs three gotos. roc_wa `_MonitorK56Train` keeps the SA2 line.

acDigiOpen and acDigiSetSampleRate are exact with a command union (`init[4]` and `cmd`) and plain `= 0` initializers.

At 19:27: 152 dead lines (31 of them `0.0f`), `match` verified. New forms: one `volatile` struct in place of two `volatile` locals gives the stack slot order (fn_8c0ce0b2, fn_8c0dbeba); a call in both arms with the constant 1 or 0 (fn_8c0df088); `offset = tw->maxOffset;` in CM_TraceThroughTree.

At 20:15 the cleanup ended: 152 dead lines in 68 files, `match` verified. For most of them, a recorded search found no plain form that matches; the syMalloc line was only tested by removal.

* cgame: cg_draw 1
* dc: dc_flash 1, dc_gl 4, dc_maple 1
* renderer: tr_bsp 3, tr_shade 1
* sdk/audio64: ac 4, amheap 1, amsound 1
* sdk/kamui: fn_8c0b7acc 1, fn_8c0b8094 1, fn_8c0b8568 6, fn_8c0b8764 2, fn_8c0c80a0 2, fn_8c0c8628 1, fn_8c0c8860 4, fn_8c0c8b1c 1, fn_8c0c918c 3, fn_8c0c9490 3, fn_8c0c9b74 9, fn_8c0c9d6c 3, fn_8c0ca19c 1, fn_8c0ca1c4 1, fn_8c0ca518 2, fn_8c0cb018 4, fn_8c0cb6d8 13, fn_8c0cd030 3, fn_8c0d9f28 1, fn_8c0da828 3, fn_8c0db710 1, fn_8c0db8e0 1, kmChangeStripBlendingMode 1, kmChangeStripClampUV 1, kmyAllocateFrameBuffer 2, kmyAllocateNativeCommandBuffer 1, kmyAllocateSmallVQArea 1, kmyGetDMAHandle 1, kmyGetDisplayRegionSize 1, kmyUnregisterCallback 1
* sdk/modem: atcom 3, country 2, ee_drver 1, roc_k56 2, roc_wa 1, tci_ecdc 1, v42 5, v42bis 2
* sdk/nexgen: ngip_arp 1, ngppp_mdm_poll 2, ngpppoe_pppoe 4, ngppp_appp_dio 1, ngppp_ppp_ipcp 5, ngppp_vjcomp 1, ngpppoe_pppoe_lk 2, ngutils_dhcp 1, ngutils_dns_util 2, ng_c6ed8 1, ng_c7604 8, ngip_so_recv 1
* sdk/runtime: fn_8c0c61f4 1, fn_8c0d96e8 1, fn_8c0deb68 1
* sdk/shinobi: syMalloc 1
* ui: ui_atoms 2, ui_controls 4, ui_loading 1, ui_splevel 2, ui_sppostgame 1

More causes of dead lines: a wrong parameter type (ETD_G2DmaFuncSend takes `int size`), a pointer cast where the SDK has a union (AC_COMMAND), an exit through one `goto done`.

Type sweep: about 10,700 variants, one int/long/short/char type at a time (the short and char part with one dead line removed is not complete). It gave no change that agrees between units. fn_8c0cb7d8 is exact only if kmySetDMAErrorCallback takes a short or char, but its definition needs 32 bits. Leads (score, 0 = exact): fn_8c0cc89a `last` int 8 to 4; fn_8c0cb154 `n` 32-bit 6 to 4; v42 _pass_srej_buffer `i` int 18 to 8; fn_8c0d96e8 `status` short 104 to 34. Pairs of types were not tried. Some old scores for functions that call others in the same unit can be wrong; compile the full unit.

Negative: one debug macro does not explain the dead lines. The best form is exact in 10 of 21 unsolved Kamui2 functions, only at the old places. At function entry it gives 8 of 21, and it breaks 70 of 152 functions that match without dead lines (batch scores, not confirmed alone).

An earlier pass changed 15 Kamui2 and NexGen units and cut the dead `if (0)` lines from 318 to 295. Forms that made dead lines unnecessary:

* Use the global struct directly, not through a pointer local (fn_8c0b8478, fn_8c0b84f0).
* `if/else` with the full tail in the `else`, not an early exit with a shared tail (0xac124, 0xad274, 0xc33dc, 0xcd718, 0xaef3c).
* The queue macro with the tail set in both branches (0xaef3c, 0xc33dc). `switch` with `default` in place of a test after the switch (0xb506c).
* `x = x + 1` against `x++` (0xc6dd8), `h = h >> 1` against `h >>= 1` (0xbdb54), and one more typed local (kmStartStrip, kmyQueryFinishDMA).

Lessons from modem.lib:

* `x == 0` against `!x`, `if (x)` against `if (x != 0)`, and nested `if` against `&&` give different scratch registers.
* `if ((h = f()) != 0)` spills to the stack. The order of the extern declarations changes the operand order of a sum.
* A volatile member in a plain extern struct keeps base plus offset; a volatile extern struct folds the address.
* A `volatile` struct with `if ((d.x = ...) < 0)` gives store, `exts.b`, `cmp/pz`. A `const char` parameter leaves r4 early.
* Registers at `base + n` give `add #n` and an indirect store; a struct pointer gives `mov @(disp)`.
* The 1-byte and 2-byte bit-fields are necessary for the layout. GCC reports them as an extension in the host test.
* A call without a prototype gives no tail call and a signed shift.
* To test part of an object, define the called functions in the same file. With an extern, SHC can keep the function address in a register, and the code differs.
* roc_k56.c (22,432 bytes, 117 functions, one object) needs `goto read; read:`, `do { break; } while (1);`, one comma expression and two dead lines.
* maintain.c is the module where Q3 differs from SA2: it calls `_BL_analyser__Fv` and sets `BL_clock_parse_tmr` to 100 on reset.

## Code that no unit covers, 2026-12-22

Outside modem.lib, units cover all function code, including the three [approved exceptions](recovery.md#approved-exceptions-2026-12-22). The gaps have no function code: 0xd335a..0x108340 and the area after the last modem function are data, and 0xbebbc, 0x10e2c4 and 0x11a47c are padding or a data word. syCachePREF_s (0x10ed7c, 20 bytes, not in the hints) is plain C with the prefetch intrinsic; it is part of syCache.c.

## Data in the gaps, 2026-12-23

66 units now define their own tables and strings (13,845 bytes, 3,476 of them NexGen and 220 Kamui2), which they or other units declared as extern. The strings of an initialized table go into section C after the strings of the code, so the source position of the table doesn't move them. Section D follows the source order.

The names of the SDK variables come from the symbol tables of the ELF libraries in `local/katana/sdk/Libraries/Mwerks` (R11b). Comparing their data sections with the disc, relocated words masked, also gives the owner of most other gaps:

| Range | Owner |
|---|---|
| 0x30, 0x60 | the two library id markers of `strt1`: data in a code range, so a unit without code can't define them |
| 0xff9f4 (33,428 bytes) | `DspImage` (28,588) and `CountryImage` (4,840) of mdmopt_: modem DSP code and country settings |
| 0x11a47c | `_mp_SemaphoreAddress` and its lock byte, member `mpsmp`: data in a code section, so it needs assembly |

In the SDK, the Kamui2 tables are in two members without code, `kmtexture.obj` and `texture.obj`. The three `kmtex_` tables at 0xec930 are now in `fn_8c0cdb54.c`, which already had the first two. The heap state `kmytex_TW` (0x108278) is in `fn_8c0c918c.c`, which sets it up.

The dialer state at 0x107f24..0x108278 is one section D of `ng_c7604.c`. `ng_c74c4.c` only refers to it. `sizeof("255.255.255.255")` in `ngip_ntoa.c` is inferred: no code reads the 16 bytes at 0xec600, and SHC emits the string of a `sizeof`.

12 SDK members have no code, and each is now a unit with only data (974 bytes): `_ctype`, `consts` and `_rnext` of the C runtime; the four NexGen `_version` members; `_0sbver`, `mpgbl`, `sy_g2_variable` and `sy_g2_version` of Shinobi; `modemdef` of the modem library. Such a unit has size 0, and `match` rejects it if its data overlaps a code range. `modemdef` also defines the 117 shared modem variables in section B (674 bytes, outside the image). Their order and offsets agree with the SDK library. No known code uses 13 of them, so the types of those are inferred.

The tables at 0xd335c and 0x13da60 are sections C and CSG of `strt1`; `strt1_tables.c` defines them, although the SDK has them in assembly. The bounds of the sections are imports with addresses read from the disc, so `match` does not prove them. Only these imports, named `_START_` or `_END_`, can share an address, because empty sections have equal bounds.

The constructor and destructor tables (0x108300) are one pointer from each C++ object of the modem library, in sections DSG_INIT_ and DSG_END_. R27 aligns sections to 8 bytes, which leaves a zero word between two pointers.

The last four strings of `v25ter` (0x140e7c) also end section C of the SDK object. No code reads them. SHC drops an unused static function but keeps its strings, so `PutIdentity` in `v25ter.c` gives the same bytes; its name and body are a guess. Unused `static const` pointers also keep the strings, but add 16 bytes to section C.

221 of the 235 gaps are 1 to 4 bytes, almost all of it padding between sections.

## Dead code cleanup, 2026-12-22

`build/s1/dead.py` compiled the matched units with each of their 280 dead `if (0)` statements removed in turn. Eight were not necessary and are removed. Removing any one of the other 272 broke the match with the source as it was then; other source forms later replaced many of them. fn_8c0d7f0e (ng_c7604.c): two searches found no form without its three dead lines. `build/agD2/z1.py` tried 1,944 forms (best: 2 words off with two dead lines), and `build/s1/c76.py` tried 2,228 plain forms without dead lines (best: 67 words off).

## NexGen names, 2026-12-23

230 functions and variables of NexGen now have the name from the SDK library (`NexGen.elf.lib`, R11b). The library is newer than the code on the disc, so the names have two levels of evidence.

* Proven, 198 names: a library function has the same bytes as the disc with relocated words masked, and matches at only one place. This gives its own name and the names of everything it refers to.
* Inferred, 32 names: the library function differs a little from the disc. The order of the functions in the object, the calls, the shared variables and the SDK prototypes agree.

The inferred names are `ngInit`, `ngModemInit`, `ngModemPoll`, `ngDnsInit`, `ngIofDevClose`, `ngDevioClose`, `ngDevioIoctl`, `ngDevioRead`, `ngDevioWrite`, the five `ngPppoe` functions of `ngpppoe_pppoe_ui.c`, `ngDhcpcRelease`, `ngDhcpcStart`, `ngDhcpcStateMachine`, `dhcpcCntl`, `dhcpcTimer`, `ngDhcpReadCore`, `ngDhcpSendPacket`, `ngDhcpParsePacket`, the five `ngADns` functions, the four `ngDns_Host` variables and `h_errno`.

A file has the name of its library member. Seven members are split here. Their main file has the plain name, and each other part adds its offset, such as `ngip_ip_adf6c.c`. The parts of `ngip_ip` and `ngppp_ppp_lcp` add up to the exact size of the member. The other five are 24 to 328 bytes smaller than in the newer library.

The library has no names for static functions, so those keep `fn_ADDRESS`. It also has no match for the dialer (0xc7604), the flash settings (0xc6ed8) or the wrappers at 0xb506c and 0xb5194.

## NexGen late matches, 2026-12-22

Matched last: ip_input 0xadf6c (1894, one function), the PPPoE tag object 0xc6724 (488) and the dialer 0xc7604 (6248, 28 functions, one unit; BSR calls cross every candidate boundary). Lessons:

* ip_input: `break` out of `for (;;)` and `goto bad` after the loop, not inside it (303 words to 87). Two scan loops need `continue`. The header length is a char bit-field. The spellings `FRQ_END` and `((NGbuf **)q)[1]` are inferred.
* 0xc6724: with `(cp = p)[1]` SHC reads through `p`. `((unsigned char *)(a = (unsigned long)p))[1]` stops this.
* Dialer: one `goto` or one-pass `do { } while (0)` loop stops constant folding, unrolling and the merge of equal blocks. The mix of `break`, `return` and `goto done` sets the saved registers. The scratch register state carries over from one function to the next, so score each function behind the real earlier ones.
* The dialer keeps eight inferred dead lines (three in fn_8c0d7f0e, five in fn_8c0d86f8). The match fails without any one of them.

Matched between 06:26 and 07:15: 0xadcb8 (692), 0xb3dd0 (3164, DHCP, no dead code), 0xc0458 (284), 0xc261c (1756, async PPP framing), 0xc4494 (700), 0xc55d0 (964, PAP) and 0xc690c (1172). The ETD_ names come from the strings that each function passes to the error reporter. More lessons:

* A genetic search over equivalent source forms (`build/agA2/ga.py`) solves register and slot ties that single changes do not. SHC sorts the register candidates with an unstable quicksort, so a small change can swap registers far away. Score with `build/agA2/ns.py`, which ignores layout.
* `if (x == 0)` and `if (!x)` can give different registers, also far from the test. An early `return` after a search loop is not the same as an `else` chain. In a switch, `return 0;` and `break;` change the scratch registers of later cases.
* `if (total - room > 128)` with no write to `total` differs from `total -= room;` before the test.
* `volatile` on the four ring counters fixed 0xc261c. `fd.py` does not show branch targets, so always run `chk.py`.
* 0xb3dd0: `i = n = 0;` stops the constant folding of `i * 8`; `g < (ifp = e->ifp)->f52 ? g : ifp->f52` gives the second read; two equal returns stay separate with `if (x) { ... return -26; } return -26;`.

Matched between 05:35 and 06:26: 0xac124, 0xad274, 0xad644, 0xae73c, 0xb1cf8 (1824), 0xb2f6c (1444), 0xc3c60 (1820) and 0xcd1bc (996). More lessons:

* `if/else` and `?:` for a MIN give different register weights (0xcd1bc: 20 words to 5). Try all spellings before a climb.
* `continue` in a `for`, or `goto next` in a `while`, stops loop inversion; SHC then loads invariant addresses in the test block.
* `fp = &s->field; *fp = 0;` gives `mov.l rX,@rY`; a direct store uses `@(r0,rN)`. A zero variable (`z = 0; i = z; *fp = z;`) puts the shared zero in the register of the disc.
* `p = q; p += 2;` stops the hoist of a common `q + 2` out of two branches.
* The declaration order of scalars does not move registers or stack slots; the weighted use count does. Stack arrays and structs go in reverse declaration order.
* `if (a && (b || c))` makes SHC reload fields; nested ifs do not.
* A literal pool that ends just before a function can mark a new object (0xb3510). `build/agD2/cr.py` tests a boundary.

The TCP/UDP object is two units: 0xaef3c (9,630, with the old TCP template unit) and 0xb14dc (1,712). No pool reference crosses 0xb14dc. Also matched since 04:45: 0xb3510, 0xb4b68, 0xc5994 and 0xc6ed8. TCP lessons:

* The declaration order of two locals sets the operand order of their sum (`hlen` before `ip` in udp_input). About 50 address forms did not.
* In tcp_input, nested ifs for `off > sizeof(NGtcphdr)` and `tiflags & 2` fixed the last words. In tcp_usrreq, `snd_una = snd_nxt = snd_max = snd_up = iss` is one chain.
* `m->iovcnt = m->iovcnt + len` in place of `+=` changes a stack slot tie. Such ties depend on the full unit text, so score with the real earlier functions in place.

Matched on 2026-12-22 (all `size`, R11): 0xb2418 (326), 0xb2684 (308), 0xb2840 (552), 0xb2a68 (1024), 0xb3a84 (464), 0xbee7c (1176), 0xbf35c (1508), 0xbf940 (148), 0xbffa4 (1204), 0xc0820 (256), ngSockBufRecv object 0xc0c54 (400), 0xc1c48 (836), 0xc353c (1828), 0xcc720 (176), ngSoSend 0xcd5a0 (272) and the dio write 0xcd784 (352). Lessons:

* Start from plain source. The old drafts were overfitted: dead `if (0)` blocks and local pointers to globals hid the solution. Use the globals directly.
* The buffer-enqueue macro sets the tail in both branches: `if (q.tail) { q.tail->next = m; q.tail = m; } else { q.head = m; q.tail = m; } q.count++;`. This also gives the entry hoist into callee-saved registers, and it fixed the pool order of 0xcc720.
* Each lock region has its own local: `{ int s; s = ngOSIntrCtl(0x1001); ...; ngOSIntrCtl(s); }`. With one function-level `s`, SHC merges the tails of equal blocks.
* `if (A) { if (B) {` in place of `if (A && B)` gives separate induction variables. For changed flags, read the field again after the write: `old = p->f; p->f = ...; if ((old ^ p->f) & 1)`.
* 0xc0820 needs `while (p) { ...; p = p->next; }`, not `for`. 0xcd784 needs `if (n >= min) break;` in the loop body. ngSoSend needs an `if / else if / else` at the end and keeps the function pointer local.
* 0xb2840 keeps a dead store in r8. `cs->len = fresh = 0;` with four inferred dead blocks gave it, and each block was necessary then. The cleanup left two dead lines in the file.
* Scratch registers (kodachi `shcgen/src/scratch/choose.c`, `rank_register.c`): SHC scans r3 down to r0 and takes a register with no cached value, then the one with the oldest value. The last chosen register ranks one worse. Look for the cause of an r2/r3 swap in the code just before it.

## Kamui2 late matches
* Matched: the 0xb8860 allocator (376), the 0xb918c object (412) and the interrupt object 0xb9490 (948, with its 104-byte C section).

Matched on 2026-12-21, all size strategy unless `config/units.json` says otherwise. Most lines give the source form that fixed the last words.

* fn_8c0dc018 (0xcc018): `b = &list; b = b->next; if (b) { do { ...; b = b->next; } while (b); }` gives the disc loop. The `for` form does not.
* fn_8c0db710 (0xcb710): one dead `if (0.0f) { v = 0; }` before the first read rotates the scratch registers. Such a block can also make SHC load a pool address again.
* fn_8c0df088 (0xcf088): a call in each arm of the `if`, with the constant 1 or 0, gives the load order.
* fn_8c0df1d4 (0xcf1d4): `w = (v & 0x3e0) >> 5;` in its own local removes the parameter stack home.
* kmyUnregisterCallback: needs `if (0.0f) { i = i; }` (not `i = 0`).
* fn_8c0dadcc (0xcadcc): the status register code is `_builtin_set_imask(q->imask)`.
* fn_8c0c8b1c (0xb8b1c): in fn_8c0c8c48, nested ifs in place of early returns change r2 to r1.
* fn_8c0c8628 (0xb8628): fn_8c0c875a needs `unsigned long field_off[2]` instead of two fields, `1UL` in the mode test and non-volatile parameters.
* fn_8c0df0d4 (0xcf0d4): the global must be a member of the volatile struct g_8c52aab0 (`g_8c52aab0.f24`), not its own `extern volatile`. The plain read-modify-write is then exact. Try this first when the disc loads a pool address again.
* fn_8c0db7b4 (0xcb7b4, 300, with fn_8c0db7cc): one volatile struct {ram[0x400], flags, low, high, format} at g_8c52d0e8. SHC removes the first loop's counter unless the unsigned index has a signed test (`(int)j < n`, with `n = 0x400` in a local).
* fn_8c0b8acc (0xa8acc) and kmStartStrip (0xa8b40): the QACR writes are one chained assignment through non-volatile pointers, `*(unsigned long *)0xff000038 = *(unsigned long *)0xff00003c = p >> 24;`. A volatile pointer blocks the scheduler. kmStartStrip also needed a dead read of `head` at the end, until one more typed local replaced it.
* fn_8c0b8094 (0xa8094, 460): `x4c &= ~3; x4c |= 1;` as two statements on a non-volatile field gives the disc's `and; mov; or`. One expression reuses the register. Here the store to the stack that is never read back comes from a local whose address is taken in dead code (`if (0) { handle = (KMDWORD)&base; }`). An unused local in a condition (`(state = x4c & 3) == 0`) changes the r2/r3 choice.
* fn_8c0b8568 (0xa8568, 508): the queue fields are members of one volatile struct at g_8c527fb8, with dead blocks after six calls.
* kmGenerateStripHead00 and kmGenerateStripHead03 (0xa8bd4, 292; 0xa8cf8, 520): plain nested if/else with one `ret` local, two locals for the blend indices, `int` fields, and `unsigned long` blend and palette fields. 03 also needs `ret = 0` at the start.
* fn_8c0b8260 (0xa8260, 372): `src = dst = home = bank;`, with `home` a volatile pointer local, gives a stack store that is never read back and an unused register copy.
* fn_8c0cb6d8.c (0xbb6d8, 6488), fn_8c0cd030.c (0xbd030, 2852) and fn_8c0cdb54.c (0xbdb54, 1528): the render object is three units. As one unit the pools move.
* fn_8c0cd326 and fn_8c0cc24c (in fn_8c0cd030.c and fn_8c0cb6d8.c): the strip lists are nested structs, `struct { struct { unsigned long w[5]; } r[8]; } x170[8]`, used as `x170[i].r[j].w[k]`.
* fn_8c0ca518 (0xba518, 2476): the video object, with a 64-byte C section.
* fn_8c0c9844, fn_8c0c9a5c and fn_8c0c9d6c (0xb9844, 536; 0xb9a5c, 280; 0xb9d6c, 808): the sync tables are one unit per display mode, because each mode has its own pool. The functions return `unsigned long`, so `return 0` shares the register of the zero fields. The mode test macro has `1UL`, which keeps the constant tests.
* fn_8c0ca014 (in fn_8c0c9d6c.c): if/else with a return in each branch gives r3 for the address. An early return gives r2.
* fn_8c0cb018 (0xbb018, 916): the hardware init. 0x8c52ac48 is one 24-byte volatile struct. An empty `if (0.0f) { }` is necessary.
* fn_8c0ca394 (0xba394, 260, debug): `case 2: goto mode4; case 4: mode4:` moves the first pool one case later. SHC reserves 4 pool bytes for each branch label.
* kmySetPassDepth (0xba284, 200, debug): an unused pointer to a volatile struct keeps the dead address load.
* fn_8c0caec4 (0xbaec4, 340), fn_8c0c912c (0xb912c, 96), fn_8c0d9f28 (0xc9f28, 648), fn_8c0da538 (0xca538, 356), kmyQueryFinishDMA (0xca8f8, 228), fn_8c0da9dc (0xca9dc, 584) and fn_8c0db8e0 (0xcb8e0, 116) are matched too.
* fn_8c0c9b74 (0xb9b74, 504): two dead copies of the function's own statements before an explicit parameter copy (`m = mode;`) give the order of the hoisted constants. `if (0) { m++; }` between the mode tests stops the reuse of `mode & 1`.
* The climb tools ignore pool data. Always confirm a zero score with `dds.py` over the pool too.

## INTRO.BIN, 2026-12-24

`QUAKE3/INTRO.BIN` (354,724 bytes, base 0x8c010000) plays the Sofdec videos and starts the game. `config/intro-units.json` has its units. `match --image intro` verifies the image: 344,965 bytes from C, 9,312 from assembly and 447 copied from the disc. A unit without a `size` is the same unit as in the game. A unit with a `size` has its own object, compiled with `INTRO` defined.

Libraries: Audio64, Kamui2, Shinobi, the C runtime, CRI Sofdec (`src/sdk/sofdec`), CRI middleware (`src/sdk/middleware`), Ginsu and syDds. The names of the library functions come from the symbol tables of the SDK's GNU libraries and from strings. Other names, and the struct layouts, are ours.

Solved last, on 2026-12-24:

* `adx_fcch` (0x48b74, 780 bytes, `cri`): C with `#pragma inline_asm` helpers. `ADXF_InitCache_P2_` writes CCR once before the write that clears the cache.
* `gsExitTo` (0x234a, 918 bytes, `ginsu`): each header test has its own `syBtExit(); return GS_BAD_XFER_HEADER;`. SHC merges the copies, but each exit starts the scratch registers again at r3. A shared `goto` does not. The match also needs an order of the locals and two dead `if (0)` blocks. It frees the 8,192 bytes of `InternalGCX`.
* `ADXT_InsertSilence` (0x3ae80, 308 bytes, `cri`): the first `len` calculation is in a loop that runs once. The loop leaves no code, but it stops the reuse of the zero in the register of `total`.
* `kmProcessVertexRenderState` (0xd828, 1,420 bytes, `size`): dead `if (0) { goto label; }` lines set which constants SHC keeps in registers. The descriptor line sets `bits` and `bits2` inside the expression and puts the result in its own variable, `format`. C89 does not define the order of that line. Forms with a defined order stop at two different instructions, after about 22,000 variants.

The dead code in these three is inferred. It shows a form that matches, not the original text.

`mwPlySh4CpyMem` (0x29eac, 228 bytes) is the assembly unit `src/sdk/middleware/mwsfdcpy.s`, which Matt approved on 2026-12-24. C with `#pragma inline_asm` gives 232 bytes: SHC always adds `RTS; NOP` after an inline_asm body that is a whole function, and the next unit starts at 0x29f90. Signs that the source is SHC output edited by hand:

* it uses FSCHG inside the prologue and the epilogue, and SHC never writes FSCHG
* it saves R11, R12 and PR but does not use them
* its literal pool has an address of `_syCacheOCBI` that nothing loads

The two "Lib Handle" markers (0x30 and 0x70) and `__mp_SemaphoreAddress` (0x402d0, 8 bytes, from an assembly object) are copied too, as in the game. The rest is small gaps between sections.

Failed forms, for reference:

* `gsExitTo`: about 4,000 forms of the header test, 2,735 declaration orders, 660 positions of a dead `if (0.0f)` block, 405 forms of the function before it, a genetic search of 3,143 whole-file compiles, `volatile`, inline functions, other flags, R11 and R27.
* `ADXT_InsertSilence`: 6,390 forms with reused variables, a genetic search of 2,456 forms, declaration order, statement order, constant types and inline helpers.
* `kmProcessVertexRenderState`: field types, arrays, unions, `volatile` temporaries, dead variables and wrappers.

Findings:

* CRI's objects use `-round=nearest`. The game's runtime units use it too, but Kamui2 and Shinobi do not.
* The video decoder has its code in sections `PSGSFD00` and `PSGSFD02`, in four ranges after 0x4e9a0. `tools/matching.py` lists them as code windows.
* `consts.c`: the older runtime in the intro has pi one bit above the nearest float (0x40490fdc).
* `fn_8c0c8ebc` is its own object, because the intro has it without `fn_8c0c8b1c`. The constant 0x8c151500 in `fn_8c0cb6d8.c` is the address of 32 zero bytes, so it is now a symbol. Its object hash changed for that reason; the linked bytes are the same.
* `syFbrSwitch.s` is hand-written: it saves and loads the whole register set, with the floating-point bank switch.
* mw_sdac: the public functions copy the handle to an object pointer (`MwAc *ac = (MwAc *)snd;`). Without this copy the register order is wrong in most of them. A repeated error block, not one shared block, gives the port open function.
* mw_sdac: a `void *` for the address in `mwlAcCopySndToWrk` gives the stack slot. An unsigned level gives the subtraction order in `mwAcSetVol`.
* The `mpvadec` files need `crilib`; with `cri` they do not match. The Sonic Adventure 2 build puts them in a separate flag group too.
* `register` on some locals, and a dead `if (0)` reference, change register allocation and stack slots.
* `x--; if (x == 0)` differs from `if (--x == 0)`, and `if ((x = f()) == NULL)` differs from a separate assignment.
* Code after a `#pragma section` switch starts a new block after the pool (`mpvadec_d.c`). A pool that two functions share proves that they are in one file.
* `#define NULL ((void *)0)` and `0` can give different code. So can `int` and `long`.
* A loop that runs once, or a dead `if (0) goto label;` with its label, leaves no code. It ends the reuse of constants, starts the scratch register order again, and moves the place where SHC loads shared constants. Climb over the label positions when the structure is right but the registers are not.
