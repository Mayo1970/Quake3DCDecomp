"""Give the units' math to sh4zam (port/sh4zam). adapt.py calls apply() on a unit's text without comments."""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BODIES = ROOT / 'port/math'
HEADER = '#include "port_math.h"\n'

# SHC's runtime functions. Q3 calls most of them by address, because the runtime's own names are unknown.
RUNTIME = {
    'sin': 'shz_sinf', 'cos': 'shz_cosf', 'ceil': 'shz_ceilf', 'logf': 'shz_logf',
    'fn_8c0b7148': 'shz_acosf', 'fn_8c0b7198': 'shz_atan2f', 'fn_8c0b72a0': 'shz_floorf', 'fn_8c0b74b4': 'shz_powf',
    'fn_8c0b7930': 'shz_tanf'}
# The unit of vector and matrix assembly. port/math/dc/dc_math.c has its functions, but not its two copy routines.
DC_MATH = 'src/dc/dc_math.s'
INTRINSICS = re.compile(r'\b_builtin_(?:fsca|fsrra|sqrtf|fabsf|ftrv)\b')

# Each macro's parameters and new body.
MACROS = {
    'DotProduct': ('a, b', 'shz_dot6f((a)[0], (a)[1], (a)[2], (b)[0], (b)[1], (b)[2])'),
    'VectorAdd': ('a, b, o', 'PORT_STORE3(o, shz_vec3_add(PORT_VEC3(a), PORT_VEC3(b)))'),
    'VectorSubtract': ('a, b, o', 'PORT_STORE3(o, shz_vec3_sub(PORT_VEC3(a), PORT_VEC3(b)))'),
    # Q3 has these two in braces, and some calls have no semicolon.
    'VectorScale': ('v, s, o', '{PORT_STORE3(o, shz_vec3_scale(PORT_VEC3(v), s));}'),
    'VectorMA': ('v, s, b, o', '{PORT_STORE3(o, shz_vec3_add(PORT_VEC3(v), shz_vec3_scale(PORT_VEC3(b), s)));}'),
    'VectorNegate': ('a, o', 'PORT_STORE3(o, shz_vec3_neg(PORT_VEC3(a)))'),
    'VectorInverse': ('v', 'PORT_STORE3(v, shz_vec3_neg(PORT_VEC3(v)))'),
    'LERP': ('a, b, w', 'shz_lerpf(a, b, w)'),
    'SQRT': ('x', 'shz_sqrtf_fsrra(x)'),
    # shz_invf of a constant is a constant, so the division is gone.
    'random': ('', '(rand() * shz_invf(32767.0f))')}

