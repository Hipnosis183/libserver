// libschedule: Scheduled events library.
// Version 1.0 by Renzo Pigliacampo.

#ifndef LIBSCHEDULE_H
#define LIBSCHEDULE_H

#include <stdlib.h>
#include <time.h>
#include "libvector/libvector.h"

// Define data structures.
struct lsc_event {
  int interval;
  int offset;
  long long date;
  void(*function) (void*);
  void* data;
};

struct lsc_manager {
  lv_vector events;
};

// Initialize events manager.
void lsc_init(struct lsc_manager* manager);

// Add event, runs every interval from local midnight plus an offset, in seconds.
struct lsc_event* lsc_insert(struct lsc_manager* manager, int interval, int offset, void(*function) (void*), void* data);

// Get event's next run after the given date.
long long lsc_next(struct lsc_event* event, long long date);

// Run all due events.
void lsc_poll(struct lsc_manager* manager);

// Close events manager.
void lsc_close(struct lsc_manager* manager);

#endif