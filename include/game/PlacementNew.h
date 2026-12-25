#ifndef GAME_PLACEMENTNEW_H
#define GAME_PLACEMENTNEW_H

/* Placement new (no <new> header in this build). */
inline void *operator new(unsigned long, void *p) { return p; }

#endif
