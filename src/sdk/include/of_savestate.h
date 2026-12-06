//------------------------------------------------------------------------------
// SPDX-License-Identifier: Apache-2.0
// SPDX-FileType: SOURCE
//------------------------------------------------------------------------------

/*
 * Native save states.
 *
 * Some consoles can ask whatever is running for a snapshot of itself and hand
 * it back later: a "save state" from the system menu, or sleep and wake. The
 * OS knows nothing about what an app's state is, so the app does the work:
 *
 *     of_savestate_enable(MAX_BYTES);           once, at start-up
 *     ...
 *     switch (of_savestate_poll()) {            somewhere it is safe, every frame
 *     case OF_SAVESTATE_CREATE:
 *         n = serialise(buf);
 *         of_savestate_done(n > 0 && of_savestate_put(buf, n) == 0);
 *         break;
 *     case OF_SAVESTATE_LOAD:
 *         n = of_savestate_get(buf, MAX_BYTES);
 *         of_savestate_done(n > 0 && restore(buf, n));
 *         break;
 *     }
 *
 * A state is always handed back at the size given to enable(), so a state
 * should carry its own length. A load can arrive at any moment, including
 * straight after start-up: waking from sleep is a fresh boot followed by a
 * load. An app may refuse any request with of_savestate_done(0).
 *
 * Every call is a harmless no-op where the feature does not exist.
 */

#ifndef OF_SAVESTATE_H
#define OF_SAVESTATE_H

#include <stddef.h>
#include <stdint.h>
#include "of_services.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OF_SAVESTATE_NONE   0
#define OF_SAVESTATE_CREATE 1
#define OF_SAVESTATE_LOAD   2

#ifndef OF_PC

#define OF_SAVESTATE_SVC_HAS(field) \
    (OF_SVC->count > (uint32_t)((offsetof(struct of_services_table, field) - \
                                 offsetof(struct of_services_table, video_init)) / sizeof(void *)) && \
     OF_SVC->field)

/* 0 when the console will now ask; <0 when it never will. */
static inline int of_savestate_enable(uint32_t max_size) {
    return OF_SAVESTATE_SVC_HAS(savestate_enable) ? OF_SVC->savestate_enable(max_size) : -1;
}

static inline int of_savestate_poll(void) {
    return OF_SAVESTATE_SVC_HAS(savestate_poll) ? OF_SVC->savestate_poll() : OF_SAVESTATE_NONE;
}

static inline int of_savestate_put(const void *buf, uint32_t len) {
    return OF_SAVESTATE_SVC_HAS(savestate_put) ? OF_SVC->savestate_put(buf, len) : -1;
}

static inline int of_savestate_get(void *buf, uint32_t cap) {
    return OF_SAVESTATE_SVC_HAS(savestate_get) ? OF_SVC->savestate_get(buf, cap) : -1;
}

static inline void of_savestate_done(int ok) {
    if (OF_SAVESTATE_SVC_HAS(savestate_done))
        OF_SVC->savestate_done(ok);
}

#else /* OF_PC */

static inline int  of_savestate_enable(uint32_t max_size) { (void)max_size; return -1; }
static inline int  of_savestate_poll(void) { return OF_SAVESTATE_NONE; }
static inline int  of_savestate_put(const void *buf, uint32_t len) { (void)buf; (void)len; return -1; }
static inline int  of_savestate_get(void *buf, uint32_t cap) { (void)buf; (void)cap; return -1; }
static inline void of_savestate_done(int ok) { (void)ok; }

#endif /* OF_PC */

#ifdef __cplusplus
}
#endif

#endif /* OF_SAVESTATE_H */
