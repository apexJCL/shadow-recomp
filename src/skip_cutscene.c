/*
 * skip_cutscene.c - the "Skip cutscene" mod (skip_cutscene.h; openspec
 * change shadow-skip-cutscene).
 *
 * The game already skips a scene on Start, but only one the save has seen
 * (notes in the change's design.md, addresses from default.xbe):
 *
 * - In-engine events. The event player's update (sub_00228740, this = the
 *   player at [0x541F20]) sets the skip request byte player+0x34 when the
 *   fade manager is idle ([[0x5399B4]+0x14] == 0), the pad edge word
 *   [0x535698] has Start (0x400), the manager's firstTime byte [0x541F28]
 *   is 0 and the story's "may skip here" byte [0x54DE01] is set. With the
 *   request and the player running (+0x28 == 5) it stops the voices, fades
 *   out and hands over to the next scene itself.
 * - Movies (CRI Sofdec). The movie task's update (sub_00171770) kills the
 *   Sofdec player with `or byte [[0x541808]+0xC], 1` on a Start edge, but
 *   only when its own "first time" field (+0x18) is 0.
 *
 * The mod widens both gates and nothing else: it clears [0x541F28] while an
 * event runs, so the game's own skip path takes Start, and on a Start edge
 * (or the rebound control's) during a movie it raises the same kill request
 * the movie task would. The seen bits in the save (0x546ED4..) are never
 * written: the game sets a scene's bit when the scene starts, so a skipped
 * scene leaves the same save as a watched one. The 0x54DE01 gate stays: the
 * story clears it where an event must not be cut short.
 *
 * The control is a BUTTON, not an ACTION: its default is the game's own
 * Start, which an action may not take (the pad map gives it to the game).
 * The mod watches port 0 (mod API v11) to read it, and the title keeps its
 * pad. On an older runtime only Start skips.
 */
#include <stddef.h>
#include <stdint.h>
#include "skip_cutscene.h"
#include "recomp_env.h"

#if defined(RECOMP_ENV_HAVE_ENHANCE_KEYS) && defined(__has_include)
#  if __has_include("mod.h")
#    include "mod.h"
#    if XBOX_MOD_API_VERSION >= 7
#      define SKIP_MOD 1
#    endif
#  endif
#endif

#ifdef SKIP_MOD

#include "enhance_menu.h"

#define PAD_EDGE_VA    0x00535698u   /* the pad singleton 0x535550 + 0x148 */
#define PAD_START      0x0400u
#define EVENT_MGR_VA   0x00541F20u   /* +0: the event player */
#define EVENT_FIRST_VA 0x00541F28u   /* the manager's firstTime byte */
#define EVENT_GATE_VA  0x0054DE01u   /* the story's "may skip here" */
#define EVENT_ID_VA    0x0054D4B0u   /* the running event's id */
#define FADE_PTR_VA    0x005399B4u   /* the fade manager; +0x14 its state */
#define SOFDEC_PTR_VA  0x00541808u   /* the Sofdec player; +0xC its kill bit */

#define PLAYER_STATE   0x28u
#define PLAYER_RUNNING 5u
#define PLAYER_SKIP    0x34u
#define SOFDEC_FLAGS   0x0Cu

enum { SET_ENABLE, SET_MOVIES, SET_EVENTS, SET_LEGEND, SET_N };
enum { CTL_SKIP, CTL_N };

static const char *const k_offon[] = { "off", "on", NULL };

static const struct xbox_mod_setting k_set[SET_N] = {
    /* name, key, env, aliases, label, help, unit, kind, live, flags,
     * def, lo, hi, step, choices */
    [SET_ENABLE] = { "enable", NULL, NULL, NULL, "Skip cutscenes",
      "Lets the skip button end any movie or story scene, not only the"
      " ones this save has already seen. The save is unchanged: a skipped"
      " scene counts as watched, as it does in the game.",
      NULL, XBOX_SET_ENUM, ENHANCE_LIVE, XBOX_SET_ENABLE, 0, 0, 0, 0, k_offon },
    [SET_MOVIES] = { "movies", NULL, NULL, NULL, "Skip movies",
      "The prerendered movies (the intro and the story films).",
      NULL, XBOX_SET_BOOL, ENHANCE_LIVE, 0, 1, 0, 1, 0, NULL },
    [SET_EVENTS] = { "events", NULL, NULL, NULL, "Skip story scenes",
      "The scenes played in the game's engine. The game still keeps a few"
      " from being skipped, as it does for seen ones.",
      NULL, XBOX_SET_BOOL, ENHANCE_LIVE, 0, 1, 0, 1, 0, NULL },
    [SET_LEGEND] = { "legend", NULL, NULL, NULL, "Show the skip button",
      "A \"Press ... to skip\" note at the top left while a scene can be"
      " skipped.",
      NULL, XBOX_SET_BOOL, ENHANCE_LIVE, 0, 1, 0, 1, 0, NULL },
};

