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

## Names in the DC renderer, 2027-01-02

261 address names have a better name now. The text above this section keeps the old ones, so use these tables to translate. Only names changed: no compiled byte did.

A string can name the wrong function. `qglLockArraysEXT` prints `qglDrawElements`, but it takes a first vertex and a count, and the renderer calls it where the GPL source locks the arrays. `CM_GeneratePatchCollide` prints `CM_GeneratePatchFacets`, as in the GPL source.

`amBankFetchMidiPpqn` was on the wrong function. Three functions share its strings. The MIDI record in the SDK header `ambnkhdr.h` gives the field that each one reads: 0 is ppqn, 3 is loop and 5 is uspqn. The function at 0xd1c94 is therefore `amBankFetchMidiUspqn`.

Still unnamed: `fn_8c056274` (an empty function that nothing calls), `g_8c301574` (only ever cleared), `g_8c4a82e8` and `g_8c4a8338` (cvar pointers that nothing uses), and `fn_8c0dff48` (its string names its caller).

### From a string in the function

| Address name | Name |
|---|---|
| `fn_8c054fea` | `DC_InitSystem` |
| `fn_8c0560c4` | `TranslateBlendFactor` |
| `fn_8c056278` | `qglArrayElement` |
| `fn_8c056440` | `qglDisable` |
| `fn_8c0566b4` | `qglEnable` |
| `fn_8c056c70` | `qglPopMatrix` |
| `fn_8c056c9e` | `qglPushMatrix` |
| `fn_8c056eb4` | `qglTexCoord2f` |
| `fn_8c056f02` | `qglTexCoord2fv` |
| `fn_8c05729e` | `qglVertex2f` |
| `fn_8c057306` | `qglVertex3f` |
| `fn_8c0573a4` | `qglVertex3fv` |
| `fn_8c057b66` | `DC_BuildStripList` |
| `fn_8c07bddc` | `GL_SelectTexture` |
| `fn_8c080686` | `R_ReloadImageFile` |
| `fn_8c088904` | `RB_EndSurface` |
| `fn_8c040c34` | `CG_ConfigString` |
| `fn_8c04b7a4` | `CL_GetSnapshot` |
| `fn_8c04bb02` | `CL_GetServerCommand` |
| `fn_8c050994` | `S_StartSound` |
| `fn_8c050c40` | `S_UpdateEntityPosition` |
| `fn_8c051616` | `MDM_Connect` |
| `fn_8c051e58` | `LAN_Connect` |
| `fn_8c0521cc` | `NG_Alloc` |
| `fn_8c052222` | `NET_IPSocket` |
| `fn_8c052986` | `Sys_GetPacket` |
| `fn_8c052a50` | `Sys_SendPacket` |
| `fn_8c053032` | `IMF_Malloc` |
| `fn_8c054114` | `A_LoadSound` |
| `fn_8c054624` | `DC_CacheTree` |
| `fn_8c054760` | `DC_InitFileSystem` |
| `fn_8c054a02` | `DC_open` |
| `fn_8c054a9a` | `DC_close` |
| `fn_8c054b00` | `DC_read` |
| `fn_8c054c8a` | `DC_write` |
| `fn_8c054cc4` | `DC_lseek` |
| `fn_8c06c86c` | `Zone_Free` |
| `fn_8c07684a` | `MSG_WriteBits` |
| `fn_8c0a821c` | `UI2_LoadPresets` |
| `fn_8c0ae69c` | `UI2_PopMenu` |
| `fn_8c0ae7a0` | `UI2_PushMenu` |

### From the GPL source

The code, arguments or callers agree with the function or variable of this name in id's release. The `qgl` functions of `dc_gl.c` are in alphabetical order, which places `qglReadPixels` and `qglRotatef`: their arguments differ from OpenGL's.

| Address name | Name |
|---|---|
| `fn_8c054fb8` | `Sys_Quit` |
| `fn_8c05597c` | `Sys_Error` |
| `fn_8c057fb0` | `Sys_Milliseconds` |
| `fn_8c055b0c` | `myGlMultMatrix` |
| `fn_8c055d78` | `Com_Memcpy` |
| `fn_8c05630c` | `qglBegin` |
| `fn_8c05632e` | `qglBindTexture` |
| `fn_8c05636e` | `qglBlendFunc` |
| `fn_8c056378` | `qglClear` |
| `fn_8c056392` | `qglClipPlane` |
| `fn_8c056396` | `qglColor3f` |
| `fn_8c05639a` | `qglColorPointer` |
| `fn_8c0563b8` | `qglCullFace` |
| `fn_8c0563be` | `qglDeleteTextures` |
| `fn_8c0563de` | `qglDepthFunc` |
| `fn_8c0563e4` | `qglDepthMask` |
| `fn_8c0564bc` | `qglDisableClientState` |
| `fn_8c056538` | `qglDrawElements` |
| `fn_8c056722` | `qglEnableClientState` |
| `fn_8c056794` | `qglEnd` |
| `fn_8c056a78` | `qglGetIntegerv` |
| `fn_8c056a8e` | `qglLineWidth` |
| `fn_8c056a92` | `qglLoadIdentity` |
| `fn_8c056afc` | `qglLoadMatrixf` |
| `fn_8c056b82` | `qglMatrixMode` |
| `fn_8c056bb8` | `qglOrtho` |
| `fn_8c056d0e` | `qglReadPixels` |
| `fn_8c056d1e` | `qglRotatef` |
| `fn_8c056f4e` | `qglTexCoordPointer` |
| `fn_8c056f6e` | `qglTexImage2D` |
| `fn_8c05717a` | `qglTexParameterf` |
| `fn_8c057224` | `qglTranslatef` |
| `fn_8c057406` | `qglVertexPointer` |
| `fn_8c057522` | `qglViewport` |
| `fn_8c057590` | `qglLockArraysEXT` |
| `fn_8c0576a2` | `qglUnlockArraysEXT` |
| `fn_8c07bd6c` | `R_SyncRenderThread` |
| `fn_8c07bf4c` | `GL_TexEnv` |
| `fn_8c07c77c` | `R_AddDrawSurfCmd` |
| `fn_8c07c7ec` | `RE_StretchPic` |
| `fn_8c07cf94` | `RE_BeginFrame` |
| `fn_8c07d00e` | `RE_EndFrame` |
| `fn_8c08033c` | `Upload32` |
| `fn_8c087436` | `RB_BeginSurface` |
| `fn_8c088478` | `RB_StageIteratorGeneric` |
| `fn_8c088610` | `RB_StageIteratorVertexLitTexture` |
| `fn_8c088744` | `RB_StageIteratorLightmappedMultitexture` |
| `g_8c106f00` | `s_flipMatrix` |
| `g_8c1073d0` | `rb_surfaceTable` |
| `g_8c3ef03c` | `backEnd` |
| `g_8c3ef54c` | `backEndData` |
| `g_8c4a83c8` | `qglMultiTexCoord2fARB` |
| `g_8c4a83cc` | `qglActiveTextureARB` |
| `g_8c4a83d0` | `qglClientActiveTextureARB` |
| `g_8c4a83ec` | `tr` |
| `g_8c4b49e0` | `tess` |
| `fn_8c0707e4` | `CM_GeneratePatchCollide` |
| `fn_8c0779fc` | `MSG_WriteDeltaPlayerstate` |

### From the SDK headers

The arguments and the effect agree with the declaration in the Katana R11b headers.

| Address name | Name |
|---|---|
| `fn_8c0b79a8` | `kmSetEORCallback` |
| `fn_8c0b79c0` | `kmSetPALEXTCallback` |
| `fn_8c0b7acc` | `kmChangeStripCullingMode` |
| `fn_8c0b7b1c` | `kmChangeStripListType` |
| `fn_8c0b7bcc` | `kmChangeStripZWriteDisable` |
| `fn_8c0b7c00` | `kmAdjustDisplayCenter` |
| `fn_8c0b7c52` | `kmInitDevice` |
| `fn_8c0b7f3c` | `kmBeginPass` |
| `fn_8c0b8094` | `kmBeginScene` |
| `fn_8c0b8260` | `kmEndPass` |
| `fn_8c0b8420` | `kmSetWaitVsyncCount` |
| `fn_8c0b8448` | `kmSetBorderColor` |
| `fn_8c0b845c` | `kmSetRegionClipping` |
| `fn_8c0b8478` | `kmRender` |
| `fn_8c0b84f0` | `kmRenderRect` |
| `fn_8c0b8568` | `kmSetSystemConfiguration` |
| `fn_8c0b8764` | `kmCreateTextureSurface` |
| `fn_8c0b8838` | `kmGarbageCollectTexture` |
| `fn_8c0b884c` | `kmGetFreeTextureMem` |
| `fn_8c0b8860` | `kmGetTexture` |
| `fn_8c0b899c` | `kmLoadTexture` |
| `fn_8c0b8acc` | `kmSetVertex` |
| `fn_8c11e1d2` | `pdMouseExecServer` |
| `fn_8c0bb396` | `acSystemGetIntArrayStartPtr` |
| `fn_8c0bb3ce` | `acSystemGetBaseOfSoundMemory` |
| `fn_8c0bb446` | `acSystemGetIntArray` |
| `fn_8c0bb47c` | `acSystemGetIntArrayLength` |
| `fn_8c0e1d3e` | `amBankFetchMidiLoop` |
| `fn_8c0e1dc0` | `amBankFetchMidiPpqn` |
| `fn_8c0e2a2c` | `amUtilGetEndOfBufferInFrames` |

### Descriptive names

These are our words for what the code does. They are not original symbols.

| Address name | Name |
|---|---|
| `fn_8c053be8` | `DC_ShowTitleScreen` |
| `fn_8c054f68` | `DC_AssertFailed` |
| `fn_8c054f7e` | `DC_VBlankHandler` |
| `fn_8c054fb2` | `DC_PALExtCallback` |
| `fn_8c055950` | `DC_PrintTextureMemory` |
| `fn_8c057fa4` | `DC_Printf` |
| `fn_8c058008` | `DC_Microseconds` |
| `fn_8c05802c` | `DC_InitTimer` |
| `fn_8c055a2c` | `DC_LoadXMTRX` |
| `fn_8c055a52` | `DC_StoreXMTRX` |
| `fn_8c055a6e` | `DC_MultXMTRX` |
| `fn_8c055aac` | `DC_MultMatrixAligned` |
| `fn_8c055dd0` | `DC_CopyStripToSQ` |
| `fn_8c055e60` | `DC_WaitForRender` |
| `fn_8c055eb0` | `DC_CreateTexture` |
| `fn_8c055f8a` | `DC_UpdateCullMode` |
| `fn_8c055ffc` | `DC_UpdateDepthMode` |
| `fn_8c05615a` | `DC_UpdateBlendMode` |
| `fn_8c0561d4` | `DC_FlushState` |
| `fn_8c056268` | `DC_SetDisplayCenter` |
| `fn_8c057426` | `DC_SetRenderArea` |
| `fn_8c0576f8` | `DC_InitGL` |
| `fn_8c0577b4` | `DC_BeginFrame` |
| `fn_8c05785a` | `DC_EndFrame` |
| `fn_8c057990` | `DC_RenderDoneCallback` |
| `fn_8c057998` | `DC_DrawStrip` |
| `fn_8c0579b0` | `DC_DrawClippedStrip` |
| `fn_8c057d14` | `DC_ClearDepth` |
| `fn_8c057e1c` | `DC_TwiddleTexture` |
| `g_8c101030` | `dc_stripContext` |
| `g_8c10133c` | `dc_triangleEdges` |
| `g_8c2e52a0` | `dc_renderBusy` |
| `g_8c2e52a4` | `dc_frameBuffers` |
| `g_8c2e52ac` | `dc_kmConfig` |
| `g_8c2e54a4` | `dc_vertexBuffDesc` |
| `g_8c2e54c4` | `dc_frameBuffer0` |
| `g_8c2e54e4` | `dc_frameBuffer1` |
| `g_8c2e5504` | `dc_vblankHandlerId` |
| `g_8c2e5508` | `dc_mapleRecvBuf` |
| `g_8c2f1528` | `dc_mapleSendBuf` |
| `g_8c2fd560` | `dc_textureWork` |
| `g_8c301478` | `dcgl_viewScaleX` |
| `g_8c30147c` | `dcgl_viewScaleY` |
| `g_8c301480` | `dcgl_viewCenterX` |
| `g_8c301484` | `dcgl_viewCenterY` |
| `g_8c301488` | `dcgl_numTriangles` |
| `g_8c30148c` | `dcgl_dirtyState` |
| `g_8c301490` | `dcgl_xmtrxValid` |
| `g_8c301494` | `dcgl_matrixDepth` |
| `g_8c30149c` | `dcgl_kmCullMode` |
| `g_8c3014a0` | `dcgl_kmDepthMode` |
| `g_8c3014a4` | `dcgl_kmZWriteDisable` |
| `g_8c3014a8` | `dcgl_kmBlendSrc` |
| `g_8c3014ac` | `dcgl_kmBlendDst` |
| `g_8c3014b0` | `dcgl_stripHead` |
| `g_8c3014f0` | `dcgl_defaultStripHead` |
| `g_8c301530` | `dcgl_clearStripHead` |
| `g_8c301570` | `dcgl_clampUV` |
| `g_8c301578` | `dcgl_numStrips` |
| `g_8c30157c` | `dcgl_stripList` |
| `g_8c303d7c` | `dcgl_texMemFree` |
| `g_8c303d80` | `dcgl_texMemReady` |
| `g_8c303d84` | `dcgl_numVertexes` |
| `g_8c303d88` | `dcgl_numClippedTriangles` |
| `g_8c303d8c` | `dcgl_cullFace` |
| `g_8c303d90` | `dcgl_cullEnabled` |
| `g_8c303d98` | `dcgl_textureEnabled` |
| `g_8c303d9c` | `dcgl_wrapS` |
| `g_8c303da0` | `dcgl_wrapT` |
| `g_8c303da4` | `dcgl_depthFunc` |
| `g_8c303da8` | `dcgl_depthMask` |
| `g_8c303db0` | `dcgl_depthTestEnabled` |
| `g_8c303db4` | `dcgl_blendEnabled` |
| `g_8c303db8` | `dcgl_blendSrc` |
| `g_8c303dbc` | `dcgl_blendDst` |
| `g_8c303dc4` | `dcgl_alphaTestEnabled` |
| `g_8c303dcc` | `dcgl_stencilTestEnabled` |
| `g_8c303dd0` | `dcgl_colorSize` |
| `g_8c303dd4` | `dcgl_colorType` |
| `g_8c303dd8` | `dcgl_colorStride` |
| `g_8c303ddc` | `dcgl_colorPointer` |
| `g_8c303de0` | `dcgl_texCoordSize` |
| `g_8c303de4` | `dcgl_texCoordType` |
| `g_8c303de8` | `dcgl_texCoordStride` |
| `g_8c303dec` | `dcgl_texCoordPointer` |
| `g_8c303df0` | `dcgl_vertexSize` |
| `g_8c303df4` | `dcgl_vertexType` |
| `g_8c303df8` | `dcgl_vertexStride` |
| `g_8c303dfc` | `dcgl_vertexPointer` |
| `g_8c303e00` | `dcgl_elements` |
| `g_8c304000` | `dcgl_numElements` |
| `g_8c304004` | `dcgl_beginMode` |
| `g_8c304008` | `dcgl_numImmTexCoords` |
| `g_8c30400c` | `dcgl_numImmVertexes` |
| `g_8c304010` | `dcgl_arrayState` |
| `g_8c304014` | `dcgl_clientState` |
| `g_8c304018` | `dcgl_matrixMode` |
| `g_8c304020` | `dcgl_clipPlaneEnabled` |
| `g_8c304024` | `dcgl_currentTexture` |
| `g_8c304028` | `dcgl_stripTexture` |
| `g_8c30402c` | `dcgl_immTexCoords` |
| `g_8c30442c` | `dcgl_immVertexes` |
| `g_8c304a2c` | `dcgl_fullScreen` |
| `g_8c304a30` | `dcgl_displayX` |
| `g_8c304a34` | `dcgl_displayY` |
| `g_8c304be8` | `sys_milliseconds` |
| `g_8c304bec` | `sys_lastTicks` |
| `g_8c304c00` | `dcgl_vertexes` |
| `g_8c312c00` | `dcgl_matrixStack` |
| `g_8c312d00` | `dcgl_tempMatrix` |
| `fn_8c07ca24` | `RE_DrawQuad2D` |
| `fn_8c07cc90` | `RE_DrawPoly2D` |
| `fn_8c07ce6e` | `RE_DrawLines2D` |
| `fn_8c07ebc0` | `RE_FinishWorldShaders` |
| `fn_8c07f808` | `R_SubdivideCtrlToGrid` |
| `fn_8c080dfa` | `R_LoadSkin` |
| `fn_8c081c58` | `RE_SetLowCurveDetail` |
| `fn_8c081cac` | `RE_SetModelZone` |
| `fn_8c081cd2` | `RE_SetResourceTag` |
| `fn_8c081d34` | `RE_FreeTaggedResources` |
| `fn_8c081e1c` | `RE_LoadShaderFiles` |
| `fn_8c08af34` | `R_ReloadShaderImages` |
| `fn_8c08dd98` | `R_InitSkyBoxFaces` |
| `g_8c106f40` | `re_viewRects` |
| `fn_8c06c816` | `Zone_Alloc` |
| `fn_8c06c944` | `Zone_AllocAligned` |
| `fn_8c06c9b8` | `Zone_FreeAligned` |
| `fn_8c06ca56` | `Zone_ReallocAligned` |
| `fn_8c0ad838` | `UI_UpdateLoadingScreen` |
| `fn_8c05593a` | `DC_InitInput` |
| `fn_8c0540ce` | `DC_SetMasterVolume` |
| `fn_8c0544e0` | `DC_InitAudio` |

## Names in the UI, sound and network code, 2027-01-02

1,688 address names in the UI, the sound code, the network code and the SDK libraries under them (Audio64 and NexGen) have a better name now. Functions and variables of other files that this code uses are included. The text above keeps the old names, so use these tables to translate. Only names changed, and lines that became longer than 120 characters are split. No compiled byte changed.

Terse proposed most names, from the code and the code that uses it. The names of the network core, the sound layer, the sign-up code and the message code come from a reading by hand.

The descriptive names are ours and not original. This matters most in two places. `NG_Name` in `sdk/nexgen` is ours, while `ngName` comes from the SDK library. In `sdk/audio64`, the `ac`, `am` and `a64` names in the last table are ours too.

The 32-slot buffers `modemVjSlots` and `signupVjSlots` hold the PPP header compression state: 32 slots of 136 bytes fill the 4,352 bytes up to the next variable. `g_8c2df7d8` is the rest of the first one.

Still unnamed: 30 variables of which the code has no use or no clear use (`g_8c0fd9b8`, `g_8c2df7d8`, `g_8c2e0c54`, `g_8c2e12fc`, `g_8c2e131c`, `g_8c3eefe8`, `g_8c3eefec`, `g_8c522f68`, `g_8c5269fc` and 21 unused variables in `ui_atoms.c`), two functions that `ui_font.c` only declares (`fn_8c08b006`, `fn_8c09f4f4`) and four C runtime functions (`fn_8c0b72a0`, `fn_8c0b74b4`, `fn_8c0c7298`, `fn_8c0e1ab4`).

### From a cvar name

| Address name | Name |
|---|---|
| `g_8c2d468c` | `cl_cheats` |
| `g_8c3e9e18` | `com_raster` |

### From the GPL source

| Address name | Name |
|---|---|
| `fn_8c03fb5a` | `CG_CrosshairPlayer` |
| `fn_8c03fb72` | `CG_LastAttacker` |
| `fn_8c041a58` | `CG_RegisterClientModelname` |
| `fn_8c0420c2` | `CG_ScanForExistingClientInfo` |
| `fn_8c0466a4` | `CG_ScoresDown_f` |
| `fn_8c04b69c` | `GetConfigString` |
| `fn_8c04c2d0` | `Key_IsDown` |
| `fn_8c04d614` | `CL_AddReliableCommand` |
| `fn_8c04e968` | `CL_LoopbackPacketEvent` |
| `fn_8c0507cc` | `S_RegisterSound` |
| `fn_8c050a88` | `S_StartLocalSound` |
| `fn_8c050b08` | `S_StopAllSounds` |
| `fn_8c050b80` | `S_AddLoopingSound` |
| `fn_8c050cb0` | `S_Respatialize` |
| `fn_8c052754` | `NET_Shutdown` |
| `fn_8c052772` | `NET_Init` |
| `fn_8c0527aa` | `Sys_StringToAdr` |
| `fn_8c07673c` | `MSG_Init` |
| `fn_8c07682c` | `MSG_WriteData` |
| `fn_8c07692a` | `MSG_ReadBits` |
| `fn_8c0769e0` | `MSG_WriteShort` |
| `fn_8c0769e4` | `MSG_WriteLong` |
| `fn_8c076b54` | `MSG_ReadShort` |
| `fn_8c076cb4` | `MSG_ReadData` |
| `fn_8c077182` | `MSG_ReadDeltaEntity` |
| `fn_8c077418` | `MSG_ReadDeltaPlayerstate` |
| `fn_8c0781a6` | `Netchan_Init` |
| `fn_8c09d02a` | `UI_SPSkillMenu` |
| `fn_8c09e6f2` | `UI_SPLevelMenu` |
| `fn_8c0a7d6e` | `Controls_GetKeyAssignment` |
| `fn_8c0a7e28` | `Controls_GetConfig` |
| `fn_8c0a7fa0` | `Controls_SetConfig` |
| `fn_8c0a9b70` | `Message_Key` |
| `fn_8c0a9dcc` | `Con_Clear_f` |
| `fn_8c0a9e1e` | `Con_ClearNotify` |
| `fn_8c0a9e70` | `Con_Linefeed` |
| `fn_8c0a9f50` | `Con_DrawNotify` |
| `fn_8c0aa156` | `Con_DrawSolidConsole` |
| `fn_8c0aa5b4` | `Con_PageUp` |
| `fn_8c0aa5ec` | `Con_PageDown` |
| `fn_8c0aa660` | `Con_Top` |
| `fn_8c0aa66c` | `Con_Bottom` |
| `fn_8c0aa67a` | `Con_Close` |
| `fn_8c0aa6a8` | `FindMatches` |
| `fn_8c0aa780` | `PrintMatches` |
| `fn_8c0aa7b2` | `keyConcatArgs` |
| `fn_8c0aaa94` | `Console_Key` |
| `fn_8c0aada8` | `Con_ToggleConsole_f` |
| `fn_8c0aae50` | `Con_Init` |
| `fn_8c0aaefa` | `CL_ConsolePrint` |
| `fn_8c0ab114` | `MField_Clear` |
| `fn_8c0ab132` | `MField_Draw` |
| `fn_8c0ae5e0` | `UI_ConsoleCommand` |
| `fn_8c0ae618` | `UI_KeyEvent` |
| `fn_8c0ae846` | `UI_Refresh` |
| `fn_8c0aea14` | `UI_SetActiveMenu` |
| `fn_8c0b2bd6` | `ArenaServers_Compare` |
| `fn_8c0b2cf4` | `ArenaServers_Sort` |
| `fn_8c0b2d6c` | `ArenaServers_Insert` |
| `fn_8c0b2ef8` | `ArenaServers_StartRefresh` |
| `fn_8c0b2f8a` | `ArenaServers_StopRefresh` |
| `fn_8c0b2fb6` | `ArenaServers_DoRefresh` |
| `g_8c101028` | `ip_socket` |
| `g_8c101af4` | `g_botInfos` |
| `g_8c101b74` | `g_arenaInfos` |
| `g_8c109ccc` | `gamecodetoui` |
| `g_8c109ce8` | `uitogamecode` |
| `g_8c17d7a0` | `cgs` |
| `g_8c232be0` | `cls` |
| `g_8c2d4678` | `cl_shownet` |
| `g_8c31695c` | `g_dmflags` |
| `g_8c3169b0` | `g_spSkill` |
| `g_8c51ef60` | `postgameMenuInfo` |
| `g_8c522eb8` | `chatField` |
| `g_8c522f6c` | `chat_team` |
| `g_8c522f70` | `chat_playerNum` |
| `g_8c522f74` | `con` |
| `g_8c5255e0` | `completionString` |
| `g_8c5255e4` | `shortestMatch` |
| `g_8c5259e4` | `matchCount` |
| `g_8c5259ec` | `weaponChangeSound` |
| `g_8c5259f0` | `dp_realtime` |
| `g_8c5259f4` | `jumpHeight` |
| `g_8c5269b8` | `g_sortkey` |

### From the SDK

| Address name | Name |
|---|---|
| `fn_8c126ef8` | `syExtChkConnect` |

### From the asset that the table registers