# Divisions by a variable, as in adapt.EDITS. The _fsrra forms are for divisors that are never negative.
# docs/port.md lists the divisions that stay, because the code cuts their exact result to an integer.
INVERSE_FRAMETIME = ('1/frametime', 'shz_invf_fsrra(frametime)')
EDITS = {
    # fn_8c0c7298 is log10.
    'src/sdk/audio64/ac.c': [
        ('fn_8c0c7298(r) / fn_8c0c7298(2.0f)', 'shz_log2f(r)'),
        ('fn_8c0b74b4(2.0f, ', 'shz_pow2f(', 3)],
    'src/qcommon/q_math.c': [
        ('(fn_8c0b7198(value1[1], value1[0]) * 180 / M_PI)', 'fn_8c0b7198(value1[1], value1[0]) * (float)(180 / M_PI)'),
        ('(fn_8c0b7198(value1[2], forward) * 180 / M_PI)', 'fn_8c0b7198(value1[2], forward) * (float)(180 / M_PI)'),
        ('from + frac * (to - from)', 'shz_lerpf(from, to, frac)')],
    'src/renderer/tr_surface.c': [
        ('''tess.xyz[ndx][0] = origin[0] + left[0] + up[0];
    tess.xyz[ndx][1] = origin[1] + left[1] + up[1];
    tess.xyz[ndx][2] = origin[2] + left[2] + up[2];

    tess.xyz[ndx + 1][0] = origin[0] - left[0] + up[0];
    tess.xyz[ndx + 1][1] = origin[1] - left[1] + up[1];
    tess.xyz[ndx + 1][2] = origin[2] - left[2] + up[2];

    tess.xyz[ndx + 2][0] = origin[0] - left[0] - up[0];
    tess.xyz[ndx + 2][1] = origin[1] - left[1] - up[1];
    tess.xyz[ndx + 2][2] = origin[2] - left[2] - up[2];

    tess.xyz[ndx + 3][0] = origin[0] + left[0] - up[0];
    tess.xyz[ndx + 3][1] = origin[1] + left[1] - up[1];
    tess.xyz[ndx + 3][2] = origin[2] + left[2] - up[2];''',
         '''{ const shz_vec3_t o = PORT_VEC3(origin), l = PORT_VEC3(left), u = PORT_VEC3(up);
    const shz_vec3_t sum = shz_vec3_add(l, u), difference = shz_vec3_sub(l, u);
    PORT_STORE3(tess.xyz[ndx], shz_vec3_add(o, sum));
    PORT_STORE3(tess.xyz[ndx + 1], shz_vec3_sub(o, difference));
    PORT_STORE3(tess.xyz[ndx + 2], shz_vec3_sub(o, sum));
    PORT_STORE3(tess.xyz[ndx + 3], shz_vec3_add(o, difference)); }'''),
        ('''v[0] = (right[0] * c + up[0] * s) * spanWidth * scale;
        v[1] = (right[1] * c + up[1] * s) * spanWidth * scale;
        v[2] = (right[2] * c + up[2] * s) * spanWidth * scale;''',
         '''PORT_STORE3(v, shz_vec3_scale(shz_vec3_add(shz_vec3_scale(PORT_VEC3(right), c),
                                                   shz_vec3_scale(PORT_VEC3(up), s)), spanWidth * scale));''')],
    'src/renderer/tr_shade_calc.c': [
        ('1.0f / EvalWaveForm(wf)', 'shz_invf(EvalWaveForm(wf))'),
        ('''xyz[0] += normal[0] * scale;
        xyz[1] += normal[1] * scale;
        xyz[2] += normal[2] * scale;''', 'VectorMA(xyz, scale, normal, xyz);'),
        ('''mid[0] = 0.25f * (xyz[0] + xyz[4] + xyz[8] + xyz[12]);
        mid[1] = 0.25f * (xyz[1] + xyz[5] + xyz[9] + xyz[13]);
        mid[2] = 0.25f * (xyz[2] + xyz[6] + xyz[10] + xyz[14]);''',
         '''PORT_STORE3(mid, shz_vec3_scale(shz_vec3_add(shz_vec3_add(PORT_VEC3(xyz), PORT_VEC3(xyz + 4)),
                                                     shz_vec3_add(PORT_VEC3(xyz + 8), PORT_VEC3(xyz + 12))),
                                         0.25f));'''),
        ('''mid[j][0] = 0.5f * (v1[0] + v2[0]);
            mid[j][1] = 0.5f * (v1[1] + v2[1]);
            mid[j][2] = 0.5f * (v1[2] + v2[2]);''',
         'PORT_STORE3(mid[j], shz_vec3_scale(shz_vec3_add(PORT_VEC3(v1), PORT_VEC3(v2)), 0.5f));')],
    'src/renderer/tr_main.c': [
        ('2 * zNear / width', 'shz_divf(2 * zNear, width)'),
        ('(xmax + xmin) / width', 'shz_divf(xmax + xmin, width)'),
        ('2 * zNear / height', 'shz_divf(2 * zNear, height)'),
        ('(ymax + ymin) / height', 'shz_divf(ymax + ymin, height)'),
        ('-(zFar + zNear) / depth', 'shz_divf(-(zFar + zNear), depth)'),
        ('-2 * zFar * zNear / depth', 'shz_divf(-2 * zFar * zNear, depth)')],
    'src/botlib/aas_move.c': [
        ('''start[0] += forward[0] * rocketoffset[0] + right[0] * rocketoffset[1];
    start[1] += forward[1] * rocketoffset[0] + right[1] * rocketoffset[1];
    start[2] += forward[2] * rocketoffset[0] + right[2] * rocketoffset[1] + rocketoffset[2];''',
         '''VectorMA(start, rocketoffset[0], forward, start);
    VectorMA(start, rocketoffset[1], right, start);
    start[2] += rocketoffset[2];'''),
        (*INVERSE_FRAMETIME, 11),
        ('1600.0 * (float)knockback / mass', 'shz_divf_fsrra(1600.0f * (float)knockback, mass)'),
        ('newspeed /= speed;', 'newspeed *= shz_invf_fsrra(speed);'),
        ('(zvel / phys_gravity) * (zvel / phys_gravity)',
         'shz_divf(zvel, phys_gravity) * shz_divf(zvel, phys_gravity)'),
        ('height2fall / (0.5 * phys_gravity)', 'shz_divf(height2fall, 0.5f * phys_gravity)'),
        ('_builtin_sqrtf(dir[0] * dir[0] + dir[1] * dir[1]) / (t + zvel / phys_gravity)',
         'shz_divf(_builtin_sqrtf(dir[0] * dir[0] + dir[1] * dir[1]), t + shz_divf(zvel, phys_gravity))'),
        ('plane->normal[0] * origin[0] + plane->normal[1] * origin[1] + plane->normal[2] * origin[2]',
         'DotProduct(plane->normal, origin)'),
        ('plane->normal[0] * up[0] + plane->normal[1] * up[1] + plane->normal[2] * up[2]',
         'DotProduct(plane->normal, up)')],
    'src/botlib/aas_sample.c': [
        ('VectorLength(v2) / VectorNormalize(v1)', 'VectorLength(v2) * shz_invf_fsrra(VectorNormalize(v1))', 2),
        ('VectorLength(v2) / VectorLength(v1)', 'VectorLength(v2) * shz_invf_fsrra(VectorLength(v1))'),
        ('(front + 0.125f) / (front - back)', 'shz_divf(front + 0.125f, front - back)'),
        ('(front - 0.125f) / (front - back)', 'shz_divf(front - 0.125f, front - back)'),
        ('(front) / (front - back)', 'shz_divf(front, front - back)', 2)],
    'src/botlib/ai_char.c': [
        ('(float)(desiredskill - 1) / (ch2->skill - ch1->skill)',
         'shz_divf((float)(desiredskill - 1), ch2->skill - ch1->skill)')],
    'src/botlib/ai_goal.c': [
        ('weight /= (float)t * TRAVELTIME_SCALE;', 'weight *= shz_invf_fsrra((float)t * TRAVELTIME_SCALE);', 2)],
    'src/botlib/ai_move.c': [
        ('(goal[2] - org[2]) / vel[2]', 'shz_divf(goal[2] - org[2], vel[2])')],
    'src/cgame/cg_draw.c': [
        ('(g_client->time - g_client->headStartTime) / (float)(g_client->headEndTime - g_client->headStartTime)',
         'shz_divf(g_client->time - g_client->headStartTime, g_client->headEndTime - g_client->headStartTime)')],
    'src/cgame/cg_effects.c': [
        ('1.0 / (le->endTime - le->startTime)', 'shz_invf(le->endTime - le->startTime)', 3)],
    'src/cgame/cg_ents.c': [
        ('''cent->lerpOrigin[0] -=
            wi->weaponMidpoint[0] * ent.axis[0][0] +
            wi->weaponMidpoint[1] * ent.axis[1][0] +
            wi->weaponMidpoint[2] * ent.axis[2][0];
        cent->lerpOrigin[1] -=
            wi->weaponMidpoint[0] * ent.axis[0][1] +
            wi->weaponMidpoint[1] * ent.axis[1][1] +
            wi->weaponMidpoint[2] * ent.axis[2][1];
        cent->lerpOrigin[2] -=
            wi->weaponMidpoint[0] * ent.axis[0][2] +
            wi->weaponMidpoint[1] * ent.axis[1][2] +
            wi->weaponMidpoint[2] * ent.axis[2][2];''',
         '''PORT_STORE3(cent->lerpOrigin, shz_vec3_sub(PORT_VEC3(cent->lerpOrigin),
                                                    PORT_AXES(wi->weaponMidpoint, ent.axis)));'''),
        ('(float)(g_client->time - g_client->snap->serverTime) / delta',
         'shz_divf(g_client->time - g_client->snap->serverTime, delta)')],
    'src/cgame/cg_localents.c': [
        ('(float)(g_client->time - ex->startTime) / (ex->endTime - ex->startTime)',
         'shz_divf(g_client->time - ex->startTime, ex->endTime - ex->startTime)'),
        ('(le->endTime - g_client->time) / (float)(le->endTime - le->startTime)',
         'shz_divf(le->endTime - g_client->time, le->endTime - le->startTime)'),
        ('(float)(g_client->time - le->startTime) / (le->endTime - le->startTime)',
         'shz_divf(g_client->time - le->startTime, le->endTime - le->startTime)')],
    'src/cgame/cg_marks.c': [
        ('0.5 * 1.0 / radius', 'shz_divf_fsrra(0.5f, radius)')],
    'src/cgame/cg_playerstate.c': [
        ('40.0f / health', 'shz_divf_fsrra(40.0f, health)'),
        ('''front = dir[0] * g_client->viewaxis[0][0] + dir[1] * g_client->viewaxis[0][1]'''
         ''' + dir[2] * g_client->viewaxis[0][2];
        left = dir[0] * g_client->viewaxis[1][0] + dir[1] * g_client->viewaxis[1][1]'''
         ''' + dir[2] * g_client->viewaxis[1][2];
        up = dir[0] * g_client->viewaxis[2][0] + dir[1] * g_client->viewaxis[2][1]'''
         ''' + dir[2] * g_client->viewaxis[2][2];''',
         '''{ const shz_vec3_t d = shz_vec3_dot3(PORT_VEC3(dir), PORT_VEC3(g_client->viewaxis[0]),
            PORT_VEC3(g_client->viewaxis[1]), PORT_VEC3(g_client->viewaxis[2]));
        front = d.x; left = d.y; up = d.z; }'''),
        ('-left / front', 'shz_divf_fsrra(-left, front)'),
        ('up / dist', 'shz_divf_fsrra(up, dist)')],
    'src/cgame/cg_players.c': [
        ('(float)(g_client->time - lf->oldFrameTime) / (lf->frameTime - lf->oldFrameTime)',
         'shz_divf(g_client->time - lf->oldFrameTime, lf->frameTime - lf->oldFrameTime)')],
    'src/cgame/cg_predict.c': [
        ('(g_8c228d30->value - t) / g_8c228d30->value', 'shz_divf(g_8c228d30->value - t, g_8c228d30->value)')],
    'src/cgame/cg_view.c': [
        ('g_client->refdef.width * c / s', 'shz_divf(g_client->refdef.width * c, s)'),
        ('(float)t / maxTime', 'shz_divf((float)t, maxTime)'),
        ('(g_8c228d30->value - t) / g_8c228d30->value', 'shz_divf(g_8c228d30->value - t, g_8c228d30->value)')],
    'src/cgame/cg_weapons.c': [
        ('''xoffset[0] = offset[0] * v[0][0] + offset[1] * v[1][0] + offset[2] * v[2][0];
    xoffset[1] = offset[0] * v[0][1] + offset[1] * v[1][1] + offset[2] * v[2][1];
    xoffset[2] = offset[0] * v[0][2] + offset[1] * v[1][2] + offset[2] * v[2][2];''',
         'PORT_STORE3(xoffset, PORT_AXES(offset, v));', 2),
        ('''xvelocity[0] = velocity[0] * v[0][0] + velocity[1] * v[1][0] + velocity[2] * v[2][0];
    xvelocity[1] = velocity[0] * v[0][1] + velocity[1] * v[1][1] + velocity[2] * v[2][1];
    xvelocity[2] = velocity[0] * v[0][2] + velocity[1] * v[1][2] + velocity[2] * v[2][2];''',
         'PORT_STORE3(xvelocity, PORT_AXES(velocity, v));', 2),
        ('1.0f / (le->endTime - le->startTime)', 'shz_invf(le->endTime - le->startTime)', 2)],
    'src/client/snd_dma.c': [
        ('''source_vec[0] = origin[0] - listener_origin[0];
    source_vec[1] = origin[1] - listener_origin[1];
    source_vec[2] = origin[2] - listener_origin[2];''',
         'PORT_STORE3(source_vec, shz_vec3_sub(PORT_VEC3(origin), PORT_VEC3(listener_origin)));'),
        ('''source_vec[0] * listener_right[0] + source_vec[1] * listener_right[1] +
           source_vec[2] * listener_right[2]''',
         'shz_vec3_dot(PORT_VEC3(source_vec), PORT_VEC3(listener_right))')],
    'src/dc/dc_audio.c': [
        ('15 / _builtin_fsrra(volume)', '15 * shz_sqrtf_fsrra(volume)')],
    'src/dc/dc_gl.c': [
        # Of the two matrix products, one is in a function of port/math/dc/dc_gl.c.
        ('''fn_8c055a2c(g_8c312c00[0][g_8c301494[0]].m);
            fn_8c055a6e(g_8c312c00[1][g_8c301494[1]].m);''',
         '''shz_xmtrx_load_4x4((shz_mat4x4_t *)g_8c312c00[0][g_8c301494[0]].m);
            shz_xmtrx_apply_reverse_4x4((shz_mat4x4_t *)g_8c312c00[1][g_8c301494[1]].m);''', 2),
        ('oow = 1.0f / v->w;', 'oow = shz_invf_fsrra(v->w);', 3)],
    'src/dc/dc_strip.c': [
        ('(va->w + va->z) / (va->w + va->z - vb->w - vb->z)',
         'shz_divf(va->w + va->z, va->w + va->z - vb->w - vb->z)'),
        ('1.0f / (va->w + frac * (vb->w - va->w))', 'shz_invf_fsrra(shz_lerpf(va->w, vb->w, frac))'),
        ('(va->x + frac * (vb->x - va->x))', 'shz_lerpf(va->x, vb->x, frac)'),
        ('(va->y + frac * (vb->y - va->y))', 'shz_lerpf(va->y, vb->y, frac)'),
        ('va->vert.u + frac * (vb->vert.u - va->vert.u)', 'shz_lerpf(va->vert.u, vb->vert.u, frac)'),
        ('va->vert.v + frac * (vb->vert.v - va->vert.v)', 'shz_lerpf(va->vert.v, vb->vert.v, frac)')],
    'src/game/ai_dmq3.c': [
        ('''start[0] += forward[0] * wi.offset[0] + right[0] * wi.offset[1];
	start[1] += forward[1] * wi.offset[0] + right[1] * wi.offset[1];
	start[2] += forward[2] * wi.offset[0] + right[2] * wi.offset[1] + wi.offset[2];''',
         '''VectorMA(start, wi.offset[0], forward, start);
	VectorMA(start, wi.offset[1], right, start);
	start[2] += wi.offset[2];'''),
        ('vis = 1 / ((fogdist * fogdist * 0.001) < 1 ? 1 : (fogdist * fogdist * 0.001));',
         'vis = shz_invf_fsrra(shz_fmaxf(fogdist * fogdist * 0.001f, 1.0f));'),
        ('f = 1 / entinfo.update_time;', 'f = shz_invf(entinfo.update_time);', 2),
        ('dist * 10 / wi.speed', 'shz_divf(dist * 10, wi.speed)'),
        ('VectorNormalize(dir) / entinfo.update_time', 'shz_divf(VectorNormalize(dir), entinfo.update_time)'),
        ('(dist / wi.speed) * speed', 'shz_divf(dist, wi.speed) * speed')],
    'src/game/bg_misc.c': [
        ('( atTime - tr->trTime ) / (float) tr->trDuration', 'shz_divf(atTime - tr->trTime, tr->trDuration)', 2)],
    'src/game/bg_pmove.c': [
        ('backoff /= overbounce;', 'backoff *= shz_invf_fsrra(overbounce);'),
        ('newspeed /= speed;', 'newspeed *= shz_invf_fsrra(speed);', 2),
        ('(float)pm->ps->speed * max / ( 127.0 * total )',
         'shz_divf_fsrra((float)pm->ps->speed * max, 127.0f * total)'),
        ('(-b - sqrt( den ) ) / ( 2 * a )', 'shz_divf(-b - sqrt( den ), 2 * a)')],
    'src/game/g_combat.c': [
        ('g_8c31697c->value * (float)knockback / mass',
         'shz_divf_fsrra(g_8c31697c->value * (float)knockback, mass)'),
        ('dist / radius', 'shz_divf_fsrra(dist, radius)')],
    'src/game/g_mover.c': [
        ('abs_movedir[0] * size[0] + abs_movedir[1] * size[1] + abs_movedir[2] * size[2]',
         'DotProduct(abs_movedir, size)'),
        ('1000.0 / ent->s.pos.trDuration', 'shz_divf(1000.0f, ent->s.pos.trDuration)', 2)],
    'src/game/g_trigger.c': [
        ('height / (.5 * gravity)', 'shz_divf(height, .5f * gravity)'),
        ('dist / time', 'shz_divf_fsrra(dist, time)')],
    'src/qcommon/cm_patch.c': [
        ('d1 / ( d1 - d2 )', 'shz_divf(d1, d1 - d2)'),
        ('( d1 - SURFACE_CLIP_EPSILON ) / ( d1 - d2 )', 'shz_divf(d1 - SURFACE_CLIP_EPSILON, d1 - d2)'),
        ('(d1-SURFACE_CLIP_EPSILON) / (d1-d2)', 'shz_divf_fsrra(d1-SURFACE_CLIP_EPSILON, d1-d2)'),
        ('(d1+SURFACE_CLIP_EPSILON) / (d1-d2)', 'shz_divf(d1+SURFACE_CLIP_EPSILON, d1-d2)')],
    'src/qcommon/cm_polylib.c': [
        ('1.0/w->numpoints', 'shz_invf_fsrra(w->numpoints)'),
        ('dists[i] / (dists[i]-dists[i+1])', 'shz_divf(dists[i], dists[i]-dists[i+1])', 2)],
    'src/qcommon/cm_trace.c': [
        ('(d1-SURFACE_CLIP_EPSILON) / (d1-d2)', 'shz_divf_fsrra(d1-SURFACE_CLIP_EPSILON, d1-d2)'),
        ('(d1+SURFACE_CLIP_EPSILON) / (d1-d2)', 'shz_divf(d1+SURFACE_CLIP_EPSILON, d1-d2)'),
        ('1.0/(t1-t2)', 'shz_invf(t1-t2)', 2)],
    'src/renderer/tr_bsp.c': [
        ('1.0f / (d * 8)', 'shz_invf(d * 8)')],
    'src/renderer/tr_curve.c': [
        ('''out->xyz[0] = 0.5f * (a->xyz[0] + b->xyz[0]);
    out->xyz[1] = 0.5f * (a->xyz[1] + b->xyz[1]);
    out->xyz[2] = 0.5f * (a->xyz[2] + b->xyz[2]);''',
         'PORT_STORE3(out->xyz, shz_vec3_scale(shz_vec3_add(PORT_VEC3(a->xyz), PORT_VEC3(b->xyz)), 0.5f));'),
        ('1.0f / maxLen', 'shz_invf_fsrra(maxLen)', 3)],
    'src/renderer/tr_image.c': [
        ('4000 / d;', 'shz_divf_fsrra(4000.0f, d);')],
    'src/renderer/tr_light.c': [
        ('''ent->ambientLight[0] += factor * data[0];
        ent->ambientLight[1] += factor * data[1];
        ent->ambientLight[2] += factor * data[2];

        ent->directedLight[0] += factor * data[3];
        ent->directedLight[1] += factor * data[4];
        ent->directedLight[2] += factor * data[5];''',
         '''VectorMA(ent->ambientLight, factor, data, ent->ambientLight);
        VectorMA(ent->directedLight, factor, data + 3, ent->directedLight);'''),
        # As in port/math/renderer/tr_surface.c.
        ('''lat *= (FUNCTABLE_SIZE / 256);
        lng *= (FUNCTABLE_SIZE / 256);

        normal[0] = tr.sinTable[(lat + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK] * tr.sinTable[lng];
        normal[1] = tr.sinTable[lat] * tr.sinTable[lng];
        normal[2] = tr.sinTable[(lng + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK];''',
         '''{ const shz_sincos_t a = shz_sincosu16(lat * 1025 >> 2), b = shz_sincosu16(lng * 1025 >> 2);
        normal[0] = a.cos * b.sin; normal[1] = a.sin * b.sin; normal[2] = b.cos; }'''),
        ('1.0f / totalFactor', 'shz_invf_fsrra(totalFactor)'),
        ('power / (d * d)', 'power * shz_invf_fsrra(d * d)'),
        ('''dl->transformed[0] = DotProduct(temp, or->axis[0]);
        dl->transformed[1] = DotProduct(temp, or->axis[1]);
        dl->transformed[2] = DotProduct(temp, or->axis[2]);''',
         '''PORT_STORE3(dl->transformed, shz_vec3_dot3(PORT_VEC3(temp), PORT_VEC3(or->axis[0]),
                                                   PORT_VEC3(or->axis[1]), PORT_VEC3(or->axis[2])));'''),
        ('''ent->lightDir[0] = DotProduct(lightDir, ent->e.axis[0]);
    ent->lightDir[1] = DotProduct(lightDir, ent->e.axis[1]);
    ent->lightDir[2] = DotProduct(lightDir, ent->e.axis[2]);''',
         '''PORT_STORE3(ent->lightDir, shz_vec3_dot3(PORT_VEC3(lightDir), PORT_VEC3(ent->e.axis[0]),
                                             PORT_VEC3(ent->e.axis[1]), PORT_VEC3(ent->e.axis[2])));''')],
    'src/renderer/tr_marks.c': [
        ('dists[i] / d;', 'shz_divf(dists[i], d);'),
        ('p1[j] + dot * (p2[j] - p1[j])', 'shz_lerpf(p1[j], p2[j], dot)')],
    'src/renderer/tr_shade.c': [
        ('1.0f / radius', 'shz_invf_fsrra(radius)'),
        ('len /= tess.shader->portalRange;', 'len = shz_divf(len, tess.shader->portalRange);')],
    'src/renderer/tr_shader.c': [
        ('1.0f / atof(token)', 'shz_invf(atof(token))')],
    'src/renderer/tr_sky.c': [
        ('-vecs[-j - 1] / dv', 'shz_divf_fsrra(-vecs[-j - 1], dv)', 2),
        ('vecs[j - 1] / dv', 'shz_divf_fsrra(vecs[j - 1], dv)', 2),
        ('dists[i] / (dists[i] - dists[i + 1])', 'shz_divf(dists[i], dists[i] - dists[i + 1])'),
        ('v[j] + d * (v[j + 3] - v[j])', 'shz_lerpf(v[j], v[j + 3], d)'),
        ('(1.0f / (2 * DotProduct(skyVec, skyVec)))', 'shz_invf_fsrra(2 * DotProduct(skyVec, skyVec))')],
    'src/ui/ui_alert.c': [
        ('(float)(w - 25) / w', 'shz_divf_fsrra((float)(w - 25), w)'),
        ('25.0f / h', 'shz_divf_fsrra(25.0f, h)')],
    'src/ui/ui_arenaopts.c': [
        ('(float)(o->data->cur - o->data->min) / (float)(o->data->max - o->data->min)',
         'shz_divf(o->data->cur - o->data->min, o->data->max - o->data->min)')],
    'src/ui/ui_controls.c': [
        ('(CV(&items[n])->value - CV(&items[n])->min) / (CV(&items[n])->max - CV(&items[n])->min)',
         'shz_divf(CV(&items[n])->value - CV(&items[n])->min, CV(&items[n])->max - CV(&items[n])->min)')],
    'src/ui/ui_font.c': [
        ('(float)(g_8c525cb4 - x1) / (float)(x2 - x1 + 1)', 'shz_divf(g_8c525cb4 - x1, x2 - x1 + 1)'),
        ('(float)(g_8c525cbc - x1) / (float)(x2 - x1 + 1)', 'shz_divf(g_8c525cbc - x1, x2 - x1 + 1)'),
        ('(float)(g_8c525cb8 - y1) / (float)(y2 - y1 + 1)', 'shz_divf(g_8c525cb8 - y1, y2 - y1 + 1)'),
        ('(float)(g_8c525cc0 - y1) / (float)(y2 - y1 + 1)', 'shz_divf(g_8c525cc0 - y1, y2 - y1 + 1)')],
    'src/ui/ui_players.c': [
        ('(float)(g_8c5259f0 - lf->oldFrameTime) / (lf->frameTime - lf->oldFrameTime)',
         'shz_divf(g_8c5259f0 - lf->oldFrameTime, lf->frameTime - lf->oldFrameTime)')],
    'src/ui/ui_setup.c': [
        ('1.0f / z', 'shz_invf(z)')],
    'src/ui/ui_sound.c': [
        ('s->curvalue / s->maxvalue', 'shz_divf(s->curvalue, s->maxvalue)')],
    'src/ui/ui_vmu.c': [
        ('(float)info->done / info->total', 'shz_divf(info->done, info->total)')]}