static const char *const k_skip_def[] = { "start", NULL };

static const struct xbox_mod_control k_ctl[CTL_N] = {
    [CTL_SKIP] = { "skip", "Skip cutscene",
      "Ends the movie or story scene playing. Start always skips as well:"
      " it is the game's own skip button.",
      "during a scene", XBOX_CTL_BUTTON, k_skip_def, NULL, NULL },
};

static const struct xbox_mod_desc k_desc = {
    XBOX_MOD_DESC_VERSION, sizeof k_desc, "Skip cutscenes",
    "Skip movies and story scenes on the first viewing", NULL, "1",
    k_set, SET_N, k_ctl, CTL_N
};

static const struct xbox_mod s_mod;
static const struct xbox_mod_api *s_api;
static int s_held;           /* the control was down last frame */
static int s_shown;          /* the legend is up */
static int s_was_on;
static uint32_t s_seen_pl;  /* the event player last logged */
static uint32_t s_seen_mv;  /* the Sofdec player last logged */

static int has(size_t end)
{
    return s_api->size >= end;
}

#define HAS(member) has(offsetof(struct xbox_mod_api, member) + sizeof s_api->member)

static uint8_t peek8(uint32_t va)
{
    return *(volatile uint8_t *)(s_api->mem + va);
}

static void poke8(uint32_t va, uint8_t v)
{
    *(volatile uint8_t *)(s_api->mem + va) = v;
}

/* A guest pointer the game owns: in the Xbox's 64 MB, past the null page. */
static int guest_ptr(uint32_t p)
{
    return p >= 0x10000u && p < 0x04000000u;
}

static int on(uint32_t idx)
{
    return s_api->setting(&k_desc, idx) != 0;
}

/* The event player the game's own gate would let skip now: running, no
 * request yet, the story allowing it and no fade. 0 when none. */
static uint32_t event_skippable(void)
{
    uint32_t pl = XBOX_MOD_MEM32(s_api, EVENT_MGR_VA), fade;

    if (!guest_ptr(pl) || XBOX_MOD_MEM32(s_api, pl + PLAYER_STATE) != PLAYER_RUNNING
        || peek8(pl + PLAYER_SKIP) || !peek8(EVENT_GATE_VA))
        return 0;
    fade = XBOX_MOD_MEM32(s_api, FADE_PTR_VA);
    if (!guest_ptr(fade) || XBOX_MOD_MEM32(s_api, fade + 0x14))
        return 0;
    return pl;
}

/* The Sofdec player still running (no kill asked yet). 0 when none. */
static uint32_t movie_skippable(void)
{
    uint32_t p = XBOX_MOD_MEM32(s_api, SOFDEC_PTR_VA);

    return guest_ptr(p) && !(peek8(p + SOFDEC_FLAGS) & 1) ? p : 0;
}

static void legend(int show)
{
    if (show == s_shown)
        return;
    s_shown = show;
    s_api->status(&s_mod, show ? "Press {ctl:skip} to skip" : "");
}

/* Asked every frame while on, not cached: the toolkit drops the watch on
 * the menu thread when the mod is switched off, and an off-on toggle
 * between two pad ticks (or during a load, with the pad task stopped)
 * would leave a cache saying "on" with no watch. The call is idempotent. */
static void watch(int want)
{
    if (HAS(input_watch))
        s_api->input_watch(&s_mod, want);
}

/* Once a frame on the guest thread, right after the game's pad update
 * (recomp_manual.c, sub_002A7CF0): the edge word is this frame's, and the
 * event and movie updates that read it run after. */