| Address name | Name |
|---|---|
| `g_8c51ea9c` | `uiShader_seganet5` |
| `g_8c51eaa0` | `uiShader_seganet7b` |
| `g_8c51eaa4` | `uiShader_seganet_front` |
| `g_8c51ec24` | `uiShader_winner` |
| `g_8c51ec28` | `uiShader_champion` |
| `g_8c51ec2c` | `uiShader_victory` |
| `g_8c51ec30` | `uiShader_arenalords` |
| `g_8c51ec34` | `uiShader_swirl` |
| `g_8c525a94` | `uiShader_seganet_center0` |
| `g_8c525a98` | `uiShader_seganet_center1` |
| `g_8c525a9c` | `uiShader_startup` |
| `g_8c525aa0` | `uiShader_white` |
| `g_8c525ac4` | `uiShader_connecticon_1` |
| `g_8c525ac8` | `uiShader_connecticon_2` |
| `g_8c525acc` | `uiShader_connecticon_3` |
| `g_8c525ad0` | `uiShader_connecticon_4` |
| `g_8c525ad4` | `uiShader_connecticonerror` |
| `g_8c525ae8` | `uiShader_disconnectlayer01` |
| `g_8c525aec` | `uiShader_dialog` |
| `g_8c525af0` | `uiShader_keyboard01` |
| `g_8c525af4` | `uiShader_keyboardsel` |
| `g_8c525af8` | `uiShader_keyboardsel_2` |
| `g_8c525afc` | `uiShader_console` |
| `g_8c525b00` | `uiShader_console_frame` |
| `g_8c525b04` | `uiShader_bracket_left` |
| `g_8c525b08` | `uiShader_bracket_right` |
| `g_8c525b0c` | `uiShader_button3_left0` |
| `g_8c525b10` | `uiShader_button3_left1` |
| `g_8c525b14` | `uiShader_button3_center0` |
| `g_8c525b18` | `uiShader_button3_center1` |
| `g_8c525b1c` | `uiShader_button3_right0` |
| `g_8c525b20` | `uiShader_button3_right1` |
| `g_8c525b24` | `uiShader_back_layer02` |
| `g_8c525b28` | `uiShader_back_layer03` |
| `g_8c525b2c` | `uiShader_back_layer02a` |
| `g_8c525b30` | `uiShader_back_layer03a` |
| `g_8c525b34` | `uiShader_vmu01` |
| `g_8c525b3c` | `uiShader_vmu03` |
| `g_8c525b70` | `uiShader_setup_control` |
| `g_8c525b74` | `uiShader_setup_player` |
| `g_8c525b78` | `uiShader_setup_speaker` |
| `g_8c525b7c` | `uiShader_setup_exit` |
| `g_8c525b80` | `uiShader_setup_vmu` |
| `g_8c525b84` | `uiShader_setup_arrow_left` |
| `g_8c525b88` | `uiShader_setup_arrow_right` |
| `g_8c525b8c` | `uiShader_setup_bar` |
| `g_8c525b90` | `uiShader_setup_thumb` |
| `g_8c525ba4` | `uiShader_setup_preset_sel` |
| `g_8c525ba8` | `uiShader_select` |
| `g_8c525bac` | `uiShader_icon_free_left` |
| `g_8c525bb0` | `uiShader_icon_free_right` |
| `g_8c525bb4` | `uiShader_icon_tou_left` |
| `g_8c525bb8` | `uiShader_icon_tou_right` |
| `g_8c525bbc` | `uiShader_icon_team_blue` |
| `g_8c525bc0` | `uiShader_icon_team_red` |
| `g_8c525bc4` | `uiShader_icon_ctf_blue` |
| `g_8c525bc8` | `uiShader_icon_ctf_red` |
| `g_8c525be0` | `uiShader_popup` |
| `g_8c525be8` | `uiShader_fadelogo` |
| `g_8c525bec` | `uiShader_dc_end` |
| `g_8c525bf0` | `uiShader_dc_nomap` |
| `g_8c525bf4` | `uiShader_dc_locked` |
| `g_8c525bf8` | `uiShader_dc_played` |
| `g_8c525bfc` | `uiShader_dc_boss` |
| `g_8c525c00` | `uiShader_medals` |
| `g_8c525c04` | `uiShader_medal_impressive` |
| `g_8c525c08` | `uiShader_medal_excellent` |
| `g_8c525c0c` | `uiShader_medal_gauntlet` |
| `g_8c525c10` | `uiShader_medal_frags` |
| `g_8c525c14` | `uiShader_medal_victory` |
| `g_8c525c18` | `uiShader_player_nums` |
| `g_8c525c1c` | `uiShader_player_num02` |
| `g_8c525c20` | `uiShader_player_num03` |
| `g_8c525c24` | `uiShader_player_num04` |
| `g_8c525c28` | `uiShader_vmu_ports` |
| `g_8c525c2c` | `uiShader_vmu_portb` |
| `g_8c525c30` | `uiShader_vmu_portc` |
| `g_8c525c34` | `uiShader_vmu_portd` |
| `g_8c525c38` | `uiShader_button_a` |
| `g_8c525c3c` | `uiShader_button_b` |
| `g_8c525c40` | `uiShader_button_x` |
| `g_8c525c44` | `uiShader_button_y` |
| `g_8c525c48` | `uiShader_button_y2` |
| `g_8c525c4c` | `uiShader_frame01` |
| `g_8c525c50` | `uiShader_frame02` |
| `g_8c525c54` | `uiShader_navbar` |
| `g_8c525c58` | `uiShader_navbar_left` |
| `g_8c525c5c` | `uiShader_navbar_center` |
| `g_8c525c60` | `uiShader_bracket1_layer` |
| `g_8c525c64` | `uiShader_bracket2_layer` |
| `g_8c525c68` | `uiLcd_logo` |
| `g_8c525c6c` | `uiLcd_q3arena` |
| `g_8c525c70` | `uiSound_in` |
| `g_8c525c74` | `uiSound_move` |
| `g_8c525c78` | `uiSound_out` |
| `g_8c525c7c` | `uiSound_buzz` |
| `g_8c525c84` | `uiShader_device_outline` |
| `g_8c525c88` | `uiShader_device_texture` |
| `g_8c525c8c` | `uiShader_device_joy` |
| `g_8c525c90` | `uiShader_device_key` |
| `g_8c525c94` | `uiShader_device_mouse` |
| `g_8c525c98` | `uiShader_dreamcastlogo` |
| `g_8c525c9c` | `uiShader_device_panther` |
| `g_8c525ca0` | `uiShader_font1` |
| `g_8c525ca4` | `uiShader_font2` |
| `g_8c525ca8` | `uiShader_font4` |
| `g_8c525cac` | `uiShader_font4glow` |
| `g_8c525cc4` | `uiShader_bracket1` |
| `g_8c525cc8` | `uiShader_bracket2` |
| `g_8c525ccc` | `uiShader_splash1` |
| `g_8c525cd0` | `uiShader_newlogo` |
| `g_8c525cd4` | `uiShader_pr_sega` |
| `g_8c526748` | `uiShader_quake3banner1a` |
| `g_8c52674c` | `uiShader_quake3banner1b` |
| `g_8c526750` | `uiShader_quake3_text1` |
| `g_8c526754` | `uiShader_arena_a` |
| `g_8c526758` | `uiShader_arena_r` |
| `g_8c52675c` | `uiShader_arena_e` |
| `g_8c526760` | `uiShader_arena_n` |
| `g_8c5267b4` | `uiSound_poweruprespawn` |
| `g_8c526ba4` | `uiShader_uimajor` |
| `g_8c526ba8` | `uiShader_uisarge01` |
| `g_8c526bac` | `uiShader_uisarge02` |
| `g_8c526bb0` | `uiShader_uistripe01` |
| `g_8c526bb4` | `uiShader_uislash03` |
| `g_8c526bb8` | `uiShader_uivisor01` |
| `g_8c526bbc` | `uiShader_uivisor02` |
| `g_8c526bc0` | `uiShader_uipatriot` |
| `g_8c526bc4` | `uiShader_uianarki` |
| `g_8c526bc8` | `uiShader_uiwrack` |
| `g_8c526bcc` | `uiShader_uitankjr` |
| `g_8c526bd0` | `uiShader_uiklesk` |
| `g_8c526bd4` | `uiShader_uicrash` |
| `g_8c526bd8` | `uiShader_uibfg` |
| `g_8c526bdc` | `uiShader_uirail` |
| `g_8c526be0` | `uiShader_uirocket` |
| `g_8c526be4` | `uiShader_uimachine` |
| `g_8c526be8` | `uiShader_circuit` |
| `g_8c526bec` | `uiSound_electric` |

### Descriptive names