def without_math(text):
    """dc_math.s from its first copy routine on, with only the symbols it still defines."""
    kept = text[text.index('\n_fn_8c055d78:'):]
    exported = [n for n in re.findall(r'(?m)^\s+\.global (\w+)', text) if f'\n{n}:' in kept]
    if exported != ['_fn_8c055d78', '_fn_8c055dd0'] or 'xmtrx' in kept:
        raise ValueError(f'{DC_MATH}: expected only the two copy routines')
    return '.text\n' + ''.join(f'.global {n}\n' for n in exported) + '.p2align 2\n' + kept


def function(text, name, where):
    """The start and end of a function's definition."""
    found = [m for m in re.finditer(rf'(?m)^[A-Za-z_][\w \t*]*\b{name}\s*\([^;{{}}]*\)\s*\{{', text)]
    if len(found) != 1:
        raise ValueError(f'{where}: {len(found)} definitions of {name}, expected 1')
    end = text.index('\n}', found[0].start()) + 2
    return found[0].start(), end


def bodies(path):
    """The functions of port/math/ that replace functions of this unit, as {name: (line, text)}."""
    source = BODIES / Path(path).relative_to('src')
    if not source.is_file():
        return {}
    text = source.read_text(encoding='latin-1')
    found = {}
    for match in re.finditer(r'(?m)^[A-Za-z_][\w \t*]*?\b(\w+)\([^;{}]*\)\s*\{', text):
        start = match.start()
        found[match[1]] = (text.count('\n', 0, start) + 1, text[start:text.index('\n}', start) + 2])
    if not found:
        raise ValueError(f'{source}: no functions')
    return found


