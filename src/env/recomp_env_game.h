/*
 * recomp_env_game.h - this game's own environment rows, added to the
 * toolkit's table (xboxrecomp src/platform/recomp_env.h, which includes this
 * file when RECOMP_ENV_HAVE_GAME_KEYS is defined; CMakeLists.txt sets it on
 * the recomp_env target). Every key and default has a row in docs/env.md.
 */
#ifndef RECOMP_ENV_GAME_H
#define RECOMP_ENV_GAME_H

/* Toolkit keys this game changes the default of; an explicit variable still
 * wins (recomp_env.h, RECOMP_ENV_GAME_DEFAULTS; =0 is the A/B). `xbr new`
 * wrote them because the XBE links CRI ADX (adxm_ strings or Sofdec
 * sections).
 *
 * GUEST_LOCK: CRI's ADX manager keeps its threads apart by priority and
 * SuspendThread alone. Its lock raises the holder to time critical and
 * suspends the helper threads, which on the console's one CPU stops them.
 * On several host cores they keep running and the handshake races: the game
 * hangs (in the intro, on a loading screen) or starves its audio. The lock
 * runs one guest thread at a time, as the console did.
 *
 * GUEST_SCHED: the lock alone hands the CPU over first come, first served,
 * blind to the priorities the ADX lock relies on, and hung at boot on two of
 * four ADX titles measured. With guest_sched the guest CPU follows the
 * title's thread priorities and counts another thread's suspend.
 *
 * If RECOMP_TRACE=pacing shows the guest sched valve count rising, or
 * [GUEST] ... has waited N ms lines appear, the game spins on its ADX worker
 * and the scheduler starves it: try RECOMP_DEBUG=guest_sched=0, then
 * RECOMP_GUEST_LOCK=0, and keep whichever works.
 *
 * HEAP_RECLAIM: the first stage (Westopolis, stg0100) ran the 48.5 MB heap
 * dry while loading stg0100_texCM.one: 10 MB sat as slack in reused blocks
 * (one 6.6 MB block held a request under 1 KB), the allocation raised
 * STATUS_NO_MEMORY and the loader jumped through a wild pointer. Splitting
 * and merging freed blocks, as Jet Set Radio Future does, loads the stage. */
#define RECOMP_ENV_GAME_DEFAULTS(D) \
    D(GUEST_LOCK, "1") \
    D(GUEST_SCHED, "1") \
    D(HEAP_RECLAIM, "1")

#endif /* RECOMP_ENV_GAME_H */