| Address name | Name |
|---|---|
| `fn_8c046740` | `CG_ResetScoreboard` |
| `fn_8c04c298` | `CL_IsLocalServer` |
| `fn_8c04c520` | `Key_SetLocalNum` |
| `fn_8c051054` | `MDM_BuildDialString` |
| `fn_8c0511f2` | `MDM_RunConnection` |
| `fn_8c051526` | `MDM_LinkStatus` |
| `fn_8c051594` | `MDM_Disconnect` |
| `fn_8c051708` | `LAN_SeedDhcp` |
| `fn_8c051750` | `LAN_DhcpEvent` |
| `fn_8c05176e` | `LAN_SetLinkMode` |
| `fn_8c051774` | `LAN_SetTimeout` |
| `fn_8c051788` | `LAN_GetTimeout` |
| `fn_8c05179c` | `LAN_RunLink` |
| `fn_8c051844` | `LAN_SetStaticAddress` |
| `fn_8c051894` | `LAN_RunDhcp` |
| `fn_8c0519a6` | `LAN_RunPppoe` |
| `fn_8c051be8` | `LAN_RunConnection` |
| `fn_8c051d26` | `LAN_LinkStatus` |
| `fn_8c051d58` | `LAN_AdapterPresent` |
| `fn_8c051dd8` | `LAN_Disconnect` |
| `fn_8c051fa0` | `NET_CacheDns` |
| `fn_8c0520e6` | `NET_ParseIP` |
| `fn_8c0521e8` | `NET_ConnectedSeconds` |
| `fn_8c0522f2` | `NET_RunConnection` |
| `fn_8c052638` | `NET_Disconnect` |
| `fn_8c0526a0` | `NET_Connect` |
| `fn_8c052758` | `NET_LinkStatus` |
| `fn_8c05276c` | `NET_UsingLan` |
| `fn_8c052ef8` | `IMF_GetAccountStatus` |
| `fn_8c052f3c` | `IMF_ReadConfig` |
| `fn_8c052fdc` | `IMF_WriteConfig` |
| `fn_8c05307a` | `IMF_Free` |
| `fn_8c053088` | `IMF_CopyString` |
| `fn_8c0530e4` | `IMF_Init` |
| `fn_8c053132` | `IMF_Shutdown` |
| `fn_8c05316c` | `IMF_Restart` |
| `fn_8c0531d8` | `DC_IsStereo` |
| `fn_8c05328c` | `DC_StopVibration` |
| `fn_8c0532e0` | `DC_VmuChecksum` |
| `fn_8c053482` | `DC_VmuCheckFile` |
| `fn_8c0534f0` | `DC_VmuLoad` |
| `fn_8c053538` | `DC_VmuSave` |
| `fn_8c0536b8` | `DC_VmuInit` |
| `fn_8c0537cc` | `DC_VmuShutdown` |
| `fn_8c05380e` | `DC_SetVmuAlarm` |
| `fn_8c053854` | `DC_VmuLcdReady` |
| `fn_8c05387c` | `DC_VmuDrawLcd` |
| `fn_8c053a68` | `DC_RegisterVmuImage` |
| `fn_8c053b6c` | `DC_GetVmuImage` |
| `fn_8c053b90` | `DC_FreeVmuImage` |
| `fn_8c053e7c` | `DC_PlayCDTrack` |
| `fn_8c053f16` | `DC_StopCDTrack` |
| `fn_8c053f50` | `DC_PauseCDTrack` |
| `fn_8c053f72` | `DC_ResumeCDTrack` |
| `fn_8c053fea` | `DC_GetCDTrack` |
| `fn_8c054012` | `DC_QueueCDTrack` |
| `fn_8c054018` | `DC_SetVolumes` |
| `fn_8c0541f2` | `A_StopChannel` |
| `fn_8c054246` | `A_StartChannel` |
| `fn_8c05434c` | `A_UpdateChannel` |
| `fn_8c05440c` | `A_CountActiveChannels` |
| `fn_8c05448a` | `A_VoiceFinished` |
| `fn_8c0544aa` | `A_ResetSoundMemory` |
| `fn_8c0558bc` | `DC_GetDeviceType` |
| `fn_8c06bdd4` | `Q_CleanStrCopy` |
| `fn_8c06be50` | `Q_WrapText` |
| `fn_8c06beae` | `Q_FilterString` |
| `fn_8c06cac2` | `Z_CreateZone` |
| `fn_8c0752d0` | `Cvar_PackPlayerVars` |
| `fn_8c076762` | `MSG_InitFilled` |
| `fn_8c095d84` | `SegaNet_ShowInstructions` |
| `fn_8c095d90` | `SegaNet_ConfirmDecline` |
| `fn_8c095d9c` | `SegaNet_Close` |
| `fn_8c095e06` | `SegaNet_SaveAccount` |
| `fn_8c095f70` | `SegaNet_MessageAction` |
| `fn_8c09609e` | `SegaNet_ConfirmSaveAction` |
| `fn_8c0960b6` | `SegaNet_DrawButton` |
| `fn_8c096214` | `SegaNet_DrawFieldBox` |
| `fn_8c096258` | `SegaNet_MessageBodyKey` |
| `fn_8c096352` | `SegaNet_MessageBodyDraw` |
| `fn_8c0965a6` | `SegaNet_MessageCallback` |
| `fn_8c0966cc` | `SegaNet_MessageDraw` |
| `fn_8c09670a` | `SegaNet_MessageKey` |
| `fn_8c09673c` | `SegaNet_SaveAction` |
| `fn_8c096786` | `SegaNet_SaveInit` |
| `fn_8c09678e` | `SegaNet_SaveCallback` |
| `fn_8c09688c` | `SegaNet_SaveDraw` |
| `fn_8c096964` | `SegaNet_SaveKey` |
| `fn_8c096a14` | `SegaNet_NumbersAction` |
| `fn_8c096a42` | `SegaNet_NumbersInit` |
| `fn_8c096a6a` | `SegaNet_NumbersListKey` |
| `fn_8c096b7e` | `SegaNet_NumbersListDraw` |
| `fn_8c096e50` | `SegaNet_NumbersCallback` |
| `fn_8c096f38` | `SegaNet_NumbersDraw` |
| `fn_8c096f76` | `SegaNet_NumbersKey` |
| `fn_8c096fa8` | `SegaNet_StopDial` |
| `fn_8c096fda` | `SegaNet_DialCallback` |
| `fn_8c097038` | `SegaNet_DialDraw` |
| `fn_8c097254` | `SegaNet_DialKey` |
| `fn_8c097286` | `SegaNet_UpdateDialSummary` |
| `fn_8c0973d4` | `SegaNet_CheckBirthdate` |
| `fn_8c097498` | `SegaNet_SubmitForm` |
| `fn_8c0977a0` | `SegaNet_FormAction` |
| `fn_8c0977cc` | `SegaNet_UpdateFormHelp` |
| `fn_8c097830` | `SegaNet_ToggleKey` |
| `fn_8c0978cc` | `SegaNet_FormListKey` |
| `fn_8c097a0e` | `SegaNet_FormListDraw` |
| `fn_8c097d7a` | `SegaNet_FormCallback` |
| `fn_8c097e7a` | `SegaNet_FormDraw` |
| `fn_8c097eec` | `SegaNet_FormKey` |
| `fn_8c097f4a` | `SegaNet_ShowSaveMenu` |
| `fn_8c098050` | `SegaNet_ShowNumbersMenu` |
| `fn_8c0981ac` | `SegaNet_StartDial` |
| `fn_8c098324` | `SegaNet_ShowMessage` |
| `fn_8c09858a` | `SegaNet_ShowForm` |
| `fn_8c0985b0` | `SegaNet_Menu` |
| `fn_8c098698` | `Lords_DrawCredits` |
| `fn_8c098760` | `Lords_DrawFlyers` |
| `fn_8c098958` | `Lords_DrawIconColumn` |
| `fn_8c098a88` | `Lords_InitPlayer` |
| `fn_8c098bfc` | `Lords_DrawPlayer` |
| `fn_8c098c8a` | `Lords_TransitionDone` |
| `fn_8c098d18` | `Lords_Exit` |
| `fn_8c098d76` | `Lords_GetMazeCell` |
| `fn_8c098d8a` | `Lords_SetMazeCell` |
| `fn_8c098d9c` | `Lords_UpdateMaze` |
| `fn_8c0991a0` | `Lords_InitMaze` |
| `fn_8c099232` | `Lords_DrawButton` |
| `fn_8c09932c` | `Lords_ButtonEvent` |
| `fn_8c0993a4` | `Lords_Draw` |
| `fn_8c0993f4` | `Lords_Key` |
| `fn_8c099480` | `Lords_Activate` |
| `fn_8c09952a` | `Lords_Open` |
| `fn_8c09960c` | `Cheats_Close` |
| `fn_8c099b14` | `Cheats_Open` |
| `fn_8c099c08` | `ServerInfo_Close` |
| `fn_8c09a114` | `ServerInfo_Open` |
| `fn_8c09bf7c` | `Vmu_OpenCheck` |
| `fn_8c09bfdc` | `Vmu_OpenPorts` |
| `fn_8c09ce2a` | `Device_Menu` |
| `fn_8c09d310` | `UI_SPLevelMenu_UpdateLocked` |
| `fn_8c09e974` | `UI_GetHighestTier` |
| `fn_8c09fd20` | `CenterDisplay_Open` |
| `fn_8c09fd50` | `Alert_Draw` |
| `fn_8c09fe06` | `Alert_Key` |
| `fn_8c09fea0` | `Alert_Open` |
| `fn_8c09fecc` | `UI2_DrawPopupFrame` |
| `fn_8c0a011a` | `ListMenu_CursorUp` |
| `fn_8c0a0170` | `ListMenu_CursorDown` |
| `fn_8c0a0202` | `ListMenu_Push` |
| `fn_8c0a029a` | `ListMenu_Pop` |
| `fn_8c0a0348` | `ListMenu_CloseAll` |
| `fn_8c0a0370` | `ListMenu_HandleKey` |
| `fn_8c0a0480` | `ListMenu_DrawList` |
| `fn_8c0a0810` | `ListMenu_IsActive` |
| `fn_8c0a0832` | `ListMenu_Draw` |
| `fn_8c0a0852` | `ListMenu_Key` |
| `fn_8c0a089a` | `ListMenu_Reset` |
| `fn_8c0a08b8` | `ArenaOpts_LoadCvars` |
| `fn_8c0a0936` | `ArenaOpts_SaveCvars` |
| `fn_8c0a097a` | `ArenaOpts_ResetCvars` |
| `fn_8c0a09aa` | `ArenaOpts_Event` |
| `fn_8c0a0af0` | `ArenaOpts_StepSlider` |
| `fn_8c0a0b62` | `ArenaOpts_StepNumber` |
| `fn_8c0a0bec` | `ArenaOpts_ToggleOption` |
| `fn_8c0a0c24` | `ArenaOpts_DrawSlider` |
| `fn_8c0a0c9c` | `ArenaOpts_DrawNumber` |
| `fn_8c0a0cf8` | `ArenaOpts_DrawOnOff` |
| `fn_8c0a0dae` | `ArenaOpts_ListKey` |
| `fn_8c0a0fbc` | `ArenaOpts_DrawList` |
| `fn_8c0a1330` | `ArenaOpts_DrawButton` |
| `fn_8c0a1404` | `ArenaOpts_DrawReset` |
| `fn_8c0a14a0` | `ArenaOpts_Draw` |
| `fn_8c0a14d0` | `ArenaOpts_KeyHook` |
| `fn_8c0a14de` | `UI_ArenaOptsMenu` |
| `fn_8c0a1568` | `BotSelect_FindBot` |
| `fn_8c0a163e` | `BotSelect_BuildList` |
| `fn_8c0a178c` | `BotSelect_SaveSlot` |
| `fn_8c0a1830` | `BotSelect_InitView` |
| `fn_8c0a1870` | `BotSelect_UpdateModel` |
| `fn_8c0a1998` | `BotSelect_LoadSlot` |
| `fn_8c0a19fe` | `BotSelect_DrawModel` |
| `fn_8c0a1c3c` | `BotSelect_SkillKey` |
| `fn_8c0a1cba` | `BotSelect_DrawSkill` |
| `fn_8c0a1d88` | `BotSelect_ListKey` |
| `fn_8c0a1f36` | `BotSelect_DrawList` |
| `fn_8c0a2200` | `BotSelect_DrawDone` |
| `fn_8c0a2258` | `BotSelect_Draw` |
| `fn_8c0a229e` | `BotSelect_ItemKey` |
| `fn_8c0a2376` | `BotSelect_Key` |
| `fn_8c0a23ba` | `BotSelect_KeyHook` |
| `fn_8c0a23f4` | `BotSelect_Open` |
| `fn_8c0a2478` | `StartServer_NextMap` |
| `fn_8c0a250c` | `StartServer_LaunchGame` |
| `fn_8c0a26a8` | `StartServer_Fight` |
| `fn_8c0a26cc` | `StartServer_Event` |
| `fn_8c0a2810` | `StartServer_Key` |
| `fn_8c0a2964` | `StartServer_DrawLimit` |
| `fn_8c0a2a7c` | `StartServer_DrawArenas` |
| `fn_8c0a2d34` | `StartServer_DrawButton` |
| `fn_8c0a2e08` | `StartServer_Draw` |
| `fn_8c0a2e98` | `UI_StartServerMenu` |
| `fn_8c0a3064` | `Select_SaveSlot` |
| `fn_8c0a3112` | `Select_LoadSlot` |
| `fn_8c0a3250` | `Select_CountTeams` |
| `fn_8c0a32ba` | `Select_CountPlayers` |
| `fn_8c0a330e` | `Select_ApplyModel` |
| `fn_8c0a3398` | `Select_SetActiveSlot` |
| `fn_8c0a34fc` | `Select_CarouselKey` |
| `fn_8c0a3720` | `Select_DrawSlots` |
| `fn_8c0a3b2c` | `Select_Key` |
| `fn_8c0a3b50` | `Select_Draw` |
| `fn_8c0a3bc4` | `Select_Activate` |
| `fn_8c0a3c2c` | `Select_Open` |
| `fn_8c0a3d8c` | `GameType_DrawItem` |
| `fn_8c0a3f24` | `GameType_ItemKey` |
| `fn_8c0a3f80` | `GameType_Draw` |
| `fn_8c0a3fe4` | `GameType_Open` |
| `fn_8c0a4008` | `PlayerSetup_SetLcdIcon` |
| `fn_8c0a4110` | `PlayerSetup_InitRefdef` |
| `fn_8c0a4150` | `PlayerSetup_UpdateModel` |
| `fn_8c0a4260` | `PlayerSetup_DrawPlayer` |
| `fn_8c0a4440` | `PlayerSetup_DrawName` |
| `fn_8c0a4570` | `PlayerSetup_EffectsKey` |
| `fn_8c0a45ee` | `PlayerSetup_DrawEffects` |
| `fn_8c0a47e8` | `PlayerSetup_HandicapKey` |
| `fn_8c0a4868` | `PlayerSetup_DrawHandicap` |
| `fn_8c0a4994` | `PlayerSetup_CrosshairKey` |
| `fn_8c0a4a12` | `PlayerSetup_DrawCrosshair` |
| `fn_8c0a4b36` | `PlayerSetup_ModelListKey` |
| `fn_8c0a4d40` | `PlayerSetup_DrawModelList` |
| `fn_8c0a4fd4` | `PlayerSetup_DrawDone` |
| `fn_8c0a502c` | `PlayerSetup_Draw` |
| `fn_8c0a5072` | `PlayerSetup_FindModelEntry` |
| `fn_8c0a51a0` | `PlayerSetup_BuildModelList` |
| `fn_8c0a521a` | `PlayerSetup_FindModelSkin` |
| `fn_8c0a5304` | `PlayerSetup_SaveChanges` |
| `fn_8c0a5454` | `PlayerSetup_LoadSettings` |
| `fn_8c0a5564` | `PlayerSetup_KeyHook` |
| `fn_8c0a55e4` | `PlayerSetup_ItemCallback` |
| `fn_8c0a56e8` | `PlayerSetup_Key` |
| `fn_8c0a5722` | `PlayerSetup_Open` |
| `fn_8c0a5814` | `PlayerSettings_FindLoadedModel` |
| `fn_8c0a58a0` | `PlayerSettings_DrawLabel` |
| `fn_8c0a5944` | `PlayerSettings_DrawName` |
| `fn_8c0a598e` | `PlayerSettings_EffectsKey` |
| `fn_8c0a5a48` | `PlayerSettings_DrawEffects` |
| `fn_8c0a5bf0` | `PlayerSettings_HandicapKey` |
| `fn_8c0a5c76` | `PlayerSettings_DrawHandicap` |
| `fn_8c0a5d4c` | `PlayerSettings_CrosshairKey` |
| `fn_8c0a5e10` | `PlayerSettings_DrawCrosshair` |
| `fn_8c0a5eb2` | `PlayerSettings_ToggleKey` |
| `fn_8c0a5fba` | `PlayerSettings_DrawToggle` |
| `fn_8c0a60dc` | `PlayerSettings_DrawDone` |
| `fn_8c0a6140` | `PlayerSettings_Draw` |
| `fn_8c0a63b0` | `PlayerSettings_LoadSettings` |
| `fn_8c0a6600` | `PlayerSettings_SaveChanges` |
| `fn_8c0a670a` | `PlayerSettings_Close` |
| `fn_8c0a6726` | `PlayerSettings_ItemCallback` |
| `fn_8c0a6800` | `PlayerSettings_Key` |
| `fn_8c0a6860` | `PlayerSettings_Open` |
| `fn_8c0a690c` | `Controls_ApplyPreset` |
| `fn_8c0a6972` | `Controls_SaveCustomPreset` |
| `fn_8c0a69cc` | `Controls_UpdateHelp` |
| `fn_8c0a6a32` | `Controls_ClearBind` |
| `fn_8c0a6aa4` | `Controls_AssignKey` |
| `fn_8c0a6bd2` | `Controls_AdjustSlider` |
| `fn_8c0a6c76` | `Controls_ToggleValue` |
| `fn_8c0a6cbc` | `Controls_KeyName` |
| `fn_8c0a6d30` | `Controls_DrawSlider` |
| `fn_8c0a6da8` | `Controls_DrawToggle` |
| `fn_8c0a6e00` | `Controls_DrawKey` |
| `fn_8c0a6ff8` | `Controls_InitGroup` |
| `fn_8c0a7030` | `Controls_GroupKey` |
| `fn_8c0a7100` | `Controls_GroupDraw` |
| `fn_8c0a7150` | `Controls_ListKey` |
| `fn_8c0a7470` | `Controls_ListDraw` |
| `fn_8c0a783c` | `Controls_DoneDraw` |
| `fn_8c0a78a0` | `Controls_PresetKey` |
| `fn_8c0a7992` | `Controls_PresetDraw` |
| `fn_8c0a7c0a` | `Controls_Draw` |
| `fn_8c0a8072` | `Controls_Close` |
| `fn_8c0a80c8` | `Controls_ItemCallback` |
| `fn_8c0a81b4` | `Controls_Key` |
| `fn_8c0a84e8` | `Controls_Open` |
| `fn_8c0a858c` | `Fade_ComError` |
| `fn_8c0a8732` | `Fade_Start` |
| `fn_8c0a8e00` | `Pause_OpenGameOver` |
| `fn_8c0a8e14` | `Pause_OpenVote` |
| `fn_8c0a8e78` | `Pause_Open` |
| `fn_8c0a8fc4` | `SoundMenu_Apply` |
| `fn_8c0a8ffc` | `SoundMenu_Close` |
| `fn_8c0a9052` | `SoundMenu_DrawSlider` |
| `fn_8c0a91ba` | `SoundMenu_DrawStereo` |
| `fn_8c0a9294` | `SoundMenu_DrawDone` |
| `fn_8c0a92c0` | `SoundMenu_ItemKey` |
| `fn_8c0a93e0` | `SoundMenu_Draw` |
| `fn_8c0a94ee` | `SoundMenu_Key` |
| `fn_8c0a9588` | `SoundMenu_Open` |
| `fn_8c0a96c0` | `Setup_ItemKey` |
| `fn_8c0a981c` | `Setup_Draw` |
| `fn_8c0a9af0` | `Setup_Activate` |
| `fn_8c0a9b04` | `Setup_Open` |
| `fn_8c0a9ccc` | `Message_KeyLocal0` |
| `fn_8c0a9cd6` | `Con_MessageMode` |
| `fn_8c0aa832` | `CompleteCommand` |
| `fn_8c0aad70` | `Con_SetEnabled` |
| `fn_8c0ab06c` | `MField_Length` |
| `fn_8c0ab086` | `MField_SetText` |
| `fn_8c0ab338` | `MField_Key` |
| `fn_8c0ac804` | `UI_PrecacheWeapons` |
| `fn_8c0ac882` | `UI_PlayerModelId` |
| `fn_8c0acd04` | `Loading_DrawProgress` |
| `fn_8c0acdc8` | `Loading_DrawConnect` |
| `fn_8c0ad0f0` | `Loading_DrawRemote` |
| `fn_8c0ad290` | `Loading_DrawLevelshot` |
| `fn_8c0ad360` | `Loading_DrawVersus` |
| `fn_8c0ad780` | `Loading_Draw` |
| `fn_8c0ad7ce` | `Loading_Key` |
| `fn_8c0ad8a4` | `Loading_FadeInLevelshot` |
| `fn_8c0ad914` | `Loading_Open` |
| `fn_8c0ad958` | `UI2_DrawTextItem` |
| `fn_8c0ad9a0` | `UI2_DrawBitmapItem` |
| `fn_8c0ada14` | `UI2_InitHelpBox` |
| `fn_8c0adac8` | `UI2_DrawHelpBox` |
| `fn_8c0adcbc` | `UI2_FieldItemKey` |
| `fn_8c0adcc8` | `UI2_DrawFieldItem` |
| `fn_8c0adce2` | `UI2_SetFieldItemText` |
| `fn_8c0add18` | `UI2_SliderKey` |
| `fn_8c0ade32` | `UI2_RadioKey` |
| `fn_8c0adee0` | `UI2_DrawTitle` |
| `fn_8c0adf18` | `UI2_DrawMenu` |
| `fn_8c0adfa0` | `UI2_MoveCursor` |
| `fn_8c0ae066` | `UI2_SetCursorToId` |
| `fn_8c0ae092` | `UI2_DefaultKey` |
| `fn_8c0ae31a` | `UI2_DrawRects` |
| `fn_8c0ae34c` | `UI2_DrawBracketBox` |
| `fn_8c0ae408` | `UI2_DrawBracketFrame` |
| `fn_8c0ae4ec` | `UI2_DrawTextButton` |
| `fn_8c0ae612` | `UI2_PlaySound` |
| `fn_8c0ae940` | `UI2_RegisterShaders` |
| `fn_8c0ae972` | `UI2_LoadIngameAssets` |
| `fn_8c0ae9b4` | `UI2_SetPlayerMask` |
| `fn_8c0aed34` | `UI2_LerpColor` |
| `fn_8c0aed98` | `UI2_DrawStretchPicClipped` |
| `fn_8c0aef24` | `UI2_DrawString` |
| `fn_8c0af296` | `UI2_DrawPic` |
| `fn_8c0af2bc` | `UI2_DrawPicNoClip` |
| `fn_8c0af304` | `UI2_DrawPicGradientV` |
| `fn_8c0af39c` | `UI2_DrawPicGradientH` |
| `fn_8c0af43c` | `UI2_FillCutCornerRect` |
| `fn_8c0af4e6` | `UI2_DrawRect` |
| `fn_8c0af64c` | `UI2_SetClipRect` |
| `fn_8c0af67e` | `UI2_StringWidth` |
| `fn_8c0af764` | `UI2_ColorCharsToText` |
| `fn_8c0af7e4` | `UI2_TextToColorChars` |
| `fn_8c0af84c` | `UI2_CopyVisibleChars` |
| `fn_8c0af8b0` | `Splash_FadeDone` |
| `fn_8c0af8ea` | `Splash_Key` |
| `fn_8c0af8fe` | `Splash_Draw` |
| `fn_8c0af974` | `Title_DrawPlayers` |
| `fn_8c0afe48` | `Title_InitPlayers` |
| `fn_8c0b0154` | `Title_StartDemo` |
| `fn_8c0b0260` | `Title_OpenSelected` |
| `fn_8c0b0320` | `Title_ItemKey` |
| `fn_8c0b03f0` | `Title_ItemDraw` |
| `fn_8c0b0884` | `Title_ItemCallback` |
| `fn_8c0b08e0` | `Title_Draw` |
| `fn_8c0b0c94` | `Title_Key` |
| `fn_8c0b0d18` | `Title_Setup` |
| `fn_8c0b0d74` | `Title_Open` |
| `fn_8c0b0dea` | `Splash_Open` |
| `fn_8c0b0e80` | `Internet_BuildDialSummary` |
| `fn_8c0b1050` | `Internet_LoadAccount` |
| `fn_8c0b120a` | `Internet_SaveAccount` |
| `fn_8c0b1264` | `Internet_CollectChanges` |
| `fn_8c0b1750` | `Internet_ConfirmAction` |
| `fn_8c0b1858` | `Internet_Validate` |
| `fn_8c0b19fc` | `Internet_RequestAction` |
| `fn_8c0b1a44` | `Internet_UpdateHelp` |
| `fn_8c0b1aa0` | `Internet_ToggleKey` |
| `fn_8c0b1b3c` | `Internet_AccountKey` |
| `fn_8c0b1b8e` | `Internet_AccountDraw` |
| `fn_8c0b1c3c` | `Internet_ListKey` |
| `fn_8c0b1d84` | `Internet_ListDraw` |
| `fn_8c0b2118` | `Internet_ButtonDraw` |
| `fn_8c0b2230` | `Internet_ItemCallback` |
| `fn_8c0b23d4` | `Internet_Draw` |
| `fn_8c0b2404` | `Internet_Key` |
| `fn_8c0b2474` | `Internet_Init` |
| `fn_8c0b2520` | `Internet_Open` |
| `fn_8c0b2614` | `Connect_DrawStatus` |
| `fn_8c0b29f4` | `Connect_Draw` |
| `fn_8c0b2a32` | `Connect_CancelKey` |
| `fn_8c0b2a68` | `Connect_Frame` |
| `fn_8c0b2a8a` | `Connect_Open` |
| `fn_8c0b2b54` | `Lobby_CanJoin` |
| `fn_8c0b2b9c` | `Lobby_Connect` |
| `fn_8c0b3260` | `Lobby_DrawButton` |
| `fn_8c0b3398` | `Lobby_DrawSpeedBar` |
| `fn_8c0b348a` | `Lobby_DisconnectAction` |
| `fn_8c0b34d2` | `Lobby_AskDisconnect` |
| `fn_8c0b34ec` | `Lobby_CheckConnection` |
| `fn_8c0b3534` | `Lobby_ListKey` |
| `fn_8c0b3a08` | `Lobby_DrawList` |
| `fn_8c0b405a` | `Lobby_ButtonEvent` |
| `fn_8c0b4260` | `Lobby_Key` |
| `fn_8c0b4310` | `Lobby_Draw` |
| `fn_8c0b4352` | `Lobby_Activate` |
| `fn_8c0b4384` | `Lobby_Open` |
| `fn_8c0b4434` | `Confirm_DrawItem` |
| `fn_8c0b4474` | `Confirm_ItemKey` |
| `fn_8c0b44c0` | `Confirm_Draw` |
| `fn_8c0b45fa` | `Confirm_Key` |
| `fn_8c0b46b4` | `Confirm_Open` |
| `fn_8c0b474c` | `Servers_CanConnect` |
| `fn_8c0b4776` | `Servers_Connect` |
| `fn_8c0b478e` | `Servers_StartQuery` |
| `fn_8c0b4810` | `Servers_StopQuery` |
| `fn_8c0b487c` | `Servers_CheckQuery` |
| `fn_8c0b4af0` | `Servers_DrawButton` |
| `fn_8c0b4c30` | `Servers_DrawInfo` |
| `fn_8c0b507e` | `Servers_DrawAddress` |
| `fn_8c0b50dc` | `Servers_DisconnectAction` |
| `fn_8c0b50e4` | `Servers_CheckOnline` |
| `fn_8c0b516c` | `Servers_ItemKey` |
| `fn_8c0b5308` | `Servers_Draw` |
| `fn_8c0b53de` | `Servers_Activate` |
| `fn_8c0b53e6` | `Servers_KeyHook` |
| `fn_8c0b5460` | `Servers_Open` |
| `fn_8c0b54ec` | `Keyboard_Close` |
| `fn_8c0b553a` | `Keyboard_GridKey` |
| `fn_8c0b5568` | `Keyboard_GridDraw` |
| `fn_8c0b5dd2` | `Keyboard_FieldCallback` |
| `fn_8c0b5dd6` | `Keyboard_Key` |
| `fn_8c0b616c` | `Keyboard_Draw` |
| `fn_8c0b6270` | `Keyboard_Open` |
| `fn_8c0b637c` | `UI2_DrawCharacterBackdrop` |
| `fn_8c0b65a4` | `UI2_DrawWeaponBackdrop` |
| `fn_8c0b6666` | `UI2_RegisterBackdrops` |
| `fn_8c0b6728` | `UI2_DrawCircuitBackdrop` |
| `fn_8c0b8fb4` | `acGetFreePortCounts` |
| `fn_8c0b907a` | `acMarkPortOpen` |
| `fn_8c0b90e6` | `acMarkPortClosed` |
| `fn_8c0b9868` | `acCalcOctaveAndFnum` |
| `fn_8c0babc8` | `acSetVolumeTableEnabled` |
| `fn_8c0babf8` | `acG2ClearDspRegisters` |
| `fn_8c0bac72` | `acG2FifoCheck` |
| `fn_8c0bb30c` | `acTranslateVolume` |
| `fn_8c0bb32a` | `acSystemIsSoundMemory` |
| `fn_8c0bb340` | `acSystemShutdown` |
| `fn_8c0bb5a8` | `acG2GetFifoWaitCount` |
| `fn_8c0bb5ae` | `acSystemDelay` |
| `fn_8c0bb5c4` | `acSystemEnableArmInterrupt` |
| `fn_8c0bb5ce` | `acSystemDisableArmInterrupt` |
| `fn_8c0bb6c4` | `acSystemGetSystemFlag` |
| `fn_8c0bb8f8` | `Trisig_Read` |
| `fn_8c0bba38` | `Trisig_Write` |
| `fn_8c0bbb70` | `Trisig_SetModemStatus` |
| `fn_8c0bbc14` | `Trisig_GetDteSettings` |
| `fn_8c0bbc1a` | `Trisig_SetEventMask` |
| `fn_8c0bbc22` | `Trisig_SetLineControl` |
| `fn_8c0bbd12` | `Trisig_SetModemControl` |
| `fn_8c0bbd98` | `Trisig_SetBaudRate` |
| `fn_8c0bbe98` | `Trisig_UpdateDtrRts` |
| `fn_8c0bbee6` | `Trisig_StartOutput` |
| `fn_8c0bbf58` | `Trisig_PostRingEvent` |
| `fn_8c0bbfc4` | `Trisig_Open` |
| `fn_8c0bc0b2` | `Trisig_Close` |
| `fn_8c0bd0c0` | `DcLan_Open` |
| `fn_8c0bd1e6` | `DcLan_Close` |
| `fn_8c0bd274` | `DcLan_Start` |
| `fn_8c0bd37c` | `DcLan_RecvCallback` |
| `fn_8c0bd4c0` | `DcLan_SendCallback` |
| `fn_8c0bd612` | `DcLan_LinkCallback` |
| `fn_8c0bd63e` | `DcLan_ErrCallback` |
| `fn_8c0bd644` | `NG_ArpInit` |
| `fn_8c0bd666` | `NG_ArpCntl` |
| `fn_8c0bd90c` | `NG_ArpTimer` |
| `fn_8c0bda24` | `NG_ArpInput` |
| `fn_8c0bdcb8` | `NG_IpInit` |
| `fn_8c0bdcec` | `NG_IpCntl` |
| `fn_8c0bdeac` | `NG_IpTimer` |
| `fn_8c0bdf6c` | `NG_IpInput` |
| `fn_8c0be73c` | `NG_RawipInit` |
| `fn_8c0be74c` | `NG_RawipInput` |
| `fn_8c0be88e` | `NG_RawipUsrreq` |
| `fn_8c0bef3c` | `NG_TcpTemplate` |
| `fn_8c0befbe` | `NG_TcpUsrClosed` |
| `fn_8c0bf014` | `NG_TcpInit` |
| `fn_8c0bf088` | `NG_TcpCntl` |
| `fn_8c0bf0f2` | `NG_TcpTimer` |
| `fn_8c0bf31c` | `NG_TcpInput` |
| `fn_8c0c0e8c` | `NG_TcpUsrreq` |
| `fn_8c0c1408` | `NG_TcpCtloutput` |
| `fn_8c0c14dc` | `NG_UdpInit` |
| `fn_8c0c14fc` | `NG_UdpInput` |
| `fn_8c0c1782` | `NG_UdpUsrreq` |
| `fn_8c0c2560` | `NG_ApppOpen` |
| `fn_8c0c2684` | `NG_ApppClose` |
| `fn_8c0c2780` | `NG_ApppStart` |
| `fn_8c0c27b8` | `NG_ApppCntl` |
| `fn_8c0c2840` | `NG_ModemMatch` |
| `fn_8c0c2862` | `NG_ModemSendLine` |
| `fn_8c0c2a68` | `NG_PppInit` |
| `fn_8c0c2a84` | `NG_PppTimer` |
| `fn_8c0c2ad8` | `NG_PppInput` |
| `fn_8c0c2dc4` | `NG_PppSendProtocolReject` |
| `fn_8c0c2f6c` | `NG_PppoeInit` |
| `fn_8c0c2f9e` | `NG_PppoeCntl` |
| `fn_8c0c3014` | `NG_PppoeTimer` |
| `fn_8c0c30ba` | `NG_PppoeInput` |
| `fn_8c0c3510` | `NG_PppoeIfInit` |
| `fn_8c0c3578` | `NG_PppoeIfOpen` |
| `fn_8c0c35b0` | `NG_PppoeIfClose` |
| `fn_8c0c367a` | `NG_PppoeIfStart` |
| `fn_8c0c37e0` | `NG_PppoeIfCntl` |
| `fn_8c0c506c` | `NG_SignupInit` |
| `fn_8c0c50b4` | `NG_SignupStart` |
| `fn_8c0c50f0` | `NG_SignupPoll` |
| `fn_8c0c5194` | `NG_SignupStop` |
| `fn_8c0c51b0` | `NG_SignupShutdown` |
| `fn_8c0c51d6` | `NG_GetDialConfig` |
| `fn_8c0c51dc` | `NG_SetDialConfig` |
| `fn_8c0c51e2` | `NG_GetAccount` |
| `fn_8c0c51e8` | `NG_SetAccount` |
| `fn_8c0c51ee` | `NG_ReloadConfig` |
| `fn_8c0c51f4` | `NG_SaveConfig` |
| `fn_8c0cd8e4` | `NG_PrintPad` |
| `fn_8c0cd942` | `NG_DigitToChar` |
| `fn_8c0ce14c` | `a64ChainAddHandler` |
| `fn_8c0ce152` | `a64ChainDeleteHandler` |
| `fn_8c0ce2d0` | `acCmdQueueGetStats` |
| `fn_8c0ce320` | `acCmdShutdown` |
| `fn_8c0ce332` | `acCmdQueueNextBucket` |
| `fn_8c0ce342` | `acCmdQueuePrevBucket` |
| `fn_8c0ce352` | `acCmdQueueSendBucket` |
| `fn_8c0ce510` | `acCmdQueueTransferCallback` |
| `fn_8c0ce584` | `acCmdQueueAdd` |
| `fn_8c0ce660` | `acCmdSendDirect` |
| `fn_8c0ce704` | `acErrorSet` |
| `fn_8c0ce758` | `acErrorGetText` |
| `fn_8c0ce75e` | `acErrorIsSet` |
| `fn_8c0ce76a` | `acErrorClear` |
| `fn_8c0ce80c` | `acGetTransferMode` |
| `fn_8c0ce9ac` | `acTransferShutdown` |
| `fn_8c0ce9fa` | `acTransferDmaHandler` |
| `fn_8c0cea2a` | `acTransferStartNext` |
| `fn_8c0cea88` | `acTransferQueueIsFull` |
| `fn_8c0cead4` | `acTransferQueueAdd` |
| `fn_8c0ceb1c` | `acTransferQueueGetHead` |
| `fn_8c0ceb76` | `acTransferAddHandler` |
| `fn_8c0ceb8a` | `acTransferDeleteHandler` |
| `fn_8c0d2652` | `NG_ApppReceive` |
| `fn_8c0d291c` | `NG_ApppTransmit` |
| `fn_8c0d2c60` | `NG_ApppLineStatus` |
| `fn_8c0d36e8` | `NG_ChapSendChallenge` |
| `fn_8c0d37d6` | `NG_ChapNewChallenge` |
| `fn_8c0d3860` | `NG_ChapSendResponse` |
| `fn_8c0d3928` | `NG_ChapRecvChallenge` |
| `fn_8c0d39c8` | `NG_ChapRecvResponse` |
| `fn_8c0d3c2a` | `NG_ChapOutput` |
| `fn_8c0d3cc8` | `NG_IpcpUp` |
| `fn_8c0d3d64` | `NG_IpcpDown` |
| `fn_8c0d3d70` | `NG_IpcpResetCI` |
| `fn_8c0d3dd8` | `NG_IpcpReqCI` |
| `fn_8c0d4074` | `NG_IpcpAddCI` |
| `fn_8c0d417c` | `NG_IpcpNakCI` |
| `fn_8c0d42a0` | `NG_IpcpRejCI` |
| `fn_8c0d43fa` | `NG_LcpFinished` |
| `fn_8c0d4406` | `NG_LcpUp` |
| `fn_8c0d444c` | `NG_LcpDown` |
| `fn_8c0d4450` | `NG_LcpResetCI` |
| `fn_8c0d4494` | `NG_LcpReqCI` |
| `fn_8c0d4750` | `NG_LcpAddCI` |
| `fn_8c0d48a4` | `NG_LcpNakRejCI` |
| `fn_8c0d4a90` | `NG_PppLinkTerminate` |
| `fn_8c0d4aac` | `NG_PppLinkNetwork` |
| `fn_8c0d4ac6` | `NG_PppLinkDead` |
| `fn_8c0d4e88` | `NG_OnaRecvConfReq` |
| `fn_8c0d4fc2` | `NG_OnaSendConfReq` |
| `fn_8c0d50f0` | `NG_OnaRecvConfAck` |
| `fn_8c0d520e` | `NG_OnaRecvConfNakRej` |
| `fn_8c0d5314` | `NG_OnaRecvTermReq` |
| `fn_8c0d5374` | `NG_OnaRecvTermAck` |
| `fn_8c0d5434` | `NG_OnaRecvCodeRej` |
| `fn_8c0d547e` | `NG_OnaSendCodeRej` |
| `fn_8c0d55f6` | `NG_PapClose` |
| `fn_8c0d5610` | `NG_PapUp` |
| `fn_8c0d56ec` | `NG_PapSendRequest` |
| `fn_8c0d57d2` | `NG_PapNewRequest` |
| `fn_8c0d5808` | `NG_PapRecvRequest` |
| `fn_8c0d5966` | `NG_PapOutput` |
| `fn_8c0d6ed8` | `FlashCfg_Wait` |
| `fn_8c0d6efe` | `FlashCfg_ReadBlocks` |
| `fn_8c0d6f44` | `FlashCfg_WriteBlocks` |
| `fn_8c0d6f8a` | `FlashCfg_GetAccounts` |
| `fn_8c0d6f94` | `FlashCfg_GetBrowser` |
| `fn_8c0d6f9a` | `FlashCfg_Init` |
| `fn_8c0d701c` | `FlashCfg_GetDial` |
| `fn_8c0d70a8` | `FlashCfg_SetDial` |
| `fn_8c0d7172` | `FlashCfg_GetAccount` |
| `fn_8c0d72a6` | `FlashCfg_SetAccount` |
| `fn_8c0d73e0` | `FlashCfg_Reload` |
| `fn_8c0d73f6` | `FlashCfg_Save` |
| `fn_8c0d7414` | `FlashCfg_Shutdown` |
| `fn_8c0d743c` | `FlashCfg_BytesDiffer` |
| `fn_8c0d7458` | `FlashCfg_HasSuffix` |
| `fn_8c0d74c4` | `Signup_Init` |
| `fn_8c0d7604` | `Signup_Start` |
| `fn_8c0d7ef6` | `Signup_SocketError` |
| `fn_8c0d7f0e` | `Signup_RunLink` |
| `fn_8c0d83da` | `Signup_Run` |
| `fn_8c0d85d8` | `Signup_Cancel` |
| `fn_8c0d85ec` | `Signup_Shutdown` |
| `fn_8c0d864c` | `Signup_GetResult` |
| `fn_8c0d8694` | `Signup_GetErrorText` |
| `fn_8c0d86e2` | `Signup_AllocStackMem` |
| `fn_8c0d86f8` | `Signup_Connect` |
| `fn_8c0d87dc` | `Signup_PollConnect` |
| `fn_8c0d88a0` | `Signup_SendHello` |
| `fn_8c0d88ae` | `Signup_CheckHello` |
| `fn_8c0d893a` | `Signup_SendRequest` |
| `fn_8c0d8964` | `Signup_ParseReply` |
| `fn_8c0d8a72` | `Signup_CheckServerError` |
| `fn_8c0d8af0` | `Signup_CopyStr` |
| `fn_8c0d8b06` | `Signup_CopyStrN` |
| `fn_8c0d8b28` | `Signup_SerialRoom` |
| `fn_8c0d8b36` | `Signup_ResetReply` |
| `fn_8c0d8b42` | `Signup_SendQuit` |
| `fn_8c0d8b8c` | `Signup_GetConsoleId` |
| `fn_8c0d8bf4` | `Signup_HasBadChar` |
| `fn_8c0d8c2a` | `Signup_BadDate` |
| `fn_8c0d8d82` | `Signup_CloseLink` |
| `fn_8c0dc306` | `amShutdown` |
| `fn_8c0dc32e` | `amGetDriverName` |
| `fn_8c0ddd6c` | `NG_MD5GetLE32` |
| `fn_8c0ddd8e` | `NG_MD5PutLE32` |
| `fn_8c0ddf24` | `NG_MD5Transform` |
| `fn_8c0df27c` | `amHeapShutdown` |
| `fn_8c0dfef6` | `amSoundIsQChannel` |
| `fn_8c0dff48` | `amSoundGetMixLevels` |
| `fn_8c0e00b0` | `amSoundRandomizeSampleRate` |
| `fn_8c0e06b2` | `amSoundStopAll` |
| `fn_8c0e0b5c` | `amVoiceCallbackHandler` |
| `fn_8c0e0c7e` | `amVoiceInit` |
| `fn_8c0e2df8` | `a64FileInit` |
| `fn_8c0e32bc` | `a64FileAllocHandle` |
| `fn_8c0e32e2` | `a64FileFreeHandle` |
| `fn_8c0e3304` | `a64FileIsValidFd` |
| `fn_8c0e330e` | `a64FileVblankHandler` |
| `g_8c0ea354` | `lanStackConfig` |
| `g_8c0fc518` | `nexgenVerModemBuild` |
| `g_8c0fc5bc` | `nexgenVerDcLanBuild` |
| `g_8c0fc62c` | `nexgenVerOsBuild` |
| `g_8c0fcc28` | `nexgenTcpOutflags` |
| `g_8c0fcd34` | `signupIfaceName` |
| `g_8c0fcf40` | `nexgenVerNGIPBuild` |
| `g_8c0fcfb4` | `nexgenPppVersionString` |
| `g_8c0fcff4` | `nexgenPppoeVersionString` |
| `g_8c0fd03c` | `nexgenVerUtilsBuild` |
| `g_8c100d60` | `modemChat` |
| `g_8c100e50` | `modemStackConfig` |
| `g_8c100fd8` | `modemErrorText` |
| `g_8c100ff0` | `lanDhcpOptions` |
| `g_8c101010` | `lanDhcpStartTime` |
| `g_8c101014` | `lanPppoeStartTime` |
| `g_8c101018` | `netHostNames` |
| `g_8c10102c` | `cdQueuedTrack` |
| `g_8c1073fc` | `segaNetShaders` |
| `g_8c107424` | `segaNetMessages` |
| `g_8c107488` | `segaNetHelp` |
| `g_8c1074ec` | `segaNetUserField` |
| `g_8c10759c` | `segaNetPassField` |
| `g_8c10764c` | `segaNetConfirmField` |
| `g_8c1076fc` | `segaNetBirthField` |
| `g_8c1077ac` | `segaNetFirstNameField` |
| `g_8c10785c` | `segaNetLastNameField` |
| `g_8c10790c` | `segaNetAddressField` |
| `g_8c1079bc` | `segaNetAddress2Field` |
| `g_8c107a6c` | `segaNetCityField` |
| `g_8c107b1c` | `segaNetStateField` |
| `g_8c107bcc` | `segaNetZipField` |
| `g_8c107c7c` | `segaNetEmailField` |
| `g_8c107d2c` | `segaNetAreaCodeField` |
| `g_8c107ddc` | `segaNetPhoneField` |
| `g_8c107e8c` | `segaNetOutsideField` |
| `g_8c107f3c` | `segaNetCallWaitField` |
| `g_8c107fec` | `segaNetLongDistField` |
| `g_8c10809c` | `segaNetDialAreaToggle` |
| `g_8c1080a4` | `segaNetPulseToggle` |
| `g_8c1080ac` | `segaNetSummaryField` |
| `g_8c10815c` | `segaNetFormFields` |
| `g_8c10824c` | `segaNetMessageBody` |
| `g_8c10826c` | `segaNetYesButton` |
| `g_8c10828c` | `segaNetNoButton` |
| `g_8c1082ac` | `segaNetOkButton` |
| `g_8c1082cc` | `segaNetMessageItems` |
| `g_8c1082d8` | `segaNetMessageMenu` |
| `g_8c108304` | `segaNetFormList` |
| `g_8c108324` | `segaNetRegisterButton` |
| `g_8c108344` | `segaNetFormCancelButton` |
| `g_8c108364` | `segaNetFormHelpBox` |
| `g_8c1083a0` | `segaNetFormItems` |
| `g_8c1083b0` | `segaNetFormMenu` |
| `g_8c1083dc` | `segaNetDialCancelButton` |
| `g_8c1083fc` | `segaNetDialItems` |
| `g_8c108400` | `segaNetDialMenu` |
| `g_8c10842c` | `segaNetNumbersList` |
| `g_8c10844c` | `segaNetContinueButton` |
| `g_8c10846c` | `segaNetNumbersCancelButton` |
| `g_8c10848c` | `segaNetNumbersHelpBox` |
| `g_8c1084c8` | `segaNetNumbersItems` |
| `g_8c1084d8` | `segaNetNumbersMenu` |
| `g_8c108504` | `segaNetSave1Button` |
| `g_8c108524` | `segaNetSave2Button` |
| `g_8c108544` | `segaNetSaveCancelButton` |
| `g_8c108564` | `segaNetSaveHelpBox` |
| `g_8c1085a0` | `segaNetSaveItems` |
| `g_8c1085b0` | `segaNetSaveMenu` |
| `g_8c1085dc` | `lordsFlyerColors` |
| `g_8c1085f4` | `lordsShaders` |
| `g_8c108644` | `lordsBackButton` |
| `g_8c108674` | `lordsMoreButton` |
| `g_8c1086a4` | `lordsItems` |
| `g_8c1086ac` | `lordsMenu` |
| `g_8c1086d8` | `lordsSwirlVerts` |
| `g_8c108738` | `lordsCredits` |
| `g_8c108d14` | `lordsMazeBlink` |
| `g_8c108d18` | `cheatsArmorItem` |
| `g_8c108d38` | `cheatsWeaponsItem` |
| `g_8c108d58` | `cheatsHealthItem` |
| `g_8c108d78` | `cheatsPowerupsItem` |
| `g_8c108d98` | `cheatsAmmoItem` |
| `g_8c108db8` | `cheatsDoneItem` |
| `g_8c108dd8` | `cheatsItems` |
| `g_8c108df0` | `cheatsMenu` |
| `g_8c108e1c` | `serverInfoDoneItem` |
| `g_8c108e3c` | `serverInfoItems` |
| `g_8c108e40` | `serverInfoMenu` |
| `g_8c109370` | `awardDrawOrder` |
| `g_8c109434` | `alertMenu` |
| `g_8c109460` | `arenaOptsShaders` |
| `g_8c1094e8` | `arenaOptsListItem` |
| `g_8c109508` | `arenaOptsResetItem` |
| `g_8c109528` | `arenaOptsLeftBackButton` |
| `g_8c109558` | `arenaOptsFightButton` |
| `g_8c109588` | `arenaOptsRightBackButton` |
| `g_8c1095b8` | `arenaOptsItems` |
| `g_8c1095d0` | `arenaOptsMenu` |
| `g_8c1095fc` | `arenaOptsFriendlyFire` |
| `g_8c109610` | `arenaOptsSpeed` |
| `g_8c109624` | `arenaOptsGravity` |
| `g_8c109638` | `arenaOptsKnockback` |
| `g_8c10964c` | `arenaOptsQuadFactor` |
| `g_8c109660` | `arenaOptsWeaponRespawn` |
| `g_8c109674` | `arenaOptsForceRespawn` |
| `g_8c109688` | `arenaOptsBlood` |
| `g_8c10969c` | `arenaOptsWarmup` |
| `g_8c1096b0` | `arenaOptsCycleMap` |
| `g_8c1096c4` | `arenaOptsTable` |
| `g_8c109764` | `botSelectShaders` |
| `g_8c1097b4` | `botSelectSkillItem` |
| `g_8c1097d4` | `botSelectDoneItem` |
| `g_8c1097f4` | `botSelectListItem` |
| `g_8c109814` | `botSelectHelpBox` |
| `g_8c109850` | `botSelectItems` |
| `g_8c109860` | `botSelectMenu` |
| `g_8c10988c` | `botSelectHelpText` |
| `g_8c109898` | `botSelectSkillNames` |
| `g_8c1098ac` | `startServerShaders` |
| `g_8c10993c` | `startServerArenaItem` |
| `g_8c10995c` | `startServerScoreLimitItem` |
| `g_8c10997c` | `startServerTimeLimitItem` |
| `g_8c10999c` | `startServerBackButton` |
| `g_8c1099cc` | `startServerFightButton` |
| `g_8c1099fc` | `startServerMoreButton` |
| `g_8c109a2c` | `startServerItems` |
| `g_8c109a48` | `startServerMenu` |
| `g_8c109a74` | `selectShaders` |
| `g_8c109acc` | `selectCarouselItem` |
| `g_8c109aec` | `selectItems` |
| `g_8c109af4` | `selectMenu` |
| `g_8c109b20` | `playerColors` |
| `g_8c109b40` | `gameTypeShaders` |
| `g_8c109ba8` | `gameTypeFfaItem` |
| `g_8c109bc8` | `gameTypeTourneyItem` |
| `g_8c109be8` | `gameTypeTeamItem` |
| `g_8c109c08` | `gameTypeCtfItem` |
| `g_8c109c28` | `gameTypeReturnButton` |
| `g_8c109c5c` | `gameTypeItems` |
| `g_8c109c70` | `gameTypeMenu` |
| `g_8c109c9c` | `gameTypeNames` |
| `g_8c109cb4` | `gameTypeArenaKeys` |
| `g_8c109d04` | `playerSetupShaders` |
| `g_8c109d54` | `playerSetupName` |
| `g_8c109e24` | `playerSetupEffects` |
| `g_8c109e44` | `playerSetupHandicap` |
| `g_8c109e64` | `playerSetupCrosshair` |
| `g_8c109e84` | `playerSetupDone` |
| `g_8c109ea4` | `playerSetupModelList` |
| `g_8c109ec4` | `playerSetupHelp` |
| `g_8c109f00` | `playerSetupItems` |
| `g_8c109f1c` | `playerSetupMenu` |
| `g_8c109f48` | `playerSexNames` |
| `g_8c109f54` | `playerModelInfo` |
| `g_8c109f5c` | `playerModelInfoScale` |
| `g_8c10a348` | `playerFxColors` |
| `g_8c10a380` | `playerSetupHelpText` |
| `g_8c10a398` | `playerSettingsName` |
| `g_8c10a468` | `playerSettingsEffects` |
| `g_8c10a488` | `playerSettingsHandicap` |
| `g_8c10a4a8` | `playerSettingsCrosshair` |
| `g_8c10a4c8` | `playerSettingsBodyView` |
| `g_8c10a4e8` | `playerSettingsStatusBar` |
| `g_8c10a508` | `playerSettingsMessages` |
| `g_8c10a528` | `playerSettingsJumpPack` |
| `g_8c10a548` | `playerSettingsDone` |
| `g_8c10a568` | `playerSettingsItems` |
| `g_8c10a58c` | `playerSettingsMenu` |
| `g_8c10a5b8` | `controlsShaders` |
| `g_8c10a5f8` | `controlsGroupItem` |
| `g_8c10a618` | `controlsListItem` |
| `g_8c10a638` | `controlsPresetItem` |
| `g_8c10a658` | `controlsDoneItem` |
| `g_8c10a678` | `controlsHelpBox` |
| `g_8c10a6b4` | `controlsItems` |
| `g_8c10a6c4` | `controlsMenu` |
| `g_8c10a6f0` | `controlsHelpText` |
| `g_8c10a70c` | `controlsCvars` |
| `g_8c10a7ac` | `controlsBinds` |
| `g_8c10a9bc` | `controlsMovementItems` |
| `g_8c10aa4c` | `controlsLookingItems` |
| `g_8c10aaa0` | `controlsWeaponsItems` |
| `g_8c10ab48` | `controlsSensitivityItems` |
| `g_8c10ab9c` | `controlsMiscItems` |
| `g_8c10abfc` | `controlsGroupNames` |
| `g_8c10ac10` | `controlsGroups` |
| `g_8c10ac24` | `controlsKeyNames` |
| `g_8c10aeb4` | `controlsPreset1` |
| `g_8c10b210` | `controlsPreset2` |
| `g_8c10b56c` | `controlsPreset3` |
| `g_8c10b8c8` | `controlsPreset4` |
| `g_8c10bc24` | `controlsPresetCustom` |
| `g_8c10bf80` | `controlsPresetTables` |
| `g_8c10bf94` | `fadeMenu` |
| `g_8c10c36c` | `soundMenuShaders` |
| `g_8c10c3a4` | `soundTrackSlider` |
| `g_8c10c3d8` | `soundMusicSlider` |
| `g_8c10c40c` | `soundEffectsSlider` |
| `g_8c10c440` | `soundStereoRadio` |
| `g_8c10c464` | `soundDoneItem` |
| `g_8c10c484` | `soundHelpBox` |
| `g_8c10c4c0` | `soundMenuItems` |
| `g_8c10c4d4` | `soundMenu` |
| `g_8c10c500` | `soundHelpText` |
| `g_8c10c510` | `setupShaders` |
| `g_8c10c570` | `setupPlayerItem` |
| `g_8c10c590` | `setupControlsItem` |
| `g_8c10c5b0` | `setupSoundItem` |
| `g_8c10c5d0` | `setupVmuItem` |
| `g_8c10c5f0` | `setupExitItem` |
| `g_8c10c610` | `setupHelpBox` |
| `g_8c10c64c` | `setupRootItems` |
| `g_8c10c668` | `setupRootMenu` |
| `g_8c10c694` | `setupLabels` |
| `g_8c10c6a8` | `setupHelpText` |
| `g_8c10c6bc` | `setupIcons` |
| `g_8c10c6f8` | `setupDrawOrder` |
| `g_8c10c70c` | `chatFont` |
| `g_8c10c734` | `fieldTextColor` |
| `g_8c10c738` | `uiPlayerModelId` |
| `g_8c10c73c` | `loadingSlotPos` |
| `g_8c10c83c` | `loadingTeamSlotPos` |
| `g_8c10c93c` | `loadingMenu` |
| `g_8c10c968` | `uiCommonShaders` |
| `g_8c10c9c0` | `uiIngameShaders` |
| `g_8c10ca00` | `propFontGlyphs` |
| `g_8c10cd3c` | `bigFontGlyphs` |
| `g_8c10d078` | `fontProp_134x100` |
| `g_8c10d0a0` | `fontProp_59x44` |
| `g_8c10d0c8` | `fontProp_121x90` |
| `g_8c10d0f0` | `fontProp_67x50` |
| `g_8c10d118` | `fontProp_81x60` |
| `g_8c10d140` | `fontProp_50x50` |
| `g_8c10d168` | `fontProp_81x50` |
| `g_8c10d190` | `fontProp_128x95` |
| `g_8c10d1b8` | `fontProp_108x80` |
| `g_8c10d1e0` | `fontProp_67x70` |
| `g_8c10d208` | `fontProp_67x150` |
| `g_8c10d230` | `fontProp_54x120` |
| `g_8c10d258` | `fontProp_54x50` |
| `g_8c10d280` | `fontProp_80x150` |
| `g_8c10d2a8` | `fontProp_200x200` |
| `g_8c10d2d0` | `fontProp_70x60` |
| `g_8c10d2f8` | `fontProp_80x80` |
| `g_8c10d320` | `fontProp_60x60` |
| `g_8c10d348` | `fontProp_120x150` |
| `g_8c10d370` | `fontProp_60x120` |
| `g_8c10d398` | `fontProp_120x120` |
| `g_8c10d3c0` | `fontProp_60x100` |
| `g_8c10d3e8` | `fontProp_100x100` |
| `g_8c10d410` | `fontBig_160x160` |
| `g_8c10d438` | `fontBigGlow_160x160` |
| `g_8c10d460` | `fontBig_140x140` |
| `g_8c10d488` | `fontBigGlow_140x140` |
| `g_8c10d4b0` | `fontBig_80x120` |
| `g_8c10d4d8` | `fontBigGlow_80x120` |
| `g_8c10d500` | `fontBig_60x100` |
| `g_8c10d528` | `fontBigGlow_60x100` |
| `g_8c10d550` | `fontBig_200x200` |
| `g_8c10d578` | `fontBigGlow_200x200` |
| `g_8c10d5a0` | `fontBig_100x100` |
| `g_8c10d5c8` | `fontBigGlow_100x100` |
| `g_8c10d5f0` | `fontBig_120x120` |
| `g_8c10d618` | `fontBigGlow_120x120` |
| `g_8c10d640` | `fontBig_75x200` |
| `g_8c10d668` | `fontBigGlow_75x200` |
| `g_8c10d690` | `fontBig_100x150` |
| `g_8c10d6b8` | `fontBigGlow_100x150` |
| `g_8c10d6e0` | `fontFixed_100x100` |
| `g_8c10d708` | `fontFixed_120x120` |
| `g_8c10d730` | `fontFixed_80x90` |
| `g_8c10d758` | `fontFixed_93x100` |
| `g_8c10d780` | `fontFixed_80x100` |
| `g_8c10d7a8` | `fontFixed_100x140` |
| `g_8c10d7d0` | `fontFixed_200x200` |
| `g_8c10d7f8` | `fontFixed_150x150` |
| `g_8c10d820` | `fontFixed_120x140` |
| `g_8c10d848` | `fontFixed_120x100` |
| `g_8c10d870` | `fontFixed_120x120Tight` |
| `g_8c10d898` | `fontFixed_300x300` |
| `g_8c10d8c0` | `fontFixed_50x120` |
| `g_8c10d8e8` | `fontScoreboard` |
| `g_8c10d8f0` | `speedFontScaleX` |
| `g_8c10d910` | `textColorTable` |
| `g_8c10d930` | `titleShaders` |
| `g_8c10d998` | `titleItemNames` |
| `g_8c10d9ac` | `titleItem` |
| `g_8c10d9cc` | `titleItems` |
| `g_8c10d9d0` | `titleMenu` |
| `g_8c10d9fc` | `splashMenu` |
| `g_8c10da28` | `titleLetterOrder` |
| `g_8c10da3c` | `internetShaders` |
| `g_8c10dab4` | `internetHelp` |
| `g_8c10db10` | `internetUserField` |
| `g_8c10dbc0` | `internetPassField` |
| `g_8c10dc70` | `internetIpField` |
| `g_8c10dd20` | `internetMaskField` |
| `g_8c10ddd0` | `internetGatewayField` |
| `g_8c10de80` | `internetDns1Field` |
| `g_8c10df30` | `internetDns2Field` |
| `g_8c10dfe0` | `internetOutsideField` |
| `g_8c10e090` | `internetCallWaitField` |
| `g_8c10e140` | `internetLongDistField` |
| `g_8c10e1f0` | `internetAreaField` |
| `g_8c10e2a0` | `internetPhoneField` |
| `g_8c10e350` | `internetDialAreaToggle` |
| `g_8c10e358` | `internetPulseToggle` |
| `g_8c10e360` | `internetSummaryField` |
| `g_8c10e410` | `internetDialEntries` |
| `g_8c10e4a0` | `internetLanEntries` |
| `g_8c10e4f4` | `internetAccountItem` |
| `g_8c10e514` | `internetListItem` |
| `g_8c10e534` | `internetBackButton` |
| `g_8c10e564` | `internetSeganetButton` |
| `g_8c10e594` | `internetConnectButton` |
| `g_8c10e5c4` | `internetHelpBox` |
| `g_8c10e600` | `internetItems` |
| `g_8c10e618` | `internetMenu` |
| `g_8c10e644` | `connectShaders` |
| `g_8c10e694` | `connectIcons` |
| `g_8c10e70c` | `connectCancelButton` |
| `g_8c10e740` | `connectHelpBox` |
| `g_8c10e77c` | `connectItems` |
| `g_8c10e784` | `connectMenu` |
| `g_8c10e7b0` | `connectHelpText` |
| `g_8c10e7d0` | `lobbyShaders` |
| `g_8c10e828` | `lobbyRects` |
| `g_8c10e8e8` | `lobbyList` |
| `g_8c10e908` | `lobbyHelp` |
| `g_8c10e944` | `lobbyBackButton` |
| `g_8c10e974` | `lobbyFightButton` |
| `g_8c10e9a4` | `lobbyMoreButton` |
| `g_8c10e9d4` | `lobbyItems` |
| `g_8c10e9e8` | `lobbyHelpText` |
| `g_8c10ea00` | `lobbyGametypes` |
| `g_8c10ea18` | `lobbyMenu` |
| `g_8c10ea44` | `confirmYesItem` |
| `g_8c10ea64` | `confirmNoItem` |
| `g_8c10ea84` | `confirmOkItem` |
| `g_8c10eaa4` | `confirmItems` |
| `g_8c10eaac` | `confirmMenu` |
| `g_8c10ead8` | `serversShaders` |
| `g_8c10eb58` | `serversHelpText` |
| `g_8c10eb68` | `serversAddressField` |
| `g_8c10ec38` | `serversInfoItem` |
| `g_8c10ec58` | `serversBackButton` |
| `g_8c10ec88` | `serversFightButton` |
| `g_8c10ecb8` | `serversInfoButton` |
| `g_8c10ece8` | `serversHelpBox` |
| `g_8c10ed24` | `serversItems` |
| `g_8c10ed3c` | `serversMenu` |
| `g_8c10ed68` | `keyboardShaders` |
| `g_8c10ed88` | `keyboardGridItem` |
| `g_8c10eda8` | `keyboardField` |
| `g_8c10ee78` | `keyboardKeys` |
| `g_8c10efa4` | `keyboardShiftKeys` |
| `g_8c10f0d0` | `keyboardLayouts` |
| `g_8c10f0d8` | `keyboardItems` |
| `g_8c10f0dc` | `keyboardMenu` |
| `g_8c10f108` | `backdropCharLayers0` |
| `g_8c10f16c` | `backdropCharLayers1` |
| `g_8c10f194` | `backdropCharLayers2` |
| `g_8c10f1f8` | `backdropCharLayers3` |
| `g_8c10f20c` | `backdropCharShaders` |
| `g_8c10f27c` | `backdropWeaponShaders` |
| `g_8c10f2a4` | `backdropPhases` |
| `g_8c10f2b4` | `backdropLayerIndex` |
| `g_8c10f2c4` | `circuitCeilingVerts` |
| `g_8c10f324` | `circuitFloorVerts` |
| `g_8c10f390` | `acg_fifoWaitCount` |
| `g_8c10f398` | `gAmCallbackHandler` |
| `g_8c10f3b8` | `gAcSystemFlag` |
| `g_8c10f4bc` | `trisigDteCallbacks` |
| `g_8c10f4d0` | `etdName_Init` |
| `g_8c10f4dc` | `etdName_Diag` |
| `g_8c10f4e8` | `etdName_SetEthAddr` |
| `g_8c10f4fa` | `etdName_GetEthAddr` |
| `g_8c10f50c` | `etdName_SetCtlPrm` |
| `g_8c10f51d` | `etdName_GetCtlPrm` |
| `g_8c10f52e` | `etdName_CtlXmit` |
| `g_8c10f53d` | `etdName_GetEthXinf` |
| `g_8c10f54f` | `etdName_SetRecvBuf` |
| `g_8c10f561` | `etdName_SetSendBuf` |
| `g_8c10f573` | `etdName_MainDlcInt` |
| `g_8c10f58c` | `etdName_ReceiveComplete` |
| `g_8c10f5aa` | `etdName_TransferSendFrame` |
| `g_8c10f5ca` | `etdName_TransferRecvFrame` |
| `g_8c10f5ea` | `etdName_G2DmaFuncSend` |
| `g_8c10f606` | `etdName_G2DmaFuncRecv` |
| `g_8c10f622` | `etdMsg_notReady` |
| `g_8c10f636` | `etdMsg_badBufferAlign` |
| `g_8c10f64b` | `etdMsg_badBufferSize` |
| `g_8c10f65d` | `etdMsg_nullPointer` |
| `g_8c10f66d` | `etdMsg_badParam1` |
| `g_8c10f67d` | `etdMsg_badParam2` |
| `g_8c10f68d` | `etdMsg_badErrpkt` |
| `g_8c10f6a2` | `etdMsg_badXmit` |
| `g_8c10f6b5` | `etdMsg_badRcvmod` |
| `g_8c10f6ca` | `etdMsg_badTrns` |
| `g_8c10f6dd` | `etdMsg_dmaBusy` |
| `g_8c10f6e6` | `etdMsg_sendBusy` |
| `g_8c10f6f7` | `etdMsg_nullCallback` |
| `g_8c10f70d` | `etdMsg_madisonError` |
| `g_8c10f71b` | `etdMsg_lancError` |
| `g_8c10f726` | `etdMsg_diagError` |
| `g_8c10f736` | `etdMsg_badIsr` |
| `g_8c10f878` | `nexgenModemCrLf` |
| `g_8c10f87c` | `nexgenPppProtRejId` |
| `g_8c10f8b0` | `dhcpReleaseMsgType` |
| `g_8c10f8e4` | `nexgenADnsNextId` |
| `g_8c10f8e8` | `signupReady` |
| `g_8c10f8ec` | `signupRunning` |
| `g_8c10f8f0` | `signupTextAlloc` |
| `g_8c10f8f4` | `signupTextFree` |
| `g_8c10f964` | `acg_noQueueSent` |
| `g_8c10f968` | `acg_noQueueTotal` |
| `g_8c10f96c` | `acg_noQueueHistogram` |
| `g_8c10f9ec` | `gAcCmdArmCallbackHandler` |
| `g_8c10f9f0` | `gAcCmdQueueHandler` |
| `g_8c117c9c` | `nexgenPppFcsTable` |
| `g_8c117e9c` | `nexgenChapWelcomeMsg` |
| `g_8c117ea0` | `nexgenChapFailMsg` |
| `g_8c117ef4` | `nexgenPapWelcomeMsg` |
| `g_8c117ef8` | `nexgenPapFailMsg` |
| `g_8c117efc` | `segaNetDomain` |
| `g_8c117f06` | `browserSignature` |
| `g_8c117f10` | `browserHeaderByte` |
| `g_8c117f14` | `flashCfgAlloc` |
| `g_8c117f18` | `flashCfgFree` |
| `g_8c117f1c` | `flashCfgReady` |
| `g_8c117f20` | `flashCfgDirty` |
| `g_8c117f24` | `signupAlloc` |
| `g_8c117f28` | `signupFree` |
| `g_8c117f2c` | `signupSocket` |
| `g_8c117f30` | `signupIfaceOpen` |
| `g_8c117f34` | `signupPppStopping` |
| `g_8c117f38` | `signupModemOpen` |
| `g_8c117f3c` | `signupReply` |
| `g_8c117f40` | `signupReplyPos` |
| `g_8c117f44` | `signupReplyLen` |
| `g_8c117f48` | `signupReplyDone` |
| `g_8c117f4c` | `signupSendPos` |
| `g_8c117f50` | `signupSendLeft` |
| `g_8c117f54` | `signupServerError` |
| `g_8c117f58` | `signupErrorText` |
| `g_8c117f5c` | `signupRequest` |
| `g_8c117f60` | `signupResult` |
| `g_8c117f64` | `signupHost` |
| `g_8c117f80` | `signupPort` |
| `g_8c117f82` | `signupPppUser` |
| `g_8c117f8f` | `signupPppPass` |
| `g_8c117f99` | `signupToneDial` |
| `g_8c117f9e` | `signupPulseDial` |
| `g_8c117fa3` | `signupPhone` |
| `g_8c117fb0` | `signupChat` |
| `g_8c1180a0` | `signupLinkState` |
| `g_8c1180a4` | `signupState` |
| `g_8c1180a8` | `signupQuitSent` |
| `g_8c1180ac` | `signupSerialRecvBuf` |
| `g_8c1180b0` | `signupSerialSendBuf` |
| `g_8c1180b4` | `signupSocketTable` |
| `g_8c1180b8` | `signupTcpTable` |
| `g_8c1180bc` | `signupStackConfig` |
| `g_8c118244` | `signupHello` |
| `g_8c118250` | `signupHelloReply` |
| `g_8c11825c` | `signupQuit` |
| `g_8c118264` | `signupSysCfgWork` |
| `g_8c118268` | `signupHexDigits` |
| `g_8c1182d4` | `rawPrintPercent` |
| `g_8c1182d8` | `rawPrintBadFormat` |
| `g_8c1182dc` | `rawPrintEthFormat` |
| `g_8c1182e0` | `rawPrintIpFormat` |
| `g_8c1182f0` | `gInternalError` |
| `g_8c17f124` | `cgsClientinfo` |
| `g_8c17f23c` | `cgsClientLcd` |
| `g_8c17feb4` | `cgsModelCache` |
| `g_8c180a54` | `cgsCgByClientNum` |
| `g_8c180ba0` | `cgsPodiumMedia` |
| `g_8c180cc8` | `cgsYouWinSound` |
| `g_8c232c80` | `clsRealtime` |
| `g_8c2d136c` | `numLocalViews` |
| `g_8c2dd78c` | `modemRecvBuf` |
| `g_8c2de78c` | `modemSendBuf` |
| `g_8c2df78c` | `modemChatState` |
| `g_8c2df7b8` | `modemVjSlots` |
| `g_8c2e08b8` | `modemPppMem` |
| `g_8c2e0a94` | `modemSerialDev` |
| `g_8c2e0b4c` | `modemDialString` |
| `g_8c2e0b8c` | `modemIface` |
| `g_8c2e0b90` | `modemFd` |
| `g_8c2e0b94` | `modemDevTable` |
| `g_8c2e0be4` | `lanDhcpMem` |
| `g_8c2e0c3c` | `lanDhcpDns` |
| `g_8c2e0c44` | `lanPppDns1` |
| `g_8c2e0c48` | `lanPppDns2` |
| `g_8c2e0c4c` | `lanDhcpPop3` |
| `g_8c2e0c50` | `lanDhcpRouter` |
| `g_8c2e0c94` | `lanDhcpTimeout` |
| `g_8c2e0c98` | `lanPppoeTimeout` |
| `g_8c2e0c9c` | `lanLinkMode` |
| `g_8c2e0ca0` | `lanEthMem` |
| `g_8c2e0d8c` | `lanIface` |
| `g_8c2e0d90` | `lanPppoeIface` |
| `g_8c2e0d94` | `lanPppoeMem` |
| `g_8c2e11e0` | `lanArpTable` |
| `g_8c2e12f8` | `lanDhcpStatus` |
| `g_8c2e1300` | `lanDhcpState` |
| `g_8c2e1304` | `lanLinkStage` |
| `g_8c2e1308` | `lanPppoeState` |
| `g_8c2e130c` | `netError` |
| `g_8c2e1310` | `netState` |
| `g_8c2e1314` | `net_whoami` |
| `g_8c2e1318` | `netPacketsSent` |
| `g_8c2e1320` | `netSocketErrors` |
| `g_8c2e1324` | `netUseLan` |
| `g_8c2e1328` | `netSocketTable` |
| `g_8c2e17c8` | `netTcpTable` |
| `g_8c2e1e68` | `netStateTime` |
| `g_8c2e1e6c` | `netLocalAddr` |
| `g_8c2e1e70` | `netLocalMask` |
| `g_8c2e1e74` | `netGateway` |
| `g_8c2e1e78` | `netDns1` |
| `g_8c2e1e7c` | `netDns2` |
| `g_8c2e1e80` | `netPppUser` |
| `g_8c2e1ea0` | `netPppPass` |
| `g_8c2e1eb0` | `netMemory` |
| `g_8c2e1eb4` | `netDisconnectTime` |
| `g_8c2e1eb8` | `netConnectTime` |
| `g_8c2e1ebc` | `dnsCache` |
| `g_8c2e221c` | `dnsWork` |
| `g_8c2e24dc` | `dnsResult` |
| `g_8c2e24e4` | `dnsTickets` |
| `g_8c2e2504` | `vmuSaveData` |
| `g_8c2e2508` | `vmuDrives` |
| `g_8c2e250c` | `vmuFileSize` |
| `g_8c2e2bac` | `sfxMemNext` |
| `g_8c2e2bb0` | `sfxMemBase` |
| `g_8c2e2bb4` | `sfxVolume` |
| `g_8c2e2bb8` | `cdVolume` |
| `g_8c2e2bbc` | `stereoSound` |
| `g_8c2e2bc0` | `cdCurrentTrack` |
| `g_8c2e2bc4` | `cdState` |
| `g_8c3eefe4` | `netchanQport` |
| `g_8c51ea44` | `segaNetMessageAction` |
| `g_8c51ea48` | `segaNetMessageString` |
| `g_8c51ea4c` | `segaNetMessageArg` |
| `g_8c51ea50` | `segaNetMessageLines` |
| `g_8c51ea54` | `segaNetMessageScroll` |
| `g_8c51ea58` | `segaNetMessageOffset` |
| `g_8c51ea5c` | `segaNetRootMenu` |
| `g_8c51ea88` | `segaNetStackDepth` |
| `g_8c51ea8c` | `segaNetAgreed` |
| `g_8c51ea90` | `segaNetFormTop` |
| `g_8c51ea94` | `segaNetFormCursor` |
| `g_8c51ea98` | `segaNetFormScroll` |
| `g_8c51eaa8` | `segaNetInfo` |
| `g_8c51ebcc` | `segaNetReply` |
| `g_8c51ebd0` | `segaNetErrorText` |
| `g_8c51ebd4` | `segaNetNumbersTop` |
| `g_8c51ebd8` | `segaNetNumbersCursor` |
| `g_8c51ebdc` | `segaNetNumbersScroll` |
| `g_8c51ebe0` | `segaNetNumbers` |
| `g_8c51ebe4` | `segaNetNumberNames` |
| `g_8c51ebe8` | `segaNetNumberCount` |
| `g_8c51ebec` | `segaNetAccount1Name` |
| `g_8c51ec07` | `segaNetAccount2Name` |
| `g_8c51ec38` | `lordsMazeImage` |
| `g_8c51ec3c` | `lordsMazeX` |
| `g_8c51ec40` | `lordsMazeY` |
| `g_8c51ec44` | `lordsMazeWidth` |
| `g_8c51ec48` | `lordsMazeHeight` |
| `g_8c51ec4c` | `lordsMazeCells` |
| `g_8c51ec50` | `lordsMazeMoveTime` |
| `g_8c51ec54` | `lordsFlyers` |
| `g_8c51ec7c` | `lordsCreditsTime` |
| `g_8c51ec80` | `cheatsSlideTime` |
| `g_8c51ec84` | `cheatsSlideX` |
| `g_8c51ec88` | `serverInfoSlideTime` |
| `g_8c51ec8c` | `serverInfoSlideX` |
| `g_8c51ec90` | `serverInfoMapName` |
| `g_8c51ec99` | `serverInfoHostName` |
| `g_8c51ecbc` | `serverInfoMaxClients` |
| `g_8c51ecc0` | `serverInfoTimeLimit` |
| `g_8c51ecc4` | `serverInfoFragLimit` |
| `g_8c51ecc8` | `serverInfoCaptureLimit` |
| `g_8c51eccc` | `serverInfoGameType` |
| `g_8c51ecd4` | `vmuSelectedDrive` |
| `g_8c51ecf8` | `deviceReadyCount` |
| `g_8c51ecfc` | `deviceSlotLocked` |
| `g_8c51ef5c` | `postgameAction` |
| `g_8c51f0dc` | `displayCenterX` |
| `g_8c51f0e0` | `displayCenterY` |
| `g_8c51f0e4` | `centerFadeTime` |
| `g_8c51f0e8` | `alertShader_loading3` |
| `g_8c51f0ec` | `listMenuDepth` |
| `g_8c51f0f0` | `listMenuStack` |
| `g_8c51f110` | `listMenuUpper` |
| `g_8c51f114` | `listMenuLower` |
| `g_8c51f118` | `arenaOptsSelected` |
| `g_8c51f11c` | `arenaOptsTop` |
| `g_8c51f120` | `arenaOptsScroll` |
| `g_8c51f124` | `botSlots` |
| `g_8c51f1f4` | `botSelectList` |
| `g_8c52010c` | `botSelectCount` |
| `g_8c520110` | `botSelectSlot` |
| `g_8c520114` | `botSelectPlayer` |
| `g_8c520118` | `botSelectNames` |
| `g_8c520318` | `botSelectSkill` |
| `g_8c52031c` | `botSelectRefdef` |
| `g_8c52048c` | `botSelectPlayerInfo` |
| `g_8c52078c` | `botSelectModelName` |
| `g_8c5207ac` | `botSelectModelScale` |
| `g_8c5207b0` | `botSelectViewHeight` |
| `g_8c5207b4` | `botSelectCurrent` |
| `g_8c5207b8` | `botSelectFirst` |
| `g_8c5207bc` | `botSelectScroll` |
| `g_8c5207c0` | `startServerSelected` |
| `g_8c5207c4` | `startServerArenas` |
| `g_8c52098c` | `startServerNumHumans` |
| `g_8c520990` | `startServerNumBots` |
| `g_8c520994` | `startServerFragLimit` |
| `g_8c520998` | `startServerTimeLimit` |
| `g_8c52099c` | `startServerCaptureLimit` |
| `g_8c5209a0` | `startServerNumArenas` |
| `g_8c5209a4` | `startServerScroll` |
| `g_8c5209a8` | `playerSlots` |
| `g_8c520aa8` | `selectModels` |
| `g_8c5219c0` | `selectModelCount` |
| `g_8c5219c4` | `selectModelIndex` |
| `g_8c5219c8` | `selectActiveSlot` |
| `g_8c5219cc` | `selectAdvanceTime` |
| `g_8c5219d0` | `selectSlideOffset` |
| `g_8c5219d4` | `selectTeamFilter` |
| `g_8c5219d8` | `uiGameType` |
| `g_8c5219dc` | `uiCrosshairShaders` |
| `g_8c521a04` | `playerPreviewRefdef` |
| `g_8c521b74` | `uiPlayerInfo` |
| `g_8c521e74` | `playerSetupModelScale` |
| `g_8c521e78` | `playerSetupCrosshairValue` |
| `g_8c521e7c` | `playerSetupHandicapValue` |
| `g_8c521e80` | `playerSetupEffectsValue` |
| `g_8c521e84` | `playerSetupLoadedModel` |
| `g_8c521ea4` | `playerSetupCameraTilt` |
| `g_8c521ea8` | `playerSetupModels` |
| `g_8c522dc0` | `playerSetupNumModels` |
| `g_8c522dc4` | `playerSetupCurModel` |
| `g_8c522dc8` | `playerSetupFirstModel` |
| `g_8c522dcc` | `playerSetupScrollOffset` |
| `g_8c522dd0` | `playerSetupPlayerNum` |
| `g_8c522dd4` | `playerSettingsEffectsValue` |
| `g_8c522dd8` | `playerSettingsHandicapValue` |
| `g_8c522ddc` | `playerSettingsCrosshairValue` |
| `g_8c522de0` | `playerSettingsStatusBarValue` |
| `g_8c522de4` | `playerSettingsMessagesValue` |
| `g_8c522de8` | `playerSettingsBodyViewValue` |
| `g_8c522dec` | `playerSettingsSlideTime` |
| `g_8c522df0` | `playerSettingsSlideX` |
| `g_8c522df4` | `playerSettingsPlayerNum` |
| `g_8c522df8` | `playerSettingsJumpPackValue` |
| `g_8c522dfc` | `playerSettingsModelIndex` |
| `g_8c522e00` | `controlsGroupNum` |
| `g_8c522e04` | `controlsItemCount` |
| `g_8c522e08` | `controlsCursor` |
| `g_8c522e0c` | `controlsTopItem` |
| `g_8c522e10` | `controlsScrollOffset` |
| `g_8c522e14` | `controlsWaitingForKey` |
| `g_8c522e18` | `controlsPresetNum` |
| `g_8c522e1c` | `controlsChanged` |
| `g_8c522e20` | `controlsSlideTime` |
| `g_8c522e24` | `controlsSlideX` |
| `g_8c522e28` | `controlsClientNum` |
| `g_8c522e2c` | `controlsKeyNameBuf` |
| `g_8c522ea4` | `soundMenuSlideTime` |
| `g_8c522ea8` | `soundMenuSlideX` |
| `g_8c522eac` | `setupTeam` |
| `g_8c522eb0` | `setupRotation` |
| `g_8c522eb4` | `setupPlayer` |
| `g_8c5259e8` | `fieldInsertMode` |
| `g_8c5259f8` | `uiWeaponsLoadedSession` |
| `g_8c5259fc` | `loadingState` |
| `g_8c525a88` | `vmuLcdSentMask` |
| `g_8c525a8c` | `uiLoadCount` |
| `g_8c525a90` | `uiPlayerMask` |
| `g_8c525b40` | `uiZone` |
| `g_8c525b44` | `menuStack` |
| `g_8c525b6c` | `menuStackDepth` |
| `g_8c525bdc` | `activeMenu` |
| `g_8c525be4` | `uiMenuCommand` |
| `g_8c525c80` | `uiKeyDown` |
| `g_8c525cb0` | `uiClipEnabled` |
| `g_8c525cb4` | `uiClipLeft` |
| `g_8c525cb8` | `uiClipTop` |
| `g_8c525cbc` | `uiClipRight` |
| `g_8c525cc0` | `uiClipBottom` |
| `g_8c525cd8` | `scenePlayer1` |
| `g_8c525fd8` | `scenePlayer2` |
| `g_8c5262d8` | `scenePlayer3` |
| `g_8c5265d8` | `sceneRefdef` |
| `g_8c526764` | `titleLetterDelay` |
| `g_8c526778` | `titleDemoTime` |
| `g_8c52677c` | `titleCursor` |
| `g_8c526780` | `titleScroll` |
| `g_8c526784` | `titleMapLoaded` |
| `g_8c526788` | `splashTime` |
| `g_8c52678c` | `titleWeapon1` |
| `g_8c526790` | `titleWeapon2` |
| `g_8c526794` | `titleWeapon3` |
| `g_8c526798` | `titleGestureDone1` |
| `g_8c52679c` | `titleGestureDone2` |
| `g_8c5267a0` | `titleGestureDone3` |
| `g_8c5267a4` | `titleWeaponTurn1` |
| `g_8c5267a8` | `titleWeaponTurn2` |
| `g_8c5267ac` | `titleWeaponTurn3` |
| `g_8c5267b0` | `titleSoundPlayed` |
| `g_8c5267b8` | `titleBots` |
| `g_8c5267c4` | `titleDemoNum` |
| `g_8c5267c8` | `titleVmuScroll` |
| `g_8c5267cc` | `internetDialInfo` |
| `g_8c526984` | `internetAccount` |
| `g_8c526988` | `internetListTop` |
| `g_8c52698c` | `internetListCursor` |
| `g_8c526990` | `internetListScroll` |
| `g_8c526994` | `internetListCount` |
| `g_8c526998` | `internetListEntries` |
| `g_8c52699c` | `internetLanMode` |
| `g_8c5269a0` | `connectCancelled` |
| `g_8c5269a4` | `connectDoneTime` |
| `g_8c5269a8` | `connectStage` |
| `g_8c5269ac` | `connectLastStage` |
| `g_8c5269b0` | `connectErrorShown` |
| `g_8c5269b4` | `lobbyData` |
| `g_8c5269bc` | `lobbyCursor` |
| `g_8c5269c0` | `lobbyTop` |
| `g_8c5269c4` | `lobbyNumServers` |
| `g_8c5269c8` | `lobbyScroll` |
| `g_8c5269cc` | `lobbyRevealTime` |
| `g_8c5269d0` | `lobbyScanning` |
| `g_8c5269d4` | `lobbyNoResponse` |
| `g_8c5269d8` | `lobbyNextPingTime` |
| `g_8c5269dc` | `lobbyCurrentPing` |
| `g_8c5269e0` | `lobbyNumQueried` |
| `g_8c5269e4` | `lobbyMasterTimeout` |
| `g_8c5269e8` | `lobbyLinkCheckTime` |
| `g_8c5269ec` | `confirmAction` |
| `g_8c5269f0` | `confirmText1` |
| `g_8c5269f4` | `confirmText2` |
| `g_8c5269f8` | `confirmFadeTime` |
| `g_8c526a00` | `confirmArg` |
| `g_8c526a04` | `serversQuery` |
| `g_8c526af8` | `serversOnlineCheckTime` |
| `g_8c526afc` | `keyboardActive` |
| `g_8c526b00` | `keyboardTarget` |
| `g_8c526b04` | `keyboardSlideY` |
| `g_8c526b08` | `keyboardCapsLock` |
| `g_8c526b0c` | `keyboardShift` |
| `g_8c526b10` | `keyboardCursor` |
| `g_8c526b14` | `keyboardCurrentKeys` |
| `g_8c526b18` | `keyboardSlideTime` |
| `g_8c526b1c` | `keyboardTitle` |
| `g_8c526b9c` | `keyboardCallback` |
| `g_8c526ba0` | `keyboardResult` |
| `g_8c526bf4` | `circuitNextSoundTime` |
| `g_8c526c0c` | `gAcSystem` |
| `g_8c526c8c` | `acg_driverName` |
| `g_8c526dc0` | `acg_volumeTableEnabled` |
| `g_8c526ecc` | `acg_delayCounter` |
| `g_8c526ed0` | `trisigState` |
| `g_8c527024` | `nexgenIpRouteDefault` |
| `g_8c527030` | `nexgenIpFragQueue` |
| `g_8c5270dc` | `nexgenTcpLastPort` |
| `g_8c5270f0` | `nexgenUdpLastPort` |
| `g_8c5270f4` | `nexgenTimerInterval` |
| `g_8c527108` | `nexgenBufPoolAllocArg` |
| `g_8c5272e0` | `nexgenTimerLast` |
| `g_8c5272e4` | `nexgenPppIpInput` |
| `g_8c5272ec` | `nexgenPppoeIfList` |
| `g_8c5272f0` | `nexgenPppoePppInput` |
| `g_8c5272fc` | `nexgenDhcpcCurClient` |
| `g_8c527304` | `dhcpcOptMsgType` |
| `g_8c527306` | `dhcpcOptMaxMsgSize` |
| `g_8c527308` | `dhcpcOptServerId` |
| `g_8c52730c` | `dhcpcOptRequestedAddr` |
| `g_8c527310` | `dhcpcOptLeaseTime` |
| `g_8c527314` | `dhcpcOptRenewalTime` |
| `g_8c527318` | `dhcpcOptRebindTime` |
| `g_8c52731c` | `dhcpcOptParamList` |
| `g_8c52733c` | `nexgenADnsMaxTickets` |
| `g_8c527340` | `nexgenADnsTickets` |
| `g_8c527344` | `nexgenADnsTicketMask` |
| `g_8c5292d4` | `nexgenDnsServerAddr` |
| `g_8c5292dc` | `nexgenDnsTimeoutSec` |
| `g_8c5292e0` | `nexgenDnsMaxTries` |
| `g_8c5292ec` | `flashCfgWork` |
| `g_8c5292f0` | `flashCfgData` |
| `g_8c5292f4` | `signupStackMem` |
| `g_8c5292f8` | `signupDnsWork` |
| `g_8c5295b8` | `signupDnsAnswer` |
| `g_8c5295c0` | `signupDnsTicket` |
| `g_8c5295c4` | `signupReplyLeft` |
| `g_8c5295c8` | `signupServerAddr` |
| `g_8c5295cc` | `signupDialString` |
| `g_8c52962c` | `signupError` |
| `g_8c529630` | `signupChatState` |
| `g_8c52965c` | `signupModemFd` |
| `g_8c529660` | `signupPppMem` |
| `g_8c52983c` | `signupIface` |
| `g_8c529840` | `signupSerialDev` |
| `g_8c5298f8` | `signupDevTable` |
| `g_8c529998` | `signupVjSlots` |
| `g_8c52b400` | `gAmSystem` |

