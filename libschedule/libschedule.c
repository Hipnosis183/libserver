// libschedule: Scheduled events library.
// Version 1.0 by Renzo Pigliacampo.

#include "libschedule.h"

// Initialize events manager.
void lsc_init(struct lsc_manager* manager) {
  lv_init(&manager->events, sizeof(struct lsc_event*));
}

// Add event, runs every interval from local midnight plus an offset, in seconds.
struct lsc_event* lsc_insert(struct lsc_manager* manager, int interval, int offset, void(*function) (void*), void* data) {
  // Create event.
  struct lsc_event* event = (struct lsc_event*) malloc(sizeof(struct lsc_event));
  event->interval = interval;
  event->offset = offset;
  event->date = lsc_next(event, _time64(NULL));
  event->function = function;
  event->data = data;
  lv_push(&manager->events, &event);
  return event;
}

// Get event's next run after the given date.
long long lsc_next(struct lsc_event* event, long long date) {
  date++;
  while (1) {
    // Get time left in local time.
    long long local = _mkgmtime64(_localtime64(&date));
    int elapsed = (local - event->offset) % event->interval;
    if (elapsed == 0) { return date; }
    int delay = event->interval - elapsed;
    // Stop at every hour to follow daylight saving changes.
    int hour = 3600 - local % 3600;
    date += delay < hour ? delay : hour;
  }
}

// Run all due events.
void lsc_poll(struct lsc_manager* manager) {
  long long date = _time64(NULL);
  for (int i = 0; i < manager->events.count; i++) {
    struct lsc_event* event = (struct lsc_event*) manager->events.data[i];
    if (event->date <= date) {
      // Schedule next run before executing the event.
      event->date = lsc_next(event, date);
      event->function(event->data);
    }
  }
}

// Close events manager.
void lsc_close(struct lsc_manager* manager) {
  for (int i = 0; i < manager->events.count; i++) {
    free(manager->events.data[i]);
  }
  lv_free(&manager->events);
}