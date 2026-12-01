# Environment

The toolkit's `recomp_env` table is documented in the toolkit
(`src/platform/recomp_env.h`; `RECOMP_TRACE=help` and `RECOMP_DEBUG=help`
print it). This page lists the keys this game adds and the toolkit keys it
gives its own default, in `src/env/recomp_env_game.h`. A variable in the
environment always wins over these defaults.

| Key | Default here | Why |
|---|---|---|
| `RECOMP_GUEST_LOCK` | `1` (toolkit: off) | The XBE links CRI ADX, whose lock raises the holder to time critical and suspends its helper threads. On several host cores they keep running: a hang in the intro or on a loading screen, or starved audio. One guest thread runs guest code at a time, as on the console. `=0` is the A/B. |
| `guest_sched` (`RECOMP_DEBUG`) | `1` (toolkit: 0) | With the lock on, the guest CPU follows the title's thread priorities, which the ADX lock relies on; the lock alone hung at boot on two of four ADX titles. If the `RECOMP_TRACE=pacing` valve count rises or `[GUEST] ... has waited` lines appear, try `RECOMP_DEBUG=guest_sched=0`, then `RECOMP_GUEST_LOCK=0`. |
| `RECOMP_HEAP_RECLAIM` | `1` (toolkit: off) | Without it the first stage (Westopolis) runs the heap out while loading: 10 MB of the 48.5 MB heap sat as slack in reused blocks, the allocation failed with STATUS_NO_MEMORY and the loader crashed through a wild pointer (0x0B0A0A0A). Freed blocks are split and merged, as in Jet Set Radio Future. `=0` is the A/B. |