## Names in the client, server and game code, 2027-01-02

113 address names in the client, the server, the game and cgame have a better name now. The text above keeps the old names, so use these tables to translate. Only names changed, and lines that became longer than 120 characters are split.

Terse proposed most names, and each one was compared with the code or the GPL source. The descriptive names are ours and not original.

Two names from before changed. The real `CL_PacketEvent` is 0x8c04e8b0, which takes packets from the network. The function at 0x8c04e968 takes loopback packets and is now `CL_LoopbackPacketEvent`. The botlib variable 0x8c158984 was `g_gametype`. The game's cvar has that name now, and the botlib one is `botlibGametype`.

Names that start with `cgs`, `cls`, `svs` or `cgWeapons` and `cgItems` are addresses inside a larger struct or array. `svsNumLocalClients` is `svs` + 0x20, which `sv_init.c` calls `startTime`. It receives the number of local players from `CL_MapLoading`.

Still unnamed: `fn_8c0b7198`, a C runtime function that computes `atan2f`.

### From a cvar name

| Address name | Name |
|---|---|
| `g_8c228d28` | `cg_debug` |
| `g_8c228d3c` | `cg_overlay` |
| `g_8c2d467c` | `cl_showSend` |
| `g_8c2d4680` | `cl_timeNudge` |
| `g_8c2d4684` | `cl_showTimeDelta` |
| `g_8c316948` | `g_gametype` |
| `g_8c31696c` | `g_friendlyFire` |
| `g_8c316970` | `g_password` |
| `g_8c316978` | `g_speed` |
| `g_8c31697c` | `g_knockback` |
| `g_8c316980` | `g_quadfactor` |
| `g_8c316984` | `g_forcerespawn` |
| `g_8c316988` | `g_inactivity` |
| `g_8c31698c` | `g_debugMove` |
| `g_8c316990` | `g_debugAlloc` |
| `g_8c316994` | `g_debugDamage` |
| `g_8c3169a4` | `g_warmup` |
| `g_8c3169ac` | `g_allowVote` |
| `g_8c3169b4` | `g_spScores1` |
| `g_8c3169b8` | `g_spScores2` |
| `g_8c3169bc` | `g_spScores3` |
| `g_8c3169c0` | `g_spScores4` |
| `g_8c3169c4` | `g_spScores5` |
| `g_8c3169c8` | `g_spAwards` |

