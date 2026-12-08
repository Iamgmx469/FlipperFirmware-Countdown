#pragma once

/*
 * Countdown Timer service API.
 *
 * The service runs from boot, so a timer keeps running (and rings) no matter
 * which app is open, or whether any app is open at all.
 */

#include <furi.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RECORD_COUNTDOWN "countdown"

#define COUNTDOWN_MIN_MINUTES  5
#define COUNTDOWN_MAX_MINUTES  600
#define COUNTDOWN_STEP_MINUTES 5
#define COUNTDOWN_JUMP_MINUTES 60

typedef enum {
    CountdownStateIdle,
    CountdownStateRunning,
    CountdownStatePaused,
    CountdownStateAlarm,
} CountdownState;

typedef struct {
    CountdownState state;
    uint32_t total_s;
    uint32_t remaining_s;
} CountdownStatus;

typedef struct Countdown Countdown;

/*
 * The UI is an external app (lives on the SD card, costs no firmware flash), so
 * it cannot link to the service's functions. Instead furi_record_open() returns
 * this table of function pointers into the service.
 */
typedef struct {
    Countdown* ctx;
    void (*start)(Countdown* c, uint16_t minutes); /* clamped to allowed range */
    void (*toggle_pause)(Countdown* c);
    void (*stop)(Countdown* c);
    void (*silence)(Countdown* c);
    void (*get_status)(Countdown* c, CountdownStatus* status);
} CountdownApi;

static inline void countdown_api_start(CountdownApi* a, uint16_t m) { a->start(a->ctx, m); }
static inline void countdown_api_toggle_pause(CountdownApi* a) { a->toggle_pause(a->ctx); }
static inline void countdown_api_stop(CountdownApi* a) { a->stop(a->ctx); }
static inline void countdown_api_silence(CountdownApi* a) { a->silence(a->ctx); }
static inline void countdown_api_get_status(CountdownApi* a, CountdownStatus* s) { a->get_status(a->ctx, s); }

#ifdef __cplusplus
}
#endif
