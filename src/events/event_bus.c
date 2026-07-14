#include "event_bus.h"
#include <stddef.h>

#define MAX_SUBSCRIBERS 16

typedef struct {
    event_type_t type;
    event_callback_t callback;
} subscription_t;

static subscription_t subscribers[MAX_SUBSCRIBERS];
static int subscriber_count = 0;

void event_bus_init(void) {
    subscriber_count = 0;
}

void event_bus_subscribe(event_type_t event_type, event_callback_t callback) {
    if (subscriber_count < MAX_SUBSCRIBERS) {
        subscribers[subscriber_count++] = (subscription_t){event_type, callback};
    }
}

void event_bus_publish(event_type_t event_type, void* payload) {
    for (int i = 0; i < subscriber_count; i++) {
        if (subscribers[i].type == event_type) {
            subscribers[i].callback(payload);
        }
    }
}