### From the GPL source

| Address name | Name |
|---|---|
| `fn_8c038ae4` | `CG_CenterPrint` |
| `fn_8c039924` | `CG_DrawIntermission` |
| `fn_8c040c68` | `CG_StartMusic` |
| `fn_8c0460cc` | `CG_DrawScoreboard` |
| `fn_8c046300` | `CG_DrawTourneyScoreboard` |
| `fn_8c0466e4` | `CG_ScoresUp_f` |
| `fn_8c04b770` | `CL_GetCurrentSnapshotNumber` |
| `fn_8c04b8fc` | `CL_SetUserCmdValue` |
| `fn_8c04d4a8` | `CL_FlushMemory` |
| `fn_8c04d53a` | `CL_StartHunkUsers` |
| `fn_8c04d660` | `CL_DemoCompleted` |
| `fn_8c04d8f6` | `CL_ClearState` |
| `fn_8c04daa8` | `CL_ForwardCommandToServer` |
| `fn_8c04e8b0` | `CL_PacketEvent` |
| `fn_8c04eacc` | `CL_MapLoading` |
| `fn_8c04ee20` | `CL_Frame` |
| `fn_8c04eec0` | `CL_Init` |
| `g_8c226ce8` | `cg_weapons` |
| `g_8c227528` | `cg_items` |
| `g_8c228d2c` | `cg_debugEvents` |
| `g_8c228d30` | `cg_errorDecay` |
| `g_8c228d34` | `cg_nopredict` |
| `g_8c228d38` | `cg_showmiss` |
| `g_8c228d40` | `cg_synchronousClients` |
| `g_8c228d44` | `cg_blood` |
| `g_8c228d48` | `cg_predictItems` |
| `g_8c228d4c` | `cg_shadows` |
| `g_8c228d50` | `cg_addMarks` |
| `g_8c228d54` | `cg_brassTime` |
| `g_8c228d58` | `cg_simpleItems` |
| `g_8c228d5c` | `cg_footsteps` |
| `g_8c228d60` | `cg_tracerChance` |
| `g_8c2d4688` | `cl_timedemo` |
| `g_8c2d4690` | `cl_pinglist` |
| `g_8c31694c` | `g_cheats` |
| `g_8c316960` | `g_fraglimit` |
| `g_8c316964` | `g_timelimit` |
| `g_8c316968` | `g_capturelimit` |
| `g_8c316998` | `g_weaponRespawn` |
| `g_8c31699c` | `g_synchronousClients` |
| `g_8c3169a8` | `g_blood` |

### Descriptive names

| Address name | Name |
|---|---|
| `fn_8c0336b4` | `Export_BotLibInitMemory` |
| `fn_8c0336ba` | `Export_BotLibClearMemory` |
| `fn_8c038a04` | `CG_DrawVmuImage` |
| `fn_8c0392c8` | `CG_DrawPlayerIconAndName` |
| `fn_8c039baa` | `CG_DrawStatusMessages` |
| `fn_8c03ac8c` | `CG_DrawStatusBar2Player` |
| `fn_8c03b234` | `CG_DrawStatusBar4Player` |
| `fn_8c03fc14` | `CG_LoadWorldMap` |
| `fn_8c040e78` | `CG_PrimeLocalClient` |
| `fn_8c043764` | `CG_RumbleClient` |
| `fn_8c044f0c` | `CG_CollectTeamScores` |
| `fn_8c044f6a` | `CG_DrawPingBar` |
| `fn_8c04504c` | `CG_DrawScoreboard1Player` |
| `fn_8c0457a8` | `CG_DrawScoreboard2Player` |
| `fn_8c045c46` | `CG_DrawScoreboard4Player` |
| `fn_8c046634` | `CG_ShowScoreboard` |
| `fn_8c04b910` | `CL_BindCGameClient` |
| `fn_8c04d5cc` | `CL_AllocLocalClient` |
| `fn_8c04d9e2` | `CL_DisconnectAll` |
| `fn_8c053224` | `DC_StartVibration` |
| `fn_8c053b86` | `DC_ClearVmuImages` |
| `fn_8c066bd8` | `SV_GetEntityToken` |
| `fn_8c06cb44` | `Cbuf_IsEmpty` |
| `fn_8c07525c` | `Cvar_UserinfoForPlayer` |
| `g_8c1003c8` | `statusBarHealthVerts` |
| `g_8c100530` | `rumbleEffects` |
| `g_8c100cb0` | `keyBindingFuncs` |
| `g_8c17d7a4` | `cgsGametype` |
| `g_8c17d914` | `cgsScores1` |
| `g_8c17d918` | `cgsScores2` |
| `g_8c180a64` | `cgsRedFlagModel` |
| `g_8c180a68` | `cgsBlueFlagModel` |
| `g_8c180a6c` | `cgsArmorModel` |
| `g_8c180a70` | `cgsArmorIcon` |
| `g_8c180ac8` | `cgsCrosshairShader` |
| `g_8c180afc` | `cgsPlasmaBallShader` |
| `g_8c180b84` | `cgsHudStatShader` |
| `g_8c180b8c` | `cgsRedFlagShader` |
| `g_8c180b90` | `cgsBlueFlagShader` |
| `g_8c226d30` | `cgWeaponsAmmoIcon` |
| `g_8c22753c` | `cgItemsIcon` |
| `g_8c228d64` | `cgScoreboard` |
| `g_8c232bdc` | `cgLastSnapshotStamp` |
| `g_8c2334ac` | `clsDemoPlayback` |
| `g_8c2d1370` | `clsLocalClients` |
| `g_8c3169cc` | `g_warmupStarted` |
| `g_8c4d30dc` | `svsNumLocalClients` |
| `g_8c51e4fc` | `svEntityParsePoint` |

## Names in the renderer, botlib and qcommon code, 2027-01-02

The last 28 address names that could be named in botlib and qcommon have a better name now. Functions of other files that this code uses are included. The renderer had no name left to give. The text above keeps the old names, so use these tables to translate. Only names changed.

Terse proposed most names, and each one was compared with the code or the GPL source. The descriptive names are ours and not original.

No code uses `time_game`, `time_frontend` and `time_backend`. Their names come from their place: id's source has the same three ints between `cl_paused` and `com_frameTime`.

Still unnamed: five variables that no code uses (`g_8c3e8f8c`, `g_8c3eefe8`, `g_8c3eefec`, `g_8c4a82e8`, `g_8c4a8338`) and five C runtime functions. These compute acos (`fn_8c0b7148`), atan2 (`fn_8c0b7198`), floor (`fn_8c0b72a0`), pow (`fn_8c0b74b4`) and tan (`fn_8c0b7930`), but their names in the library are unknown.

### From a string in the function

| Address name | Name |
|---|---|
| `g_8c159044` | `botzone` |
| `g_8c159048` | `botroute` |

### From the GPL source

| Address name | Name |
|---|---|
| `fn_8c02459c` | `AAS_AlternativeRouteGoals` |
| `g_8c15800c` | `portalmaxtraveltimes` |
| `g_8c3e9e30` | `time_game` |
| `g_8c3e9e34` | `time_frontend` |
| `g_8c3e9e38` | `time_backend` |

### Descriptive names

| Address name | Name |
|---|---|
| `fn_8c033524` | `Export_BotLibDefine` |
| `fn_8c03396c` | `BotLib_InitMemory` |
| `fn_8c033988` | `BotLib_ClearMemory` |
| `fn_8c033994` | `BotLib_GetRouteMemory` |
| `fn_8c0339dc` | `BotLib_FreeRouteMemory` |
| `fn_8c05497c` | `DC_OpenMemFile` |
| `fn_8c0549c0` | `DC_IsGDFile` |
| `fn_8c0549da` | `DC_GDFileSize` |
| `fn_8c054db8` | `DC_fopen` |
| `fn_8c054e70` | `DC_fclose` |
| `fn_8c054e82` | `DC_fflush` |
| `fn_8c054e86` | `DC_fprintf` |
| `fn_8c054ed6` | `DC_fread` |
| `fn_8c054f06` | `DC_fseek` |
| `fn_8c054f18` | `DC_ftell` |
| `fn_8c054f26` | `DC_fwrite` |
| `fn_8c055780` | `DC_PollPeripherals` |
| `fn_8c06c1f0` | `Com_sprintfLen` |
| `fn_8c06c78a` | `Zone_PrintStats` |
| `fn_8c0711d8` | `CM_InitWindingZone` |
| `fn_8c07444e` | `Z_FreeBlock` |

## Names in the SDK libraries and the rest of the DC code, 2027-01-02

398 address names in Kamui2, Shinobi, the C runtime, `src/dc`, `src/misc` and `src/intro` have a better name now. The text above keeps the old names, so use these tables to translate. Names changed, and the comments that called a name unknown.

The first table has the original names. They come from the symbol tables of the GNU libraries of the Katana R11b SDK (`Libraries/Mwerks/*.elf.lib`). A library function has the same bytes as the disc, with the relocated words masked, and matches at only one place. This proves its own name and the names of what it refers to. Three cases need more than that:

* The four stubs at 0xbb5ec to 0xbb5f8 have the same bytes as two groups of the library. They have the names of the `km2api` object, because its next function, `kmQueryFinishLastTextureDMA`, follows them on the disc.
* `_stf` and `_calcfpow` have the same bytes as `_stx` and `_calcxpow`. The disc uses the float ones, because `_fmtin` calls `_stf`.
* `kmyQueryFinishDMA` was also declared as `fn_8c0da8f8` in one file.

In the second table, the declaration in `mathf.h` or `km2vtxapi.h` agrees with the arguments and the use. All the math wrappers have the same bytes, so the kernel that each one calls decides.

The descriptive names are ours and not original, also those with a `kmy`, `kmdk` or `pd` prefix. The library has no names for static functions and variables. Terse proposed most of them.

`libRand` is `rand` of the C runtime. The game has its own `rand` at 0x8c06ad24. `randSeed` is the seed of that one; `q_math.c` calls it `next`.

The libraries also correct 12 Audio64 names of the section "Names in the UI, sound and network code", and that table has the new ones: `acCmdQueueShutdown` is now `acCmdShutdown`, `acDspClearProgram` is now `acG2ClearDspRegisters`, `acG2WaitFifo` is now `acG2FifoCheck`, `acIsAicaAddress` is now `acSystemIsSoundMemory`, `acSystemIsDriverInstalled` is now `acSystemGetSystemFlag`, `acg` is now `gAcSystem`, `acg_cmdQueueCallback` is now `gAcCmdArmCallbackHandler`, `acg_installed` is now `gAcSystemFlag`, `acg_sendCommand` is now `gAcCmdQueueHandler`, `amg` is now `gAmSystem`, `amg_callback` is now `gAmCallbackHandler`, `amg_sampleCountOverflow` is now `gInternalError`.

Still unnamed: the variables that no code uses or reads, `fn_8c056274` (empty), `fn_8c08b006` and `fn_8c09f4f4` (only declared), `g_8c526c08` (used by `longjmp`) and `g_8c527fb0` (copied by a Kamui2 callback).

### From the SDK libraries

| Address name | Name |
|---|---|
| `fn_8c0b72a0` | `floorf` |
| `fn_8c0b74b4` | `powf` |
| `fn_8c0c5374` | `_fmtin` |
| `fn_8c0c61f4` | `_fmtout` |
| `fn_8c0c6bc0` | `_in_acoss` |
| `fn_8c0c6bdc` | `_in_atan2s` |
| `fn_8c0c6c34` | `_in_ceils` |
| `fn_8c0c6c94` | `_in_floors` |
| `fn_8c0c6dfc` | `_in_pows` |
| `fn_8c0c707c` | `_in_tans` |
| `fn_8c0c7298` | `log10f` |
| `fn_8c0c76f0` | `strtol` |
| `fn_8c0c79b4` | `kmyAdjustDisplayCenter` |
| `fn_8c0c7e28` | `kmyBlankScreen` |
| `fn_8c0c7e80` | `kmyConnectInterrupt` |
| `fn_8c0c80ca` | `kmyGenerateRegionArray` |
| `fn_8c0c83f4` | `kmyCreateRegionArray` |
| `fn_8c0c85a4` | `kmyEnableHolizontalScaler` |
| `fn_8c0c8628` | `kmiInitFBControl` |
| `fn_8c0c863e` | `kmyGetFrameBufferHandle` |
| `fn_8c0c86ca` | `kmyGetFrameBufferAddress` |
| `fn_8c0c870a` | `kmyReleaseFrameBufferHandle` |
| `fn_8c0c875a` | `kmySetDisplayFrameBuffer` |
| `fn_8c0c87f2` | `kmyGetFrameBufferSize` |
| `fn_8c0c8860` | `kmyFreeArea` |
| `fn_8c0c89d8` | `kmyFreeSmallVQArea` |
| `fn_8c0c8b1c` | `kmyGarbageCollection` |
| `fn_8c0c8ebc` | `kmyGetDefaultFilterMode` |
| `fn_8c0c912c` | `kmyGetPassInfo` |
| `fn_8c0c918c` | `kmyInitAllocator` |
| `fn_8c0c9328` | `kmyInitDMADevice` |
| `fn_8c0c9400` | `kmyiDefaultCallback` |
| `fn_8c0c9404` | `kmyiUnloadCallback` |
| `fn_8c0c9428` | `kmyiInitializeCallback` |
| `fn_8c0c9458` | `kmyInitializeCallback` |
| `fn_8c0c9642` | `kmyiUnloadInterrupt` |
| `fn_8c0c9670` | `kmyiInitializeInterrupt` |
| `fn_8c0c96ee` | `kmyInitializeInterrupt` |
| `fn_8c0c9844` | `kmyInitializeJAMMA15KHz` |
| `fn_8c0c9a5c` | `kmyInitializeJAMMA31KHz` |
| `fn_8c0c9b74` | `kmyInitializeNTSC` |
| `fn_8c0c9d6c` | `kmyInitializePAL` |
| `fn_8c0ca014` | `kmyRegisterPALEXTCallback` |
| `fn_8c0ca068` | `kmyiGetPALExtRatio` |
| `fn_8c0ca094` | `kmyInitializeVGA` |
| `fn_8c0ca19c` | `kmyRegisterCallback` |
| `fn_8c0ca1c4` | `kmyRequestCallback` |
| `fn_8c0ca260` | `kmySetBorderColor` |
| `fn_8c0ca34c` | `kmySetStripBuffer` |
| `fn_8c0ca394` | `kmySetVirticalFilterMode` |
| `fn_8c0ca518` | `_kmyiDefaultPALEXTCallbackFunc` |
| `fn_8c0ca51e` | `kmiInitializeDisplayModule` |
| `fn_8c0cae14` | `kmyiSetScreenSize` |
| `fn_8c0cae60` | `kmySetDisplayBpp` |
| `fn_8c0caec4` | `kmyInitializeFogTable` |
| `fn_8c0caefc` | `kmyInitializeFog` |
| `fn_8c0caf12` | `kmyWriteFogTable` |
| `fn_8c0caf52` | `kmyUpdateFogParameter` |
| `fn_8c0cafb2` | `kmyWriteFogDMA` |
| `fn_8c0cb018` | `kmyiUnloadPVR2Hardware` |
| `fn_8c0cb02a` | `kmyiInitializePVR2Hardware` |
| `fn_8c0cb03c` | `kmyInitializeDriver` |
| `fn_8c0cb076` | `kmyUnloadDevice` |
| `fn_8c0cb154` | `kmyInitializeHardware` |
| `fn_8c0cb33e` | `kmyGetDeviceType` |
| `fn_8c0cb344` | `kmyGetPVRCoreType` |
| `fn_8c0cb34a` | `kmyGetPVRCoreRevision` |
| `fn_8c0cb45a` | `kmyInitializeTA` |
| `fn_8c0cb474` | `kmyiInitializeNativeBuffer` |
| `fn_8c0cb4dc` | `kmyRegisterNativeBuffer` |
| `fn_8c0cb578` | `kmyDeleteNativeBuffer` |
| `fn_8c0cb5ec` | `kmDiscardVertexBuffer` |
| `fn_8c0cb5f0` | `kmStopDisplayFrameBuffer` |
| `fn_8c0cb5f4` | `kmChangeLatencyModel` |
| `fn_8c0cb5f8` | `kmQueryFinishFlushVertexBuffer` |
| `fn_8c0cb5fc` | `kmQueryFinishLastTextureDMA` |
| `fn_8c0cb6d8` | `kmiFLWCTRLOBJOverflowCallback` |
| `fn_8c0cb724` | `kmiFLWCTRLITPOverflowCallback` |
| `fn_8c0cb770` | `kmiQueryFinishAllPacket` |
| `fn_8c0cb7d8` | `kmiFLWCTRLInitFLWControl` |
| `fn_8c0cb922` | `kmiFLWCTRLFindVacantQueue` |
| `fn_8c0cb9ac` | `kmiFLWCTRLFindTopQueue` |
| `fn_8c0cb9d8` | `kmiFLWCTRLFindTailQueue` |
| `fn_8c0cba04` | `kmiFLWCTRLGetVBufLockStatus` |
| `fn_8c0cba32` | `kmiFLWCTRLGetNBufLockStatus` |
| `fn_8c0cba60` | `kmiFLWCTRLGetFBLockStatus` |
| `fn_8c0cba8e` | `kmiFLWCTRLLockVBuf` |
| `fn_8c0cbaa6` | `kmiFLWCTRLLockFB` |
| `fn_8c0cbaf4` | `kmiFLWCTRLLockNBuf` |
| `fn_8c0cbb22` | `kmiFLWCTRLUnLockVBuf` |
| `fn_8c0cbb50` | `kmiFLWCTRLUnLockNBuf` |
| `fn_8c0cbb7e` | `kmiFLWCTRLUnLockFB` |
| `fn_8c0cbbac` | `kmiFLWCTRLFindFreeNBuf` |
| `fn_8c0cbc48` | `kmiFLWCTRLCheckTimeOut` |
| `fn_8c0cbcae` | `kmiFLWCTRLVsyncCallBackFunc` |
| `fn_8c0cbd70` | `kmiFLWCTRLEORCallBackFunc` |
| `fn_8c0cbe5c` | `kmiFLWCTRLEOVCallBackFunc` |
| `fn_8c0cbef2` | `kmiFLWCTRLGetRenderPacket` |
| `fn_8c0cc0e2` | `kmiFLWCTRLStartPass` |
| `fn_8c0cc152` | `kmiFLWCTRLCheckVBufOverflow` |
| `fn_8c0cc222` | `kmiFLWCTRLEoDMACallBackFunc` |
| `fn_8c0cc24c` | `kmiFLWCTRLFinalizePass` |
| `fn_8c0cc538` | `kmiFLWCTRLCheckFreeNBuf` |
| `fn_8c0cc558` | `kmiFLWCTRLLaunchPacket` |
| `fn_8c0cc7d0` | `kmiFLWCTRLCheckFinishPacket` |
| `fn_8c0cc89a` | `kmiFLWCTRLStartDMAEntry` |
| `fn_8c0cca90` | `kmiFLWCTRLStartRenderEntry` |
| `fn_8c0ccda4` | `kmiFLWCTRLStartDisplayEntry` |
| `fn_8c0cce10` | `kmiGuaranteeFFModeProcessOver` |
| `fn_8c0ccf6c` | `kmiFLWCTRLRotateReadyQueue` |
| `fn_8c0cd030` | `kmiSetNativeBufferInfo` |
| `fn_8c0cd326` | `kmiSetVertexBufferBase` |
| `fn_8c0cd844` | `kmiSetDisplayClipSize` |
| `fn_8c0cd882` | `kmiCalculateWorkSize` |
| `fn_8c0cd930` | `kmiAllocateFB` |
| `fn_8c0cda0e` | `kmiInitVertexBufferDesc` |
| `fn_8c0cda5a` | `kmiSetFBSurfaceDesc` |
| `fn_8c0cdb1c` | `kmiCheckSysConfigSetting` |
| `fn_8c0cdb54` | `kmtex_Align` |
| `fn_8c0cdb64` | `kmtex_CheckTextureFormat` |
| `fn_8c0cde4a` | `kmtex_GetTextureLevel` |
| `fn_8c0cded8` | `kmtex_ConfirmSmallVQ` |
| `fn_8c0d8ea4` | `_app_coss` |
| `fn_8c0d9374` | `_in_log10s` |
| `fn_8c0d9508` | `_in_logs` |
| `fn_8c0d9634` | `_stf` |
| `fn_8c0d96c0` | `_strchek` |
| `fn_8c0d96e8` | `_xtostr` |
| `fn_8c0d9e50` | `kmiWriteRegister` |
| `fn_8c0d9e5a` | `kmiReadRegister` |
| `fn_8c0d9f28` | `kmiCallbackEndOf` |
| `fn_8c0da164` | `kmiCallbackError` |
| `fn_8c0da238` | `kmyContinueTA` |
| `fn_8c0da2f4` | `kmyDisablePassInfoPreSort` |
| `fn_8c0da304` | `kmyDisablePassInfoZClear` |
| `fn_8c0da314` | `kmyEnablePassInfoPreSort` |
| `fn_8c0da324` | `kmyEnablePassInfoZClear` |
| `fn_8c0da368` | `kmySetSkipCount` |
| `fn_8c0da3c0` | `kmyGetBGPlaneBase` |
| `fn_8c0da538` | `kmyGetDisplayParametersInfo` |
| `fn_8c0da69c` | `kmyGetInterruptLevel` |
| `fn_8c0da6a8` | `kmyGetLastTextureDMAID` |
| `fn_8c0da700` | `kmyInitializeBGPlane` |
| `fn_8c0da7a8` | `kmyIsEnabledASyncCopy` |
| `fn_8c0da8c0` | `kmyiInitializeDriverObject` |
| `fn_8c0da8f8` | `kmyQueryFinishDMA` |
| `fn_8c0da9dc` | `kmyRegisterBGPlane` |
| `fn_8c0dadcc` | `kmiLaunchQ` |
| `fn_8c0daf00` | `kmiStartupDMA` |
| `fn_8c0db00e` | `kmyRequestDMA` |
| `fn_8c0db090` | `kmyIsDisplayOddField` |
| `fn_8c0db0a6` | `kmySetHSyncInterruptLine` |
| `fn_8c0db132` | `kmSetHSyncLine` |
| `fn_8c0db1e8` | `kmGetCurrentScanline` |
| `fn_8c0db2d8` | `kmySetDMACallback` |
| `fn_8c0db308` | `kmySetDMAValue` |
| `fn_8c0db30c` | `kmyGetDMAValue` |
| `fn_8c0db370` | `kmiSetFogDMA` |
| `fn_8c0db3a4` | `kmySetPassInfo` |
| `fn_8c0db40c` | `kmySetRegionArrayCallback` |
| `fn_8c0db448` | `kmySetTADMA` |
| `fn_8c0db474` | `kmySetTextureDMA` |
| `fn_8c0db49c` | `kmySetupTA` |
| `fn_8c0db538` | `kmyStartRender` |
| `fn_8c0db60c` | `kmyStartRenderTexture` |
| `fn_8c0db710` | `kmyUseAnotherList` |
| `fn_8c0db7b4` | `kmySetPaletteMode` |
| `fn_8c0db7cc` | `kmyUpdatePalette` |
| `fn_8c0db8e0` | `kmyCopyPaletteData` |
| `fn_8c0db940` | `kmyWritePaletteDMA` |
| `fn_8c0db954` | `kmytex_ABSalloc` |
| `fn_8c0dbb78` | `kmytex_TXalloc` |
| `fn_8c0dbc8a` | `kmytex_TXalloc2` |
| `fn_8c0dbe12` | `kmytex_FBAllocEntry` |
| `fn_8c0dbe4c` | `kmytex_FBFreeEntry` |
| `fn_8c0dbe7a` | `kmytex_FBEnQueueTop` |
| `fn_8c0dbe9e` | `kmytex_FBEnQueueEntry` |
| `fn_8c0dbeba` | `kmytex_FBDeQueueEntry` |
| `fn_8c0dbef8` | `kmytex_GetSmallVQprofile` |
| `fn_8c0dbfb4` | `kmytex_VQFreeEntry` |
| `fn_8c0dc018` | `kmytex_GetfreememEx` |
| `fn_8c0dc058` | `kmiSetupRender` |
| `fn_8c0dc19c` | `kmResetRenderer` |
| `fn_8c0dc228` | `kmiVRightArray` |
| `fn_8c0de9a8` | `_calcfpow` |
| `fn_8c0deb68` | `_calcint` |
| `fn_8c0dec14` | `_its` |
| `fn_8c0ded44` | `_xti` |
| `fn_8c0df088` | `kmyAllocateAreaWithAddress` |
| `fn_8c0df0a8` | `kmyConvertAddress64to32` |
| `fn_8c0df0d4` | `kmySetAlphaThreshold` |
| `fn_8c0df1b4` | `kmySetPunchThroughThreshold` |
| `fn_8c0df1d4` | `kmySetStrideWidth` |
| `fn_8c0e0fa0` | `_allzero` |
| `fn_8c0e0fc0` | `_calcnpw` |
| `fn_8c0e1254` | `_log10` |
| `fn_8c0e15d0` | `_mult64` |
| `fn_8c0e1640` | `_packf` |
| `fn_8c0e16ac` | `_pow5` |
| `fn_8c0e16d0` | `_power` |
| `fn_8c0e187c` | `_setsbit` |
| `fn_8c0e1978` | `_umemcmp` |
| `fn_8c0e2afc` | `_duchek` |
| `fn_8c0e2b40` | `_mult` |
| `fn_8c0e2c28` | `_pow10` |
| `fn_8c0e2cc0` | `_rnd` |
| `fn_8c0e333c` | `_mvsto2b` |
| `fn_8c11d59c` | `pdTmrAlarm` |
| `fn_8c11e0e8` | `pdMouseInit` |
| `fn_8c11e12c` | `pdMouseExit` |
| `fn_8c11e164` | `pdMouseGetButton` |
| `fn_8c11e198` | `pdMouseGetAxis` |
| `fn_8c11e1ae` | `pdMouseGetInfo` |
| `fn_8c11e1cc` | `pdMouseEnableAllCaps` |
| `fn_8c126692` | `pdVibSetStopTime` |
| `fn_8c126842` | `pdVibGetInfo` |
| `fn_8c126890` | `pdVibSetUnitInfo` |
| `fn_8c126972` | `pdVibGetUnitInfoCallback` |
| `fn_8c1269a6` | `pdVibEnumUnitCallback` |
| `fn_8c126a14` | `pdVibEnumerateUnit` |
| `fn_8c126a80` | `pdVibGetDirection` |
| `fn_8c127124` | `pdPntInit` |
| `fn_8c1271aa` | `pdPntExit` |
| `fn_8c127230` | `pdPntGetButton` |
| `fn_8c1272a0` | `pdPntGetAxis` |
| `fn_8c1272d4` | `pdPntGetInfo` |
| `fn_8c1272f8` | `pdPntEntryServerFunc` |
| `fn_8c127304` | `pdPntEntryIntFunc` |
| `fn_8c127410` | `pdPntExecServer` |
| `fn_8c134998` | `syIntAdrChk_init` |
| `fn_8c134a64` | `syIntAdrChk_putchar` |
| `fn_8c134b16` | `syIntAdrChk_getchar` |
| `fn_8c134b50` | `syIntAdrChk_finish` |
| `fn_8c134ba6` | `syIntAdrChk_prints` |
| `fn_8c134bdc` | `syIntAdrChk_printh` |
| `g_8c10f960` | `kmiFlowCTRLObject` |
| `g_8c527368` | `kmyCallbackExtension` |
| `g_8c5273f0` | `kmyInterruptExtension` |
| `g_8c527644` | `kmiExtension` |
| `g_8c527fb8` | `kmiFlowCTRLExtension` |
| `g_8c52aa98` | `kmyDisplayDevice` |
| `g_8c52aab0` | `kmyDisplayExtension` |
| `g_8c52ab78` | `kmyFBAttrib` |
| `g_8c52ac48` | `kmyDarknessObject` |
| `g_8c52ac60` | `kmyDarknessExtension` |
| `g_8c52ac6c` | `kmyPVR2Device` |
| `g_8c52ac84` | `kmyPVR2Extension` |
| `g_8c52aca0` | `kmyBGPlaneExtension` |
| `g_8c52ad68` | `kmyTAExtension` |
| `g_8c52b120` | `kmyTADevice` |
| `g_8c52b150` | `kmyFogExtension` |
| `g_8c52b360` | `kmiMiscParam` |
| `g_8c52d0e8` | `kmyPaletteExtension` |
| `g_8c549460` | `kmyDMAGlobal` |

### From the SDK headers

| Address name | Name |
|---|---|
| `fn_8c0b7148` | `acosf` |
| `fn_8c0b7198` | `atan2f` |
| `fn_8c0b7930` | `tanf` |
| `fn_8c0b8ac8` | `kmEndStrip` |
| `fn_8c0c72e8` | `strtod` |

### Descriptive names

| Address name | Name |
|---|---|
| `fn_8c052b00` | `IMF_FlashMount` |
| `fn_8c052b52` | `IMF_FlashWrite` |
| `fn_8c052bf6` | `IMF_FlashRead` |
| `fn_8c052c90` | `IMF_FlashInit` |
| `fn_8c052cf2` | `IMF_FlashShutdown` |
| `fn_8c052d20` | `IMF_FlashGetDial` |
| `fn_8c052ddc` | `IMF_FlashSetDial` |
| `fn_8c052eb4` | `IMF_FlashFlush` |
| `fn_8c053322` | `DC_VmuCompleteCallback` |
| `fn_8c053432` | `DC_VmuProgressCallback` |
| `fn_8c053470` | `DC_VmuInitCallback` |
| `fn_8c054600` | `DC_GDErrorCallback` |
| `fn_8c0547cc` | `DC_GDLookupFile` |
| `fn_8c055278` | `DC_PadEvents` |
| `fn_8c0554ca` | `DC_KeyboardEvents` |
| `fn_8c05565c` | `DC_MouseEvents` |
| `fn_8c057964` | `DC_RelocateStack` |
| `fn_8c0b7c24` | `kmyIntHandler30` |
| `fn_8c0b7c32` | `kmyIntHandler26` |
| `fn_8c0b7c40` | `kmyDefaultCallback8` |
| `fn_8c0b7c44` | `kmyDefaultCallback11` |
| `fn_8c0b7c4a` | `kmyStoredValueCallback` |
| `fn_8c0b88fe` | `kmyCopySmallVQFromTexture` |
| `fn_8c0b8a2e` | `kmyCopySmallVQToTexture` |
| `fn_8c0c5808` | `Scanf_ReadInteger` |
| `fn_8c0c5c44` | `Scanf_ReadFloat` |
| `fn_8c0c60c0` | `Scanf_ReadSet` |
| `fn_8c0c6190` | `Scanf_GetChar` |
| `fn_8c0c61d2` | `Scanf_UngetChar` |
| `fn_8c0c6934` | `Printf_FormatInteger` |
| `fn_8c0c6b3e` | `Printf_Write` |
| `fn_8c0c6b96` | `Printf_Terminate` |
| `fn_8c0c6ba6` | `Printf_StreamError` |
| `fn_8c0c7c70` | `kmyAllocateSmallVQSlot` |
| `fn_8c0c7dba` | `kmyGetFreeVQPage` |
| `fn_8c0c7df4` | `kmyLinkVQPage` |
| `fn_8c0c80a0` | `kmyWriteDummyRegion` |
| `fn_8c0c8884` | `kmyFindUsedBlock` |
| `fn_8c0c88bc` | `kmyReleaseBlock` |
| `fn_8c0c8a04` | `kmyFreeSmallVQSlot` |
| `fn_8c0c8ad2` | `kmyUnlinkVQPage` |
| `fn_8c0c8b96` | `kmyMoveTextureData` |
| `fn_8c0c8c48` | `kmySortBlockList` |
| `fn_8c0c8cfc` | `kmyFindPageByOffset` |
| `fn_8c0c8d1c` | `kmyCompactBank` |
| `fn_8c0c92cc` | `kmyResetTextureLists` |
| `fn_8c0c9490` | `kmyInterruptHandler` |
| `fn_8c0c9570` | `kmyInterruptHandlerEx` |
| `fn_8c0c963e` | `kmyDefaultIntHandler` |
| `fn_8c0c9702` | `kmyInstallIntVector` |
| `fn_8c0c97c0` | `kmyRemoveIntVector` |
| `fn_8c0ca534` | `kmyWriteFrameRegs` |
| `fn_8c0ca590` | `kmyPackFrameRegs` |
| `fn_8c0ca734` | `kmySetupFrameFormat` |
| `fn_8c0cabec` | `kmySetSyncRegs` |
| `fn_8c0cb09a` | `kmyWaitScanlineZero` |
| `fn_8c0cb3ac` | `kmyCheckPoolHandle` |
| `fn_8c0cb3b6` | `kmyTileIndexToXYColumns` |
| `fn_8c0cb3d0` | `kmyTileIndexToXYRows` |
| `fn_8c0cb3ea` | `kmyResetRenderPool` |
| `fn_8c0cb420` | `kmyInitRenderPool` |
| `fn_8c0cca44` | `kmyTileIndexToXYInRect` |
| `fn_8c0cdf2a` | `kmyCalcTextureSize` |
| `fn_8c0cdf6e` | `kmyCalcDirectTextureSize` |
| `fn_8c0cdfc0` | `kmyCalcVQTextureSize` |
| `fn_8c0ce046` | `kmyCalcPaletteTextureSize` |
| `fn_8c0ce0b2` | `kmyCalcSmallVQTextureSize` |
| `fn_8c0d9de6` | `Printf_RoundDigits` |
| `fn_8c0da828` | `kmdkWalkList` |
| `fn_8c0da83a` | `kmdkUpdateList` |
| `fn_8c0da85c` | `kmdkIsNodeListed` |
| `fn_8c0da87e` | `kmdkAddNode` |
| `fn_8c0dace0` | `kmyIsRenderPacket` |
| `fn_8c0e129e` | `Printf_Frexp` |
| `fn_8c0e141c` | `Printf_Modf` |
| `fn_8c0e1ab4` | `libRand` |
| `g_8c1010c0` | `maplePorts` |
| `g_8c1010d0` | `padKeyMap` |
| `g_8c101150` | `mouseKeyMap` |
| `g_8c101168` | `kbdModifierMap` |
| `g_8c101190` | `kbdKeyMap` |
| `g_8c102154` | `randSeed` |
| `g_8c14e394` | `pdMouseVersion` |
| `g_8c14e9dc` | `pdVibVersion` |
| `g_8c14ea94` | `pdPntVersion` |
| `g_8c14eac0` | `pdPntHandlerId` |
| `g_8c14eac4` | `pdPntRootDevices` |
| `g_8c14eac8` | `pdPntDeviceToPort` |
| `g_8c2e24e8` | `imfSettings` |
| `g_8c2e24ec` | `imfFlashWork` |
| `g_8c2e24f0` | `imfAlloc` |
| `g_8c2e24f4` | `imfFree` |
| `g_8c2e24f8` | `imfSettingsDirty` |
| `g_8c2e24fc` | `imfZoneBuffer` |
| `g_8c2e2500` | `imfZone` |
| `g_8c2e2510` | `vmuWork` |
| `g_8c2e2514` | `vmuFileImage` |
| `g_8c2e2518` | `vmuImages` |
| `g_8c2e2ba8` | `vmuIcon` |
| `g_8c2e2bc8` | `fileHandles` |
| `g_8c2e4c38` | `dirCache` |
| `g_8c2e5278` | `dirCacheCount` |
| `g_8c2e527c` | `dirCacheCurrent` |
| `g_8c3013a4` | `portStates` |
| `g_8c312d40` | `gdfsWork` |
| `g_8c313f80` | `gdfsDirBuffer` |
| `g_8c52734c` | `kmyDMAStatePtr` |
| `g_8c527350` | `kmyCallbackRegistration` |
| `g_8c527370` | `kmyCallbackTable` |
| `g_8c527628` | `kmyIntRegistration` |
| `g_8c527640` | `kmyIntEvent` |
| `g_8c527f9c` | `kmySkipEndSceneVBlankWait` |
| `g_8c527fa4` | `kmyTextureAllocFlag` |
| `g_8c527fa8` | `kmyCallback11Arg` |
| `g_8c52aad0` | `kmyDisplayReadCtrl` |
| `g_8c52ab04` | `kmyDisplayYCoeff` |
| `g_8c52ab0c` | `kmyDisplayVideoCtrl` |
| `g_8c52ab20` | `kmyDisplayWidth` |
| `g_8c52ab24` | `kmyDisplayHeight` |
| `g_8c52ab68` | `kmyDisplayStripBufferOn` |
| `g_8c52ab6c` | `kmyDisplayStripBufferLines` |
| `g_8c52ac5c` | `kmyDeviceRegisterFunc` |
| `g_8c52ac88` | `kmyDeviceFlags` |
| `g_8c52ac94` | `kmyIntHandlerMode` |
| `g_8c52ac98` | `kmyASyncCopyOn` |
| `g_8c52ac9c` | `kmyTextureCopyHandle` |
| `g_8c53025c` | `pdMouseState` |
| `g_8c5302a4` | `pdMouseExtendedOn` |
| `g_8c539098` | `pdVibPorts` |
| `g_8c539440` | `pdPntButtons` |
| `g_8c5394a0` | `pdPntAxes` |
| `g_8c5394e8` | `pdPntIdents` |
| `g_8c5394f4` | `pdPntButtonHooks` |
| `g_8c539534` | `pdPntIdentHooks` |
| `g_8c539574` | `pdPntNoButtons` |
| `g_8c53958c` | `pdPntNoAxes` |
| `g_8c53959e` | `pdPntNoIdent` |
| `g_8c549440` | `kmyCallbackStackTop` |
| `g_8c549444` | `kmyCallbackSavedSP` |

## Intro names and file names, 2027-01-02

The 37 address names in `src/intro` have a name now, and the 144 source files with an address name have a new file name. The text above keeps the old names. The tables below translate them.

- The intro names are ours. INTRO.BIN has no string or symbol that gives an original name, so each one describes what the code does.
- An SDK file has the name of its library member when a symbol table proves the member. Our spelling restores the capitals, because the object names have none.
- Where no member is proven, and for the small files where the member and the function agree, the file has the name of its function.
- `imf.c`, `stereo.c` and the offsets in `kmyPalette_cb8e0.c`, `texsubs_cbef8.c` and `texsubs_cc018.c` are ours. Those three are later parts of a member that another file starts.
- `kmSetEORCallback.c` and `kmSetPALEXTCallback.c` are Kamui2 functions. They stay in `src/sdk/runtime`.
- `km2api.c` and `kmTextureSubroutine.c` also hold functions of a second member.

| Old name | New name |
|---|---|
| `intro_8c0669c0` | `introPlayer` |
| `intro_8c0669c4` | `introPlayerParams` |
| `intro_8c0669e8` | `introMovieDone` |
| `intro_8c0669ec` | `introFadeStart` |
| `intro_8c0669f0` | `introTicks` |
| `intro_8c0669f4` | `introMovieIndex` |
| `intro_8c0669f8` | `introQuit` |
| `intro_8c0669fc` | `introPadRecvBuffer` |
| `intro_8c072a1c` | `introPadSendBuffer` |
| `intro_8c07ea3c` | `introGdfsWork` |
| `intro_8c07fdd0` | `introGdfsDirBuffer` |
| `intro_8c082a00` | `introFrameSurface0` |
| `intro_8c082a20` | `introFrameSurface1` |
| `intro_8c082a40` | `introVertexBufferDesc` |
| `intro_8c082b30` | `introFadeStripHead` |
| `intro_8c082b70` | `introSurfaces` |
| `intro_8c082b78` | `introVideoConfig` |
| `intro_8c082d70` | `introTextureWork` |
| `intro_8c082d74` | `introFrameIds` |
| `intro_8c082d80` | `introVertexBuffer` |
| `intro_8c010080` | `Intro_ExitToBoot` |
| `intro_8c010090` | `Intro_MovieErrorCallback` |
| `intro_8c0100a0` | `Intro_GDErrorCallback` |
| `intro_8c0100c4` | `Intro_VBlankHandler` |
| `intro_8c0100ee` | `Intro_SkipPressed` |
| `intro_8c0104a8` | `Intro_InitSystem` |
| `intro_8c0105ec` | `Intro_ShutdownSystem` |
| `intro_8c01063c` | `Intro_PALExtCallback` |
| `intro_8c010642` | `Intro_InitVideo` |
| `intro_8c01075c` | `Intro_ShutdownVideo` |
| `intro_8c010760` | `Intro_SetVBlankHandler` |
| `intro_8c01078c` | `Intro_BeginFrame` |
| `intro_8c010820` | `Intro_EndFrame` |
| `intro_8c0109f8` | `Intro_WaitRender` |
| `intro_8c010a22` | `Intro_InitAudio` |
| `intro_8c010ae4` | `Intro_ShutdownAudio` |
| `intro_8c010b44` | `Intro_ShowScreen` |