static void frame(void *user)
{
    struct xbox_ctl_value v;
    uint32_t pl = 0, mv = 0;
    int en = on(SET_ENABLE), movies, events, press, edge;

    (void)user;
    if (!en) {
        if (s_was_on) {
            watch(0);
            legend(0);
            s_api->active(&s_mod, 0);
            s_was_on = 0;
        }
        s_held = 0;
        return;
    }
    if (!s_was_on) {
        s_api->active(&s_mod, 1);
        s_was_on = 1;
    }
    watch(1);
    movies = on(SET_MOVIES);
    events = on(SET_EVENTS);

    press = s_api->control_value(&k_desc, CTL_SKIP, &v) == 1 && v.raw[0] >= 128;
    edge = press && !s_held;
    s_held = press;
    /* Start stays the game's skip button whatever the control is bound to. */
    edge |= (XBOX_MOD_MEM32(s_api, PAD_EDGE_VA) & PAD_START) != 0;
    /* control_value reads a bound key or mouse button straight from the
     * host, menu or not, and the menu does not pause the game: a key or
     * button the menu also uses would skip the scene under it. No skip
     * while the menu is open; the held state still follows, so a key held
     * as the menu closes does not fire either. */
    if (enhance_menu_is_open())
        edge = 0;

    /* One line per scene as it starts, with the story's gate: the log is
     * how a run tells which scenes the game keeps from being skipped. */
    {
        uint32_t p = XBOX_MOD_MEM32(s_api, EVENT_MGR_VA), m = XBOX_MOD_MEM32(s_api, SOFDEC_PTR_VA);

        if (!guest_ptr(p) || XBOX_MOD_MEM32(s_api, p + PLAYER_STATE) != PLAYER_RUNNING)
            p = 0;
        if (p && p != s_seen_pl)
            s_api->log(&s_mod, "event %04u (may skip %u, first %u)",
                       XBOX_MOD_MEM32(s_api, EVENT_ID_VA), peek8(EVENT_GATE_VA),
                       peek8(EVENT_FIRST_VA));
        s_seen_pl = p;
        if (!guest_ptr(m))
            m = 0;
        if (m && m != s_seen_mv)
            s_api->log(&s_mod, "movie");
        s_seen_mv = m;
    }
    if (events) {
        uint32_t p = XBOX_MOD_MEM32(s_api, EVENT_MGR_VA);

        /* Path A: with firstTime 0 the game's own gate takes Start. Only
         * while a player runs: between scenes the byte is the manager's,
         * and the next start sets it from the save anyway. */
        if (guest_ptr(p) && XBOX_MOD_MEM32(s_api, p + PLAYER_STATE) == PLAYER_RUNNING
            && peek8(EVENT_FIRST_VA))
            poke8(EVENT_FIRST_VA, 0);
        pl = event_skippable();
    }
    if (movies)
        mv = movie_skippable();

    if (edge && pl) {
        /* The request the game's gate sets, under the same conditions: the
         * stock update stops the voices, fades and hands over. */
        poke8(pl + PLAYER_SKIP, 1);
        s_api->log(&s_mod, "event %04u skipped", XBOX_MOD_MEM32(s_api, EVENT_ID_VA));
        pl = 0;
    }
    if (edge && mv) {
        /* What the movie task's state 1 does on Start for a seen movie. */
        poke8(mv + SOFDEC_FLAGS, (uint8_t)(peek8(mv + SOFDEC_FLAGS) | 1));
        s_api->log(&s_mod, "movie skipped");
        mv = 0;
    }
    legend(on(SET_LEGEND) && (pl || mv));
}

static void on_enable(int en, void *user)
{
    (void)user;
    s_api->log(&s_mod, "%s", en ? "on" : "off");
}

static int init(const struct xbox_mod_api *api)
{
    s_api = api;
    if (!HAS(status) || !HAS(glyph_name))
        return 1;   /* no legend: leave the game's skip alone */
    api->on_enable(on_enable, NULL);
    api->on_frame(frame, NULL);
    api->active(&s_mod, 0);
    return 0;
}

static const struct xbox_mod s_mod = {
    "skip_cutscene", init, NULL, &k_desc, XBOX_MOD_NEED_POKE, NULL
};

const void *skip_cutscene_mod(void)
{
    return &s_mod;
}

#else /* no mod API v7: stock */

const void *skip_cutscene_mod(void)
{
    return NULL;
}

#endif