def apply(path, text):
    """Returns the unit's new text, or the same text when it has no float math."""
    if path.startswith('src/sdk/runtime/'):
        return HEADER + text if INTRINSICS.search(text) else text
    before = text
    for old, new, *count in EDITS.get(path, ()):
        # Any space matches any other, because some edits are for the same lines at two depths.
        pattern = r'\s+'.join(map(re.escape, old.split()))
        text, found = re.subn(pattern, lambda _: new, text)
        if found != (count or [1])[0]:
            raise ValueError(f'{path}: {found} matches for {old[:60]!r}, expected {(count or [1])[0]}')
    for name, (line, body) in bodies(path).items():
        start, end = function(text, name, path)
        after = text.count('\n', 0, end) + 1
        # The unit's own line numbers: edits above keep their line breaks, except the few that join lines.
        text = f'{text[:start]}\n#line {line} "port/math/{Path(path).relative_to("src").as_posix()}"\n{body}' \
               f'\n#line {after} "{path}"\n{text[end:].lstrip(chr(10))}'
    for name, new in RUNTIME.items():
        # A unit can also use such a name for a variable, so only those that declare the function change.
        text, count = re.subn(rf'(?m)^(?:extern )?(?:float|double) {name}\([^;{{}}]*\);', '', text)
        if count:
            text = re.sub(rf'\b{name}\b(?=\s*(?:\(|$))', new, text, flags=re.M)
    for name, (parameters, body) in MACROS.items():
        text = re.sub(rf'(?m)^#define {name}\([^)]*\)[^\n]*', lambda _: f'#define {name}({parameters}) {body}', text)
    if text == before and not INTRINSICS.search(text):
        return text
    return HEADER + text