| Old file | New file |
|---|---|
| `misc/fn_8c052ef8.c` | `misc/imf.c` |
| `misc/fn_8c0531d8.c` | `misc/stereo.c` |
| `sdk/audio64/fn_8c0ce14c.c` | `sdk/audio64/a64chain.c` |
| `sdk/kamui/fn_8c0b7acc.c` | `sdk/kamui/kmChangeStripCullingMode.c` |
| `sdk/kamui/fn_8c0b7b1c.c` | `sdk/kamui/kmChangeStripListType.c` |
| `sdk/kamui/fn_8c0b7bcc.c` | `sdk/kamui/kmChangeStripZWriteDisable.c` |
| `sdk/kamui/fn_8c0b7c00.c` | `sdk/kamui/kmAdjustDisplayCenter.c` |
| `sdk/kamui/fn_8c0b7c24.c` | `sdk/kamui/kmInitDevice.c` |
| `sdk/kamui/fn_8c0b7f3c.c` | `sdk/kamui/kmBeginPass.c` |
| `sdk/kamui/fn_8c0b8094.c` | `sdk/kamui/kmBeginScene.c` |
| `sdk/kamui/fn_8c0b8260.c` | `sdk/kamui/kmEndPass.c` |
| `sdk/kamui/fn_8c0b8420.c` | `sdk/kamui/kmSetWaitVsyncCount.c` |
| `sdk/kamui/fn_8c0b8448.c` | `sdk/kamui/kmSetBorderColor.c` |
| `sdk/kamui/fn_8c0b845c.c` | `sdk/kamui/kmSetRegionClipping.c` |
| `sdk/kamui/fn_8c0b8478.c` | `sdk/kamui/kmRender.c` |
| `sdk/kamui/fn_8c0b84f0.c` | `sdk/kamui/kmRenderRect.c` |
| `sdk/kamui/fn_8c0b8568.c` | `sdk/kamui/kmSetSystemConfiguration.c` |
| `sdk/kamui/fn_8c0b8764.c` | `sdk/kamui/kmCreateTextureSurface.c` |
| `sdk/kamui/fn_8c0b8838.c` | `sdk/kamui/kmGarbageCollectTexture.c` |
| `sdk/kamui/fn_8c0b884c.c` | `sdk/kamui/kmGetFreeTextureMem.c` |
| `sdk/kamui/fn_8c0b8860.c` | `sdk/kamui/kmGetTexture.c` |
| `sdk/kamui/fn_8c0b899c.c` | `sdk/kamui/kmLoadTexture.c` |
| `sdk/kamui/fn_8c0b8acc.c` | `sdk/kamui/kmSetVertex.c` |
| `sdk/kamui/fn_8c0c79b4.c` | `sdk/kamui/kmyAdjustDisplayCenter.c` |
| `sdk/kamui/fn_8c0c7e28.c` | `sdk/kamui/kmyBlankScreen.c` |
| `sdk/kamui/fn_8c0c7e80.c` | `sdk/kamui/kmyConnectInterrupt.c` |
| `sdk/kamui/fn_8c0c80a0.c` | `sdk/kamui/kmyCreateRegionArray.c` |
| `sdk/kamui/fn_8c0c85a4.c` | `sdk/kamui/kmyEnableHolizontalScaler.c` |
| `sdk/kamui/fn_8c0c8628.c` | `sdk/kamui/kmyFrameBuffer.c` |
| `sdk/kamui/fn_8c0c8860.c` | `sdk/kamui/kmyFreeArea.c` |
| `sdk/kamui/fn_8c0c89d8.c` | `sdk/kamui/kmyFreeSmallVQArea.c` |
| `sdk/kamui/fn_8c0c8b1c.c` | `sdk/kamui/kmyGarbageCollection.c` |
| `sdk/kamui/fn_8c0c8ebc.c` | `sdk/kamui/kmyGetDefaultFilterMode.c` |
| `sdk/kamui/fn_8c0c912c.c` | `sdk/kamui/kmyGetPassInfo.c` |
| `sdk/kamui/fn_8c0c918c.c` | `sdk/kamui/kmyInitAllocator.c` |
| `sdk/kamui/fn_8c0c9328.c` | `sdk/kamui/kmyInitDMADevice.c` |
| `sdk/kamui/fn_8c0c9400.c` | `sdk/kamui/kmyInitializeCallback.c` |
| `sdk/kamui/fn_8c0c9490.c` | `sdk/kamui/kmyInitializeInterrupt.c` |
| `sdk/kamui/fn_8c0c9844.c` | `sdk/kamui/kmyInitializeJAMMA15KHz.c` |
| `sdk/kamui/fn_8c0c9a5c.c` | `sdk/kamui/kmyInitializeJAMMA31KHz.c` |
| `sdk/kamui/fn_8c0c9b74.c` | `sdk/kamui/kmyInitializeNTSC.c` |
| `sdk/kamui/fn_8c0c9d6c.c` | `sdk/kamui/kmyInitializePAL.c` |
| `sdk/kamui/fn_8c0ca094.c` | `sdk/kamui/kmyInitializeVGA.c` |
| `sdk/kamui/fn_8c0ca19c.c` | `sdk/kamui/kmyRegisterCallback.c` |
| `sdk/kamui/fn_8c0ca1c4.c` | `sdk/kamui/kmyRequestCallback.c` |
| `sdk/kamui/fn_8c0ca260.c` | `sdk/kamui/kmySetBorderColor.c` |
| `sdk/kamui/fn_8c0ca34c.c` | `sdk/kamui/kmySetStripBuffer.c` |
| `sdk/kamui/fn_8c0ca394.c` | `sdk/kamui/kmySetVirticalFilterMode.c` |
| `sdk/kamui/fn_8c0ca518.c` | `sdk/kamui/kmyDisp.c` |
| `sdk/kamui/fn_8c0caec4.c` | `sdk/kamui/kmyFog.c` |
| `sdk/kamui/fn_8c0cb018.c` | `sdk/kamui/kmyInit.c` |
| `sdk/kamui/fn_8c0cb3ac.c` | `sdk/kamui/kmyTA.c` |
| `sdk/kamui/fn_8c0cb5ec.c` | `sdk/kamui/km2api.c` |
| `sdk/kamui/fn_8c0cb6d8.c` | `sdk/kamui/kmFlowControl.c` |
| `sdk/kamui/fn_8c0cd030.c` | `sdk/kamui/kmiCfgUtil.c` |
| `sdk/kamui/fn_8c0cdb54.c` | `sdk/kamui/kmTextureSubroutine.c` |
| `sdk/kamui/fn_8c0d9e50.c` | `sdk/kamui/kmiReg.c` |
| `sdk/kamui/fn_8c0d9f28.c` | `sdk/kamui/kmyCallbackEndOf.c` |
| `sdk/kamui/fn_8c0da238.c` | `sdk/kamui/kmyContinueTA.c` |
| `sdk/kamui/fn_8c0da2f4.c` | `sdk/kamui/kmyDisablePassInfoPreSort.c` |
| `sdk/kamui/fn_8c0da304.c` | `sdk/kamui/kmyDisablePassInfoZClear.c` |
| `sdk/kamui/fn_8c0da314.c` | `sdk/kamui/kmyEnablePassInfoPreSort.c` |
| `sdk/kamui/fn_8c0da324.c` | `sdk/kamui/kmyEnablePassInfoZClear.c` |
| `sdk/kamui/fn_8c0da368.c` | `sdk/kamui/kmyGetBGPlaneBase.c` |
| `sdk/kamui/fn_8c0da538.c` | `sdk/kamui/kmyGetDisplayParametersInfo.c` |
| `sdk/kamui/fn_8c0da69c.c` | `sdk/kamui/kmyGetInterruptLevel.c` |
| `sdk/kamui/fn_8c0da6a8.c` | `sdk/kamui/kmyGetLastTextureDMAID.c` |
| `sdk/kamui/fn_8c0da700.c` | `sdk/kamui/kmyInitializeBGPlane.c` |
| `sdk/kamui/fn_8c0da7a8.c` | `sdk/kamui/kmyIsEnabledASyncCopy.c` |
| `sdk/kamui/fn_8c0da828.c` | `sdk/kamui/kmyObject.c` |
| `sdk/kamui/fn_8c0da9dc.c` | `sdk/kamui/kmyRegisterBGPlane.c` |
| `sdk/kamui/fn_8c0dace0.c` | `sdk/kamui/kmyRenderPacket.c` |
| `sdk/kamui/fn_8c0dadcc.c` | `sdk/kamui/kmyRequestDMA.c` |
| `sdk/kamui/fn_8c0db090.c` | `sdk/kamui/kmyScanline.c` |
| `sdk/kamui/fn_8c0db2d8.c` | `sdk/kamui/kmySetDMACallback.c` |
| `sdk/kamui/fn_8c0db308.c` | `sdk/kamui/kmySetDMAValue.c` |
| `sdk/kamui/fn_8c0db30c.c` | `sdk/kamui/kmyGetDMAValue.c` |
| `sdk/kamui/fn_8c0db370.c` | `sdk/kamui/kmiSetFogDMA.c` |
| `sdk/kamui/fn_8c0db3a4.c` | `sdk/kamui/kmySetPassInfo.c` |
| `sdk/kamui/fn_8c0db40c.c` | `sdk/kamui/kmySetRegionArrayCallback.c` |
| `sdk/kamui/fn_8c0db448.c` | `sdk/kamui/kmySetTADMA.c` |
| `sdk/kamui/fn_8c0db474.c` | `sdk/kamui/kmySetTextureDMA.c` |
| `sdk/kamui/fn_8c0db49c.c` | `sdk/kamui/kmySetupTA.c` |
| `sdk/kamui/fn_8c0db538.c` | `sdk/kamui/kmyStartRender.c` |
| `sdk/kamui/fn_8c0db60c.c` | `sdk/kamui/kmyStartRenderTexture.c` |
| `sdk/kamui/fn_8c0db710.c` | `sdk/kamui/kmyUseAnotherList.c` |
| `sdk/kamui/fn_8c0db7b4.c` | `sdk/kamui/kmyPalette.c` |
| `sdk/kamui/fn_8c0db8e0.c` | `sdk/kamui/kmyPalette_cb8e0.c` |
| `sdk/kamui/fn_8c0db954.c` | `sdk/kamui/texsubs.c` |
| `sdk/kamui/fn_8c0dbef8.c` | `sdk/kamui/texsubs_cbef8.c` |
| `sdk/kamui/fn_8c0dc018.c` | `sdk/kamui/texsubs_cc018.c` |
| `sdk/kamui/fn_8c0dc058.c` | `sdk/kamui/kmiAsyncWrite.c` |
| `sdk/kamui/fn_8c0dc19c.c` | `sdk/kamui/kmResetRenderer.c` |
| `sdk/kamui/fn_8c0dc228.c` | `sdk/kamui/raVRight.c` |
| `sdk/kamui/fn_8c0df088.c` | `sdk/kamui/kmyAllocateAreaWithAddress.c` |
| `sdk/kamui/fn_8c0df0a8.c` | `sdk/kamui/kmyConvertAddress64to32.c` |
| `sdk/kamui/fn_8c0df0d4.c` | `sdk/kamui/kmySetAlphaThreshold.c` |
| `sdk/kamui/fn_8c0df1b4.c` | `sdk/kamui/kmySetPunchThroughThreshold.c` |
| `sdk/kamui/fn_8c0df1d4.c` | `sdk/kamui/kmySetStrideWidth.c` |
| `sdk/runtime/fn_8c0b7148.c` | `sdk/runtime/acosf.c` |
| `sdk/runtime/fn_8c0b7198.c` | `sdk/runtime/atan2f.c` |
| `sdk/runtime/fn_8c0b72a0.c` | `sdk/runtime/floorf.c` |
| `sdk/runtime/fn_8c0b74b4.c` | `sdk/runtime/powf.c` |
| `sdk/runtime/fn_8c0b7930.c` | `sdk/runtime/tanf.c` |
| `sdk/runtime/fn_8c0b79a8.c` | `sdk/runtime/kmSetEORCallback.c` |
| `sdk/runtime/fn_8c0b79c0.c` | `sdk/runtime/kmSetPALEXTCallback.c` |
| `sdk/runtime/fn_8c0c5374.c` | `sdk/runtime/_fmtin.c` |
| `sdk/runtime/fn_8c0c61f4.c` | `sdk/runtime/_fmtout.c` |
| `sdk/runtime/fn_8c0c6bc0.c` | `sdk/runtime/_i_acoss.c` |
| `sdk/runtime/fn_8c0c6bdc.c` | `sdk/runtime/_i_atn2s.c` |
| `sdk/runtime/fn_8c0c6c34.c` | `sdk/runtime/_i_ceils.c` |
| `sdk/runtime/fn_8c0c6c94.c` | `sdk/runtime/_i_flors.c` |
| `sdk/runtime/fn_8c0c6dfc.c` | `sdk/runtime/_in_pows.c` |
| `sdk/runtime/fn_8c0c707c.c` | `sdk/runtime/_in_tans.c` |
| `sdk/runtime/fn_8c0c7298.c` | `sdk/runtime/log10f.c` |
| `sdk/runtime/fn_8c0c72e8.c` | `sdk/runtime/strtod.c` |
| `sdk/runtime/fn_8c0c76f0.c` | `sdk/runtime/strtol.c` |
| `sdk/runtime/fn_8c0d8ea4.c` | `sdk/runtime/_a_coss.c` |
| `sdk/runtime/fn_8c0d9374.c` | `sdk/runtime/_i_log0s.c` |
| `sdk/runtime/fn_8c0d9508.c` | `sdk/runtime/_in_logs.c` |
| `sdk/runtime/fn_8c0d9634.c` | `sdk/runtime/_stf.c` |
| `sdk/runtime/fn_8c0d96c0.c` | `sdk/runtime/_strchek.c` |
| `sdk/runtime/fn_8c0d96e8.c` | `sdk/runtime/_xtostr.c` |
| `sdk/runtime/fn_8c0de9a8.c` | `sdk/runtime/_calcfpow.c` |
| `sdk/runtime/fn_8c0deb68.c` | `sdk/runtime/_calcint.c` |
| `sdk/runtime/fn_8c0dec14.c` | `sdk/runtime/_its.c` |
| `sdk/runtime/fn_8c0ded44.c` | `sdk/runtime/_xti.c` |
| `sdk/runtime/fn_8c0e0fa0.c` | `sdk/runtime/_allzero.c` |
| `sdk/runtime/fn_8c0e0fc0.c` | `sdk/runtime/_calcnpw.c` |
| `sdk/runtime/fn_8c0e1254.c` | `sdk/runtime/_log10.c` |
| `sdk/runtime/fn_8c0e15d0.c` | `sdk/runtime/_mult64.c` |
| `sdk/runtime/fn_8c0e1640.c` | `sdk/runtime/_packf.c` |
| `sdk/runtime/fn_8c0e16ac.c` | `sdk/runtime/_pow5.c` |
| `sdk/runtime/fn_8c0e16d0.c` | `sdk/runtime/_power.c` |
| `sdk/runtime/fn_8c0e187c.c` | `sdk/runtime/_setsbit.c` |
| `sdk/runtime/fn_8c0e1978.c` | `sdk/runtime/_umemcmp.c` |
| `sdk/runtime/fn_8c0e1ab4.c` | `sdk/runtime/rand.c` |
| `sdk/runtime/fn_8c0e2afc.c` | `sdk/runtime/_duchek.c` |
| `sdk/runtime/fn_8c0e2b40.c` | `sdk/runtime/_mult.c` |
| `sdk/runtime/fn_8c0e2c28.c` | `sdk/runtime/_pow10.c` |
| `sdk/runtime/fn_8c0e2cc0.c` | `sdk/runtime/_rnd.c` |
| `sdk/runtime/fn_8c0e333c.c` | `sdk/runtime/_mvsto2b.c` |
| `sdk/shinobi/fn_8c11d59c.c` | `sdk/shinobi/pdAlarm.c` |
| `sdk/shinobi/fn_8c11e0e8.c` | `sdk/shinobi/pdMouse.c` |

## Names of struct members, 2027-01-02

Struct members with the name of their offset have a better name now: 697 pairs of struct and member. The text above keeps the old names. Each file has its own copy of a struct, and all copies get the same name.

The last column of the tables gives the evidence:

* K (273): the name of the member at this offset in the headers of the Katana SDK.
* G (43): the name in the GPL or 1.17 source of the game.
* D (381): ours, from the use of the member or from a copy of the struct in another file. Not original. This includes names that join two names of a nested struct in a header.

`cls.localServer` replaces two wrong names, `online` in `ui_pause.c` and `connectPacketCount` in `cg_draw.c`: `CL_MapLoading` sets it for a local game, and a connection or a demo clears it.

These keep an offset or number name: padding, members that no file uses, members that the code only clears or only writes (such as `cg_t.f1a72c`, `KmIntState.x230` and some modem flags), and the register bits and words of the modem pump.

### Kamui2

| Struct | Old member | New member | Evidence |
|---|---|---|---|
| `KmArg` | `a0` | `nDisplayMode` | K |
| `KmArg` | `a0` | `size` | D |
| `KmArg` | `a4` | `flags` | K |
| `KmArg` | `a4` | `nPALExtMode` | K |
| `KmBG` | `x4` | `size` | D |
| `KmBG` | `x8` | `isp` | D |
| `KmConfig` | `x10` | `nStripBufferHeight` | K |
| `KmConfig` | `x14` | `nTextureMemorySize` | K |
| `KmConfig` | `x18` | `nNumOfTextureStruct` | K |
| `KmConfig` | `x1c` | `nNumOfSmallVQStruct` | K |
| `KmConfig` | `x20` | `pTextureWork` | K |
| `KmConfig` | `x24` | `desc` | D |
| `KmConfig` | `x28` | `nNumOfVertexBank` | K |
| `KmDesc` | `x0` | `pCurrentPtr` | K |
| `KmDesc` | `x10` | `pFirstPassPtr` | K |
| `KmDesc` | `x14` | `nMaxBank` | K |
| `KmDesc` | `x18` | `pPassInfo` | K |
| `KmDesc` | `x4` | `global` | D |
| `KmDesc` | `x8` | `pCurrentListState` | K |
| `KmDesc` | `xc` | `ppBuffer` | K |
| `KmDev` | `x0` | `mode` | D |
| `KmDev` | `x10` | `clip_y` | D |
| `KmDev` | `x14` | `burst` | D |
| `KmDev` | `x18` | `read_size` | D |
| `KmDev` | `x1c` | `write_stride` | D |
| `KmDev` | `x1d8` | `device_flags` | D |
| `KmDev` | `x20` | `read_ctrl` | D |
| `KmDev` | `x24` | `write_ctrl` | D |
| `KmDev` | `x4` | `format` | D |
| `KmDev` | `x8` | `set` | D |
| `KmDev` | `xc` | `clip_x` | D |
| `KmFb` | `x0` | `size` | D |
| `KmFb` | `x10` | `nStripBufferHeight` | K |
| `KmFb` | `x14` | `nTextureMemorySize` | K |
| `KmFb` | `x18` | `nNumOfTextureStruct` | K |
| `KmFb` | `x1c` | `nNumOfSmallVQStruct` | K |
| `KmFb` | `x20` | `pTextureWork` | K |
| `KmFb` | `x28` | `nNumOfVertexBank` | K |
| `KmFb` | `x2c` | `pVertexBuffer` | K |
| `KmFb` | `x30` | `nVertexBufferSize` | K |
| `KmFb` | `x34` | `nPassDepth` | K |
| `KmFb` | `x4` | `flags` | K |
| `KmFb` | `xc` | `nsurfs` | D |
| `KmFbSurf` | `x0` | `type` | D |
| `KmFbSurf` | `x10` | `height` | D |
| `KmFbSurf` | `x14` | `size` | D |
| `KmFbSurf` | `x18` | `flags` | D |
| `KmFbSurf` | `x1c` | `addr` | D |
| `KmFbSurf` | `x4` | `depth` | D |
| `KmFbSurf` | `x8` | `format` | D |
| `KmFbSurf` | `xc` | `width` | D |
| `KmGlobal` | `x0c` | `mode` | D |
| `KmGlobal` | `x10` | `dither` | D |
| `KmGlobal` | `x14` | `antialias` | D |
| `KmGlobal` | `x150` | `bank_ptr` | D |
| `KmGlobal` | `x170` | `list_base` | D |
| `KmGlobal` | `x18` | `bpp` | D |
| `KmGlobal` | `x1c` | `flags` | D |
| `KmGlobal` | `x20` | `vertical_scale_mode` | D |
| `KmGlobal` | `x24` | `vertical_filter_mode` | D |
| `KmGlobal` | `x28` | `flicker_filter` | D |
| `KmGlobal` | `x2c` | `strip_buffer` | D |
| `KmGlobal` | `x30` | `max_bank` | D |
| `KmGlobal` | `x34` | `ListType` | K |
| `KmGlobal` | `x38` | `GlobalParamSize` | K |
| `KmGlobal` | `x3c` | `VertexType` | K |
| `KmGlobal` | `x40` | `VertexBank` | K |
| `KmGlobal` | `x44` | `nCurrentPass` | K |
| `KmGlobal` | `x48` | `nMaxPass` | K |
| `KmGlobal` | `x4c` | `list_flags` | D |
| `KmGlobal` | `x670` | `bank_base` | D |
| `KmGlobal` | `x70` | `global_param` | D |
| `KmGlobal` | `x710` | `direct_list` | D |
| `KmGlobal` | `x730` | `VertexBufferSize` | D |
| `KmGlobal` | `x7d0` | `separate_passes` | D |
| `KmGlobal` | `x7d4` | `ta_pool` | D |
| `KmGlobal` | `x7d8` | `handle` | D |
| `KmGlobal` | `x7e0` | `fb_handle` | D |
| `KmGlobal` | `x7f0` | `latency_2v` | D |
| `KmGlobal` | `x7f4` | `wait_vsync_count` | D |
| `KmGlobal` | `x7f8` | `vram_size` | D |
| `KmGlobal` | `x7fc` | `texture_size` | D |
| `KmGlobal` | `x800` | `native_size` | D |
| `KmGlobal` | `x804` | `fb_size` | D |
| `KmGlobal` | `x808` | `clip_xmin` | D |
| `KmGlobal` | `x80c` | `clip_ymin` | D |
| `KmGlobal` | `x810` | `clip_xmax` | D |
| `KmGlobal` | `x814` | `clip_ymax` | D |
| `KmGlobal` | `x818` | `region_xmin` | D |
| `KmGlobal` | `x81c` | `region_ymin` | D |
| `KmGlobal` | `x820` | `region_xmax` | D |
| `KmGlobal` | `x824` | `region_ymax` | D |
| `KmGlobal` | `x828` | `region_rect` | D |
| `KmGlobal` | `x82c` | `nCurrentTimeOutCount` | D |
| `KmGlobal` | `x830` | `nRenderTimeOutCount` | D |
| `KmGlobal` | `x834` | `nOBJOverflowCount` | D |
| `KmGlobal` | `x838` | `nParamOverflowCount` | D |
| `KmGlobal` | `x83c` | `native_status` | D |
| `KmGlobal` | `x854` | `MaxVertexSize` | D |
| `KmGlobal` | `x8f4` | `nLastDMATime` | D |
| `KmGlobal` | `x914` | `nLastRenderTime` | D |
| `KmGlobal` | `x934` | `dma_start_time` | D |
| `KmGlobal` | `x938` | `render_time_index` | D |
| `KmGlobal` | `x93c` | `blanked` | D |
| `KmGlobal` | `x940` | `vblank_count` | D |
| `KmGlobal` | `x944` | `xmin` | D |
| `KmGlobal` | `x948` | `ymin` | D |
| `KmGlobal` | `x94c` | `xmax` | D |
| `KmGlobal` | `x950` | `ymax` | D |
| `KmGlobal` | `x954` | `wait_vsync` | D |
| `KmGlobal` | `x958` | `no_flip` | D |
| `KmGlobal` | `x95c` | `dwReason` | K |
| `KmGlobal` | `x960` | `align_texture_2k` | D |
| `KmGlobal` | `x964` | `nDisplayMode` | K |
| `KmGlobal` | `x968` | `nPALExtMode` | K |
| `KmGlobal` | `x96c` | `pal_ext_mode` | D |
| `KmGlobal` | `x970` | `no_vsync_wait_at_mode_change` | D |
| `KmGlobal` | `xb0` | `current_ptr` | D |
| `KmGlobal` | `xc` | `mode` | D |
| `KmIntHandler` | `x8` | `n` | D |
| `KmIntState` | `x10` | `oldmask1` | D |
| `KmIntState` | `xc` | `oldmask0` | D |
| `KmList` | `x0` | `pCurrentPtr` | K |
| `KmList` | `x18` | `pPassInfo` | K |
| `KmList` | `x8` | `pCurrentListState` | K |
| `KmList` | `xc` | `ppBuffer` | K |
| `KmPass` | `x0` | `dwRegionArrayFlag` | K |
| `KmPass` | `x10` | `index` | D |
| `KmPass` | `x14` | `callback` | D |
| `KmPass` | `x14` | `nMaxPass` | K |
| `KmPass` | `x18` | `flags` | K |
| `KmPass` | `x4` | `pVertexBuffer` | K |
| `KmPass` | `x4` | `w` | D |
| `KmPass` | `x8` | `h` | D |
| `KmPass` | `x8` | `nVertexBufferSize` | K |
| `KmPass` | `xc` | `nDirectTransferList` | K |
| `KmPass` | `xc` | `npass` | D |
| `KmPassBuf` | `x0` | `base` | D |
| `KmPassBuf` | `x10` | `ol_base` | D |
| `KmPassBuf` | `x14` | `isp_limit` | D |
| `KmPassBuf` | `x18` | `ol_limit` | D |
| `KmPassBuf` | `x1c` | `next_opb` | D |
| `KmPassBuf` | `x20` | `tile_clip` | D |
| `KmPassBuf` | `x24` | `bg_base` | D |
| `KmPassBuf` | `x4` | `size` | D |
| `KmPassBuf` | `x8` | `isp_base` | D |
| `KmPassBuf` | `xc` | `table` | D |
| `KmPassRegs` | `x0` | `id` | D |
| `KmPassRegs` | `x10` | `write_stride` | D |
| `KmPassRegs` | `x14` | `clip_x` | D |
| `KmPassRegs` | `x18` | `clip_y` | D |
| `KmPassRegs` | `x24` | `scaler` | D |
| `KmPassRegs` | `x4` | `write_ctrl` | D |
| `KmPassRegs` | `x8` | `bg_tag` | D |
| `KmPassRegs` | `xc` | `bg_depth` | D |
| `KmPool` | `x0` | `size` | D |
| `KmQue` | `res0` | `vbuf` | D |
| `KmQue` | `res1` | `nbuf` | D |
| `KmQue` | `res2` | `fb` | D |
| `KmQue` | `x18` | `last_state` | D |
| `KmQue` | `x184` | `list_mask` | D |
| `KmQue` | `x1a4` | `clip_xmin` | D |
| `KmQue` | `x1a8` | `clip_ymin` | D |
| `KmQue` | `x1ac` | `clip_xmax` | D |
| `KmQue` | `x1b0` | `clip_ymax` | D |
| `KmQue` | `x1b4` | `region` | D |
| `KmQue` | `x1c4` | `bpp` | D |
| `KmQue` | `x1c8` | `bg_changed` | D |
| `KmQue` | `x1cc` | `bg_plane` | D |
| `KmQue` | `x28` | `target_fb` | D |
| `KmQue` | `x2c` | `wait_vsync_count` | D |
| `KmQue` | `x30` | `dither` | D |
| `KmQue` | `x34` | `odd_field` | D |
| `KmQue` | `x38` | `wait_vsync` | D |
| `KmQue` | `x4` | `id` | D |
| `KmQue` | `x40` | `surface` | D |
| `KmQue` | `x44` | `list_addr` | D |
| `KmQue` | `x8` | `render_kind` | D |
| `KmQue` | `xe4` | `list_size` | D |
| `KmQueue` | `x00` | `vbuf_count` | D |
| `KmQueue` | `x04` | `nbuf_count` | D |
| `KmQueue` | `x08` | `fb_count` | D |
| `KmQueue` | `x11b0` | `latency_2v` | D |
| `KmQueue` | `x11b4` | `handle` | D |
| `KmQueue` | `x11bc` | `fb_handle` | D |
| `KmQueue` | `x11fc` | `max_pass` | D |
| `KmRect` | `x0` | `xmin` | D |
| `KmRect` | `x4` | `ymin` | D |
| `KmRect` | `x8` | `xmax` | D |
| `KmRect` | `xc` | `ymax` | D |
| `KmReg` | `x0` | `mask` | D |
| `KmReg` | `x10` | `depth` | D |
| `KmReg` | `x14` | `bg_plane` | D |
| `KmReg` | `x4` | `dirty` | D |
| `KmReg` | `x78` | `stride` | D |
| `KmReg` | `x8` | `flags` | D |
| `KmRegs` | `x18` | `depth` | D |
| `KmRes` | `x0` | `latency_2v` | D |
| `KmRes` | `x1c` | `odd_field` | D |
| `KmRes` | `x30` | `rendering` | D |
| `KmRes` | `x34` | `render_entry` | D |
| `KmRes` | `x38` | `finished_entry` | D |
| `KmRes` | `x3c` | `display_busy` | D |
| `KmRes` | `x4` | `handle` | D |
| `KmRes` | `x40` | `display_fb` | D |
| `KmRes` | `x44` | `display_entry` | D |
| `KmRes` | `x48` | `display_wait` | D |
| `KmRes` | `x4c` | `max_pass` | D |
| `KmRes` | `x50` | `next_fb` | D |
| `KmRes` | `x54` | `dma_id` | D |
| `KmRes` | `x58` | `timeout` | D |
| `KmRes` | `x5c` | `next_id` | D |
| `KmRes` | `x60` | `next_nbuf` | D |
| `KmRes` | `x64` | `ff_mode` | D |
| `KmRes` | `xc` | `fb_handle` | D |
| `KmScene` | `x00` | `size` | D |
| `KmScene` | `x04` | `flags` | K |
| `KmScene` | `x04` | `global` | D |
| `KmScene` | `x18` | `pPassInfo` | K |
| `KmScene` | `x24` | `desc` | D |
| `KmScene` | `x34` | `nPassDepth` | K |
| `KmScene` | `x44` | `nDirectTransferList` | K |
| `KmShadow` | `xb0` | `table_color` | D |
| `KmShadow` | `xb4` | `vertex_color` | D |
| `KmShadow` | `xb8` | `density` | D |
| `KmSlot` | `x18` | `base` | D |
| `KmSlot` | `x1c` | `size` | D |
| `KmSlot` | `x20` | `isp_base` | D |
| `KmSlotInfo` | `x0` | `id` | D |
| `KmSlotInfo` | `x10` | `write_stride` | D |
| `KmSlotInfo` | `x14` | `clip_x` | D |
| `KmSlotInfo` | `x18` | `clip_y` | D |
| `KmSlotInfo` | `x1c` | `antialias` | D |
| `KmSlotInfo` | `x24` | `scaler` | D |
| `KmSlotInfo` | `x28` | `y_coeff` | D |
| `KmSlotInfo` | `x4` | `write_ctrl` | D |
| `KmSlotInfo` | `x8` | `bg_tag` | D |
| `KmSlotInfo` | `xc` | `bg_depth` | D |
| `KmState` | `x14` | `async_copy` | D |
| `KmState` | `x18` | `copy_handle` | D |
| `KmStripContext` | `x0c` | `nShadowMode` | K |
| `KmSurf` | `x0` | `type` | D |
| `KmSurf` | `x04` | `depth` | D |
| `KmSurf` | `x08` | `format` | D |
| `KmSurf` | `x10` | `height` | D |
| `KmSurf` | `x14` | `size` | D |
| `KmSurf` | `x18` | `flags` | D |
| `KmSurf` | `x1c` | `addr` | D |
| `KmSurf` | `x4` | `depth` | D |
| `KmSurf` | `x8` | `format` | D |
| `KmSurf` | `xc` | `width` | D |
| `KmSurface` | `a0` | `type` | D |
| `KmSurface` | `a12` | `width` | D |
| `KmSurface` | `a16` | `height` | D |
| `KmSurface` | `a20` | `size` | D |
| `KmSurface` | `a4` | `depth` | D |
| `KmSurface` | `x04` | `depth` | D |
| `KmSurface` | `x08` | `format` | D |
| `KmSurface` | `x10` | `height` | D |
| `KmSurface` | `x1c` | `addr` | D |
| `KmTex` | `x0` | `type` | D |
| `KmTex` | `x10` | `height` | D |
| `KmTex` | `x14` | `size` | D |
| `KmTex` | `x18` | `flags` | D |
| `KmTex` | `x1c` | `addr` | D |
| `KmTex` | `x4` | `depth` | D |
| `KmTex` | `x8` | `format` | D |
| `KmTex` | `xc` | `width` | D |
| `KmTexture` | `a12` | `width` | D |
| `KmTexture` | `a16` | `height` | D |
| `KmTexture` | `a20` | `size` | D |
| `KmTexture` | `a24` | `flags` | D |
| `KmTexture` | `a4` | `depth` | D |
| `KmTexture` | `a8` | `format` | D |
| `KmVQDesc` | `xc` | `page_size` | D |
| `KmVtx` | `x08` | `pCurrentListState` | K |
| `KmVtx` | `x18` | `pPassInfo` | K |
| `KmyBlock` | `f24` | `cb` | D |
| `KmyBlock` | `f44` | `value` | D |
| `KmyDMAQueue` | `x0` | `size` | D |
| `KmyDMAQueue` | `x4` | `serial` | D |
| `KmyDev` | `f24` | `write_ctrl` | D |
| `KmyDev` | `x4` | `format` | D |
| `KmyDev` | `xb8` | `strip_buffer` | D |
| `KmyDev` | `xbc` | `strip_lines` | D |
| `KmyFb` | `f04` | `bits` | D |
| `KmyFb` | `f08` | `format` | D |
| `KmyFb` | `f0c` | `width` | D |
| `KmyFb` | `f10` | `height` | D |
| `KmyFb` | `f1c` | `addr` | D |
| `KmyFb` | `f2c` | `stride` | D |
| `KmyHandle` | `f20` | `callback` | D |
| `KmyHandle` | `x10` | `index` | D |
| `KmyHook` | `x4` | `nPALExtMode` | K |
| `KmyPending` | `aad4` | `alpha_threshold` | D |
| `KmyPending` | `reg11c` | `punch_through` | D |
| `KmyRegs` | `x0` | `id` | D |
| `KmyRegs` | `x4` | `write_ctrl` | D |
| `KmyRegs` | `x8` | `bg_tag` | D |
| `KmySub` | `a0` | `base` | D |
| `KmySub` | `a20` | `isp_limit` | D |
| `KmySub` | `a24` | `ol_limit` | D |
| `KmySub` | `a4` | `size` | D |
| `KmySub` | `a40` | `itp_current` | D |
| `KmySub` | `a44` | `opb_current` | D |
| `KmySub` | `f36` | `bg_base` | D |
| `KmySub` | `x10` | `ol_base` | D |
| `KmySub` | `x14` | `isp_limit` | D |
| `KmySub` | `x18` | `ol_limit` | D |
| `KmySub` | `x1c` | `next_opb` | D |
| `KmySub` | `x20` | `tile_clip` | D |
| `KmySub` | `x24` | `bg_base` | D |
| `KmySub` | `x8` | `isp_base` | D |
| `KmySync` | `w0` | `hblank_end` | D |
| `KmySync` | `w1` | `hblank_start` | D |
| `KmySync` | `w10` | `ntsc` | D |
| `KmySync` | `w11` | `pal` | D |
| `KmySync` | `w12` | `interlace` | D |
| `KmySync` | `w13` | `hsync_pol` | D |
| `KmySync` | `w14` | `vsync_pol` | D |
| `KmySync` | `w15` | `blank_pol` | D |
| `KmySync` | `w16` | `blank_out` | D |
| `KmySync` | `w17` | `field_source` | D |
| `KmySync` | `w18` | `drive_sync` | D |
| `KmySync` | `w19` | `csync_on_hsync` | D |
| `KmySync` | `w2` | `line_clocks` | D |
| `KmySync` | `w20` | `master_hsync` | D |
| `KmySync` | `w21` | `master_vsync` | D |
| `KmySync` | `w22` | `master_blank` | D |
| `KmySync` | `w23` | `master_csync` | D |
| `KmySync` | `w24` | `second_field` | D |
| `KmySync` | `w25` | `compare_lines` | D |
| `KmySync` | `w26` | `sync_lock` | D |
| `KmySync` | `w27` | `repeat_pixels` | D |
| `KmySync` | `w28` | `pixel_delay` | D |
| `KmySync` | `w29` | `vint_start` | D |
| `KmySync` | `w3` | `vblank_end` | D |
| `KmySync` | `w30` | `vint_end` | D |
| `KmySync` | `w4` | `vblank_start` | D |
| `KmySync` | `w5` | `lines` | D |
| `KmySync` | `w6` | `hsync_width` | D |
| `KmySync` | `w60` | `origin_y1` | D |
| `KmySync` | `w61` | `origin_y2` | D |
| `KmySync` | `w62` | `origin_x` | D |
| `KmySync` | `w7` | `vsync_width` | D |
| `KmySync` | `w8` | `broad_width` | D |
| `KmySync` | `w9` | `equalize_width` | D |
| `L38` | `x18` | `flags` | K |

