/*
 * skip_cutscene.h - the "Skip cutscene" mod: Start (or its rebinding) skips
 * movies and in-engine events the save has not seen yet, as the game
 * already does for seen ones (openspec change shadow-skip-cutscene). Off by
 * default.
 *
 * Without the enhancements layer, or with a toolkit before mod API v7 (the
 * status panel and glyph names), skip_cutscene_mod is NULL and the game's
 * skip stays stock.
 */
#ifndef SHADOW_SKIP_CUTSCENE_H
#define SHADOW_SKIP_CUTSCENE_H

/* The table entry main.c registers before xbox_enhance_init; NULL when the
 * mod API is not built. */
const void *skip_cutscene_mod(void);

#endif