### NexGen

| Struct | Old member | New member | Evidence |
|---|---|---|---|
| `DialCfg` | `f0` | `user` | D |
| `DialCfg` | `f1` | `pass` | D |
| `DialCfg` | `f10` | `email` | D |
| `DialCfg` | `f11` | `area` | D |
| `DialCfg` | `f12` | `phone` | D |
| `DialCfg` | `f13` | `birth` | D |
| `DialCfg` | `f14` | `callwait` | D |
| `DialCfg` | `f15` | `longdist` | D |
| `DialCfg` | `f16` | `outside` | D |
| `DialCfg` | `f2` | `first` | D |
| `DialCfg` | `f3` | `last` | D |
| `DialCfg` | `f4` | `addr` | D |
| `DialCfg` | `f5` | `addr2` | D |
| `DialCfg` | `f6` | `city` | D |
| `DialCfg` | `f7` | `state` | D |
| `DialCfg` | `f9` | `zip` | D |
| `EtdCfg` | `f20` | `mode` | D |
| `EtdWork` | `misc80` | `rxmissed` | D |
| `L107` | `w0` | `ti_zero1` | K |
| `L145` | `w0` | `ui_zero1` | K |
| `L83` | `w0` | `ui_zero1` | K |
| `NGarpent` | `f16` | `ae_expire` | K |
| `NGarpent` | `f20` | `ae_asked` | K |
| `NGarpent` | `f24` | `ae_holdmsg` | K |
| `NGboot` | `f12` | `ciaddr` | K |
| `NGboot` | `f16` | `yiaddr` | K |
| `NGboot` | `f20` | `siaddr` | K |
| `NGboot` | `f24` | `giaddr` | K |
| `NGbuf` | `buf_f8` | `buf_chain` | D |
| `NGbuf` | `f12` | `buf_ifnetp` | K |
| `NGbuf` | `f8` | `chain` | D |
| `NGdev` | `f100` | `dev_ibuffer_f` | K |
| `NGdev` | `f104` | `dev_obuffer_f` | K |
| `NGdev` | `f12` | `dev_flags` | K |
| `NGdev` | `f16` | `dcb_flags` | K |
| `NGdev` | `f20` | `dev_iflags` | K |
| `NGdev` | `f24` | `dcb_vmin` | K |
| `NGdev` | `f24` | `dev_oflags` | K |
| `NGdev` | `f28` | `dcb_vtimeo` | K |
| `NGdev` | `f32` | `dev_bps` | K |
| `NGdev` | `f36` | `dev_devname` | K |
| `NGdev` | `f72` | `dev_close_f` | K |
| `NGdev` | `f8` | `dev_type` | K |
| `NGdev` | `f80` | `dev_updown_f` | K |
| `NGdev` | `f84` | `dev_sbaud_f` | K |
| `NGdev` | `f88` | `dev_sdata_f` | K |
| `NGdev` | `f92` | `dev_smodem_f` | K |
| `NGdev` | `f96` | `dev_gmodem_f` | K |
| `NGdevcb` | `f16` | `dcb_flags` | K |
| `NGdevcb` | `f20` | `dcb_sleep` | K |
| `NGdevcb` | `f24` | `dcb_vmin` | K |
| `NGdevcb` | `f28` | `dcb_vtimeo` | K |
| `NGdevcb` | `f32` | `dcb_upcall_func` | K |
| `NGdevcb` | `f36` | `dcb_upcall_data` | K |
| `NGdevdesc` | `f0` | `devd_name` | K |
| `NGdevdesc` | `f16` | `devd_open_f` | K |
| `NGdevdesc` | `f20` | `devd_close_f` | K |
| `NGdevdesc` | `f24` | `devd_cntl_f` | K |
| `NGdevdesc` | `f28` | `devd_updown_f` | K |
| `NGdevdesc` | `f32` | `devd_sbaud_f` | K |
| `NGdevdesc` | `f36` | `devd_sdata_f` | K |
| `NGdevdesc` | `f4` | `devd_type` | K |
| `NGdevdesc` | `f40` | `devd_smodem_f` | K |
| `NGdevdesc` | `f44` | `devd_gmodem_f` | K |
| `NGdevdesc` | `f48` | `devd_ibuffer_f` | K |
| `NGdevdesc` | `f52` | `devd_obuffer_f` | K |
| `NGdevdesc` | `f8` | `devd_flags` | K |
| `NGdhcp` | `f24` | `dc_saddr` | K |
| `NGdhcp` | `f28` | `dc_caddr` | K |
| `NGdhcp` | `f44` | `dc_app_saddr` | K |
| `NGdhcp` | `f48` | `dc_app_T1` | K |
| `NGdhcp` | `f52` | `dc_app_T2` | K |
| `NGdhcp` | `f56` | `dc_app_lease` | K |
| `NGdhcp` | `f60` | `dc_app_cid` | K |
| `NGdhcp` | `f64` | `dc_app_cidlen` | K |
| `NGdhcp` | `f76` | `dc_optcount` | K |
| `NGdhcp` | `f80` | `dc_optflags` | K |
| `NGdhcpent` | `f12` | `dc_xid` | K |
| `NGdnscfg` | `f0` | `sc_family` | K |
| `NGdnscfg` | `f4` | `sc_type` | K |
| `NGdrv` | `f120` | `dev_ibuf_cc` | D |
| `NGdrv` | `f136` | `dev_obuf_len` | D |
| `NGdrv` | `f140` | `dev_obuf_cc` | D |
| `NGifdesc` | `f0` | `netd_name` | K |
| `NGifdesc` | `f12` | `netd_mtu` | K |
| `NGifdesc` | `f16` | `netd_bps` | K |
| `NGifdesc` | `f24` | `netd_open_f` | K |
| `NGifdesc` | `f28` | `netd_close_f` | K |
| `NGifdesc` | `f32` | `netd_output_f` | K |
| `NGifdesc` | `f36` | `netd_start_f` | K |
| `NGifdesc` | `f4` | `netd_type` | K |
| `NGifdesc` | `f40` | `netd_cntl_f` | K |
| `NGifdesc` | `f8` | `netd_flags` | K |
| `NGifnet` | `f112` | `dev_ibuf_ptr` | D |
| `NGifnet` | `f116` | `dev_ibuf_len` | D |
| `NGifnet` | `f12` | `if_flags` | K |
| `NGifnet` | `f120` | `dev_ibuf_cc` | D |
| `NGifnet` | `f124` | `dev_ibuf_ptr_r` | D |
| `NGifnet` | `f128` | `dev_ibuf_ptr_w` | D |
| `NGifnet` | `f132` | `dev_obuf_ptr` | D |
| `NGifnet` | `f136` | `dev_obuf_len` | D |
| `NGifnet` | `f140` | `dev_obuf_cc` | D |
| `NGifnet` | `f144` | `dev_obuf_ptr_r` | D |
| `NGifnet` | `f148` | `dev_obuf_ptr_w` | D |
| `NGifnet` | `f152` | `dev_ibuflo` | K |
| `NGifnet` | `f156` | `dev_ibufhi` | K |
| `NGifnet` | `f16` | `dev_cflags` | K |
| `NGifnet` | `f172` | `eif_irq` | K |
| `NGifnet` | `f176` | `eif_iobase` | K |
| `NGifnet` | `f180` | `eif_base` | K |
| `NGifnet` | `f184` | `eif_physbase` | K |
| `NGifnet` | `f20` | `dev_iflags` | K |
| `NGifnet` | `f20` | `if_dstaddr` | K |
| `NGifnet` | `f24` | `dev_oflags` | K |
| `NGifnet` | `f28` | `if_netmask` | K |
| `NGifnet` | `f32` | `dev_bps` | K |
| `NGifnet` | `f4` | `dev_name` | K |
| `NGifnet` | `f40` | `dev_devirno` | K |
| `NGifnet` | `f44` | `dev_devport` | K |
| `NGifnet` | `f48` | `dev_devbase` | K |
| `NGifnet` | `f48` | `if_drvname` | K |
| `NGifnet` | `f52` | `dev_devclk` | K |
| `NGifnet` | `f52` | `if_mtu` | K |
| `NGifnet` | `f56` | `dev_spec1` | K |
| `NGifnet` | `f56` | `if_bps` | K |
| `NGifnet` | `f60` | `dev_spec2` | K |
| `NGifnet` | `f60` | `if_outq_head` | D |
| `NGifnet` | `f64` | `if_outq_tail` | D |
| `NGifnet` | `f68` | `if_outq_count` | D |
| `NGifnet` | `f72` | `if_outq_max` | D |
| `NGifnet` | `f80` | `if_close_f` | K |
| `NGifnet` | `f84` | `if_output_f` | K |
| `NGifnet` | `f88` | `if_start_f` | K |
| `NGifnet` | `fn100` | `dev_ibuffer_f` | K |
| `NGifnet` | `fn104` | `dev_obuffer_f` | K |
| `NGifnet` | `fn80` | `dev_updown_f` | K |
| `NGifnet` | `fn84` | `dev_sbaud_f` | K |
| `NGifnet` | `fn88` | `dev_sdata_f` | K |
| `NGifnet` | `fn92` | `dev_smodem_f` | K |
| `NGifnet` | `fn96` | `dev_gmodem_f` | K |
| `NGmdmst` | `f0` | `dns_domain` | K |
| `NGmdmst` | `f24` | `dns_curserv` | K |
| `NGmdmst` | `f8` | `dns_addr2` | K |
| `NGpoe` | `f476` | `poeif_servnamereq` | K |
| `NGppp` | `f172` | `pif_options` | K |
| `NGppp` | `f188` | `pif_ona_flags` | D |
| `NGppp` | `f220` | `pif_termmax` | K |
| `NGppp` | `f224` | `pif_confmax` | K |
| `NGppp` | `f228` | `pif_failmax` | K |
| `NGppp` | `f232` | `pif_restartmax` | K |
| `NGppp` | `f240` | `pif_auth_user` | K |
| `NGppp` | `f244` | `pif_auth_secret` | K |
| `NGppp` | `f260` | `pif_chap_chperiod` | K |
| `NGppp` | `f380` | `pif_init_dns1_addr` | K |
| `NGppp` | `f384` | `pif_init_dns2_addr` | K |
| `NGppp` | `f388` | `pif_ipcp_dns1_addr` | K |
| `NGppp` | `f392` | `pif_ipcp_dns2_addr` | K |
| `NGppp` | `f416` | `pif_ipcp_vj_table` | D |
| `NGppp` | `f420` | `pif_ipcp_vj_tablemax` | D |
| `NGppp` | `f428` | `pif_cb_connect_f` | K |
| `NGppp` | `f432` | `pif_cb_disc_f` | K |
| `NGppp` | `f436` | `pif_cb_auth_f` | K |
| `NGpppdev` | `f456` | `apif_iflags` | K |
| `NGpppdev` | `f464` | `apif_icrc` | K |
| `NGpppif` | `f164` | `pif_state` | K |
| `NGpppif` | `f168` | `pif_event` | K |
| `NGpppif` | `f172` | `pif_options` | K |
| `NGpppif` | `f184` | `pif_ona_state` | D |
| `NGpppif` | `f188` | `pif_ona_flags` | D |
| `NGpppif` | `f220` | `pif_termmax` | K |
| `NGpppif` | `f224` | `pif_confmax` | K |
| `NGpppif` | `f228` | `pif_failmax` | K |
| `NGpppif` | `f232` | `pif_restartmax` | K |
| `NGpppif` | `f240` | `pif_auth_user` | K |
| `NGpppif` | `f244` | `pif_auth_secret` | K |
| `NGpppif` | `f248` | `pif_pap_reqtimeo` | K |
| `NGpppif` | `f252` | `pif_chap_chtimeo` | K |
| `NGpppif` | `f260` | `pif_chap_chperiod` | K |
| `NGpppif` | `f264` | `pif_chap_retimeo` | K |
| `NGpppif` | `f316` | `pif_lcp_wopt_flags` | D |
| `NGpppif` | `f324` | `pif_lcp_wopt_accm` | D |
| `NGpppif` | `f356` | `pif_lcp_peeropt_mru` | D |
| `NGpppif` | `f364` | `pif_init_addr` | K |
| `NGpppif` | `f368` | `pif_init_dstaddr` | K |
| `NGpppif` | `f380` | `pif_init_dns1_addr` | K |
| `NGpppif` | `f384` | `pif_init_dns2_addr` | K |
| `NGpppif` | `f396` | `pif_ipcp_wopt` | K |
| `NGpppif` | `f400` | `pif_ipcp_opt` | K |
| `NGpppif` | `f416` | `pif_ipcp_vj_table` | D |
| `NGpppif` | `f420` | `pif_ipcp_vj_tablemax` | D |
| `NGprotosw` | `f0` | `pr_next` | K |
| `NGprotosw` | `f36` | `pr_useropt_f` | K |
| `NGrand` | `f12` | `timerSelecting` | K |
| `NGrand` | `f4` | `clients` | K |
| `NGrand` | `f8` | `clientCur` | K |
| `NGrawcb` | `f100` | `so_snd_cc` | K |
| `NGrawcb` | `f104` | `so_snd_hiwat` | K |
| `NGrawcb` | `f108` | `so_snd_lowat` | K |
| `NGrawcb` | `f76` | `so_rcv_lowat` | K |
| `NGrawcb` | `f80` | `so_rcv_timeo` | K |
| `NGroute` | `f0` | `rt_ifnetp` | K |
| `NGroute` | `f12` | `rt_subnetmask` | K |
| `NGserdrv` | `f12` | `devd_init_f` | K |
| `NGserdrv` | `f8` | `devd_flags` | K |
| `NGsock` | `f100` | `so_snd_cc` | K |
| `NGsock` | `f104` | `so_snd_hiwat` | K |
| `NGsock` | `f108` | `so_snd_lowat` | K |
| `NGsock` | `f112` | `so_snd_timeo` | K |
| `NGsock` | `f116` | `so_proto` | K |
| `NGsock` | `f12` | `so_options` | K |
| `NGsock` | `f124` | `so_faddr` | K |
| `NGsock` | `f128` | `so_laddr` | K |
| `NGsock` | `f132` | `so_fport` | K |
| `NGsock` | `f134` | `so_lport` | K |
| `NGsock` | `f137` | `so_ttl` | K |
| `NGsock` | `f138` | `so_tos` | K |
| `NGsock` | `f139` | `so_mcast_ttl` | K |
| `NGsock` | `f140` | `so_mcast_ifnetp` | K |
| `NGsock` | `f144` | `so_data` | K |
| `NGsock` | `f16` | `so_state` | K |
| `NGsock` | `f28` | `so_linger` | K |
| `NGsock` | `f36` | `so_acceptq0` | K |
| `NGsock` | `f40` | `so_aq0len` | K |
| `NGsock` | `f44` | `so_acceptq` | K |
| `NGsock` | `f48` | `so_aqlen` | K |
| `NGsock` | `f52` | `so_aqmax` | K |
| `NGsock` | `f56` | `so_timeo` | K |
| `NGsock` | `f60` | `so_error` | K |
| `NGsock` | `f68` | `so_rcv_cc` | K |
| `NGsock` | `f72` | `so_rcv_hiwat` | K |
| `NGsock` | `f76` | `so_rcv_lowat` | K |
| `NGsock` | `f80` | `so_rcv_timeo` | K |
| `NGsock` | `f96` | `so_rcv_qmax` | D |
| `NGsock` | `x104` | `so_snd_hiwat` | K |
| `NGsock` | `x108` | `so_snd_lowat` | K |
| `NGsock` | `x68` | `so_rcv_cc` | K |
| `NGsock` | `x72` | `so_rcv_hiwat` | K |
| `NGsock` | `x76` | `so_rcv_lowat` | K |
| `NGsockbuf` | `f12` | `buf_ifnetp` | K |
| `NGsockbuf` | `f16` | `buf_flags` | K |
| `NGsockbuf` | `f8` | `chain` | D |
| `NGsreq` | `f36` | `sc_timeo` | K |
| `NGsreq` | `f40` | `sc_backlog` | K |
| `NGsreq` | `f44` | `sc_linger` | K |
| `NGsreq` | `f48` | `sc_rcv_buf` | K |
| `NGsreq` | `f52` | `sc_snd_buf` | K |
| `NGsreq` | `f56` | `sc_rcv_lowat` | K |
| `NGsreq` | `f60` | `sc_snd_lowat` | K |
| `NGsreq` | `f64` | `sc_rcv_timeo_ms` | K |
| `NGsreq` | `f68` | `sc_snd_timeo_ms` | K |
| `NGtcpcb` | `f124` | `tcb_rtseq` | K |
| `NGtcpcb` | `f164` | `tcb_buf_ackcc` | K |
| `NGti` | `f4` | `ti_zero2` | K |
| `NGtimers` | `f0` | `head` | D |
| `NGtimers` | `f4` | `tail` | D |
| `NGtimers` | `f8` | `count` | D |
| `NGtx` | `f20` | `noopts` | D |
| `NGtx` | `f21` | `op` | D |
| `NGudpcb` | `f100` | `so_snd_cc` | K |
| `NGudpcb` | `f112` | `so_snd_timeo` | K |
| `NGudpcb` | `f120` | `so_ipproto` | K |
| `NGudpcb` | `f44` | `so_acceptq` | K |
| `NGudpcb` | `f48` | `so_aqlen` | K |
| `NGudpcb` | `f56` | `so_timeo` | K |
| `NGudpcb` | `f68` | `so_rcv_cc` | K |
| `NGudpcb` | `f80` | `so_rcv_timeo` | K |
| `NGudpcb` | `f84` | `so_rcv_head` | D |
| `NGudpcb` | `f88` | `so_rcv_tail` | D |
| `NGudpcb` | `f92` | `so_rcv_count` | D |
| `NGudpip` | `f4` | `ui_zero2` | K |
| `NGudpout` | `f20` | `noopts` | D |

### Game code, Audio64 and modem

| Struct | Old member | New member | Evidence |
|---|---|---|---|
| `AC_SYSTEM_GLOBALS` | `unknown1b4` | `volumeConvert` | K |
| `AM_SEQUENCE` | `f0` | `voiceChannel` | K |
| `AM_SEQUENCE` | `f18` | `loop` | K |
| `AM_SEQUENCE` | `f28` | `callbackOffset` | K |
| `AM_SOUND` | `f20` | `loop` | D |
| `AM_SOUND` | `f2c` | `voiceChannel` | K |
| `AM_SOUND` | `f38` | `playing` | D |
| `AM_STREAM` | `f3cc` | `isrCounter` | K |
| `AM_STREAM` | `f3d0` | `interruptsTillEnd` | K |
| `K56Flags` | `f00` | `startedK56` | D |
| `K56Flags` | `f10` | `autoConfTaken` | D |
| `K56Flags` | `f17` | `startedV90` | D |
| `aas_world_t` | `unknown10c` | `numreachabilityareas` | G |
| `cg_t` | `f19c3c` | `timelimitWarnings` | G |
| `cg_t` | `f19c40` | `fraglimitWarnings` | G |
| `cg_t` | `f1a0b8` | `stepTime` | G |
| `cg_t` | `f1a0c0` | `duckTime` | G |
| `cg_t` | `f1a0c8` | `landTime` | G |
| `cg_t` | `f1a2b0` | `zoomTime` | G |
| `cg_t` | `f1a718` | `centerPrintLines` | D |
| `cg_t` | `f1a71c` | `centerPrintFlags` | D |
| `cg_t` | `f1a720` | `centerPrintColor` | D |
| `cg_t` | `f1a724` | `centerPrintColor2` | D |
| `cg_t` | `f1a728` | `lowAmmoWarning` | G |
| `cg_t` | `f1a734` | `crosshairClientTime` | G |
| `cg_t` | `f1a73c` | `powerupTime` | G |
| `cg_t` | `f1a740` | `attackerTime` | G |
| `cg_t` | `f1a744` | `rewardTime` | G |
| `cg_t` | `f1a75c` | `warmupStartTime` | D |
| `cg_t` | `f1a764` | `itemPickupTime` | G |
| `cg_t` | `f1a768` | `itemPickupBlendTime` | G |
| `cg_t` | `f1a76c` | `weaponSelectTime` | G |
| `cg_t` | `f1a774` | `weaponAnimationTime` | G |
| `cg_t` | `f1a778` | `damageTime` | G |
| `cg_t` | `f1a794` | `headEndTime` | G |
| `cg_t` | `f1a7a0` | `headStartTime` | G |
| `cg_t` | `f1a7a4` | `v_dmg_time` | G |
| `cgs_t` | `f0` | `loading` | D |
| `clientActive_t` | `unknown556` | `clientNum` | D |
| `clientConnection_t` | `unknown0` | `lastPacketSentTime` | G |
| `clientConnection_t` | `unknown4` | `lastPacketTime` | G |
| `clientStatic_t` | `connectPacketCount` | `localServer` | D |
| `clientStatic_t` | `f8f0` | `serverId` | G |
| `clientStatic_t` | `f9e78c` | `splitscreen` | D |
| `clientStatic_t` | `field_8` | `pausetime` | D |
| `clientStatic_t` | `field_8cc` | `demoplaying` | G |
| `clientStatic_t` | `field_98` | `framecount` | G |
| `clientStatic_t` | `field_a0` | `realtime` | G |
| `clientStatic_t` | `online` | `localServer` | D |
| `clientStatic_t` | `unknown148` | `cgameStarted` | G |
| `clientStatic_t` | `unknown2248` | `localServer` | D |
| `clientStatic_t` | `unknown2260` | `firstDemoFrameSkipped` | G |
| `clientStatic_t` | `unknown4` | `activeLocal` | D |
| `clientStatic_t` | `unknown8` | `pausetime` | D |
| `console_t` | `unknown0` | `enabled` | D |
| `field_t` | `unknown44` | `blink` | D |
| `field_t` | `unknown8` | `flags` | D |
| `gclient_t` | `unknown304` | `team` | G |
| `gclient_t` | `unknown48` | `pm_type` | G |
| `localClient_t` | `unknown0` | `localNum` | D |
| `localClient_t` | `unknown12` | `lastView` | D |
| `localClient_t` | `unknown3100` | `in_left` | G |
| `localClient_t` | `unknown3104` | `in_right` | G |
| `localClient_t` | `unknown3108` | `in_forward` | G |
| `localClient_t` | `unknown3112` | `in_back` | G |
| `localClient_t` | `unknown3116` | `in_lookup` | G |
| `localClient_t` | `unknown3120` | `in_lookdown` | G |
| `localClient_t` | `unknown3124` | `in_moveleft` | G |
| `localClient_t` | `unknown3128` | `in_moveright` | G |
| `localClient_t` | `unknown3132` | `in_strafe` | G |
| `localClient_t` | `unknown3136` | `in_speed` | G |
| `localClient_t` | `unknown3140` | `in_up` | G |
| `localClient_t` | `unknown3144` | `in_down` | G |
| `localClient_t` | `unknown3148` | `in_attack` | D |
| `localClient_t` | `unknown3152` | `in_use` | D |
| `localClient_t` | `unknown3156` | `in_gesture` | D |
| `mfield_t` | `unknown44` | `blink` | D |
| `trGlobals_t` | `unknown20` | `frameSceneNum` | G |

### Corrected older names

These 42 older member names did not agree with the SDK headers, with other copies of the struct or with the code. Some were swapped pairs.

| File | Struct | Old member | New member |
|---|---|---|---|
| `ngip_so_opt.c` | `NGsock` | `laddr` | `faddr` |
| `ngip_so_opt.c` | `NGsock` | `faddr` | `laddr` |
| `ngip_so_opt.c` | `NGsock` | `lport` | `fport` |
| `ngip_so_opt.c` | `NGsock` | `fport` | `lport` |
| `ngip_so_opt.c` | `NGsock` | `ip_tos` | `ttl` |
| `ngip_so_opt.c` | `NGsock` | `ip_ttl` | `tos` |
| `ngip_so_opt.c` | `NGsock` | `so_flags` | `so_state` |
| `ngip_if_input.c` | `NGifnet` | `if_obytes` | `if_ibytes` |
| `ngip_if_input.c` | `NGifnet` | `if_omcasts` | `if_imcasts` |
| `ngip_if_input.c` | `NGifnet` | `if_opackets` | `if_ipackets` |
| `ngip_if_input.c` | `NGifnet` | `if_odrops` | `if_iqdrops` |
| `ngip_if_cntl.c` | `NGifnet` | `if_mtu` | `if_outq_max` |
| `ngip_sb_selec.c` | `NGsock` | `so_oobmark` | `so_aqlen` |
| `ngip_sb_selec.c` | `NGsock` | `so_rcv_cnt` | `so_oobmark` |
| `ngip_sb_selec.c` | `NGsock` | `so_snd_head` | `so_snd_cc` |
| `ngip_sb_selec.c` | `NGsock` | `so_snd_tail` | `so_snd_hiwat` |
| `ngpppoe_pppoe*.c` | `NGpoe` | `svcname` | `poeif_acnamereq` |
| `ngpppoe_pppoe*.c` | `NGpoe` | `svc` | `ac` |
| `ngpppoe_pppoe*.c` | `NGpoe` | `ac` | `svc` |
| `ngpppoe_pppoe.c` | `NGtags` | `ac` | `service` |
| `ngpppoe_pppoe.c` | `NGtags` | `svc` | `ac` |
| `ngutils_dc_rel.c` | `NGudpout` | `ttl` | `op` |
| `kmyMoveParameterBoundary.c` | `KmySub` | `limit` | `ol_base` |
| `kmyMoveParameterBoundary.c` | `KmySub` | `start` | `isp_limit` |
| `kmyMoveParameterBoundary.c` | `KmySub` | `boundary` | `ol_limit` |
| `kmyMoveParameterBoundary.c` | `KmySub` | `base` | `itp_current` |
| `kmyRender.c` | `KmyContext` | `mode` | `write_ctrl` |
| `kmyFrameBuffer.c` | `KmyDev` | `direct` | `strip_buffer` |
| `kmiAsyncWrite.c` | `KmyPending` | `ycoef` | `stride` |
| `raVRight.c` | `KmyClipState` | `ymin` | `xmin` |
| `raVRight.c` | `KmyClipState` | `xmin` | `ymin` |
| `raVRight.c` | `KmyClipState` | `ymax` | `xmax` |
| `raVRight.c` | `KmyClipState` | `xmax` | `ymax` |
| `raVRight.c` | `KmyPoint` | `y` | `x` |
| `raVRight.c` | `KmyPoint` | `x` | `y` |
| `ngos_ngdclan*.c` | `NGifnet` | `ocoll` | `omcasts` |
| `ngos_init.c` | `NGifnet` | `flags` | `if_type` |
| `kmInitDevice.c` | `KmGlobal` | `mode` | `type` |
| `kmEndScene.c` | `KmGlobal` | `mode` | `type` |
| `kmRender*.c` | `KmGlobal` | `mode` | `type` |
| `raVRight.c` | `KmyPoint` | `w` | `h` |
| `raVRight.c` | `KmyPoint` | `h` | `w` |
