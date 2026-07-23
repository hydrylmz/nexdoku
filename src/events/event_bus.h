#ifndef EVENT_BUS_H
#define EVENT_BUS_H

typedef enum {
    EVENT_CELL_CLICKED,
    EVENT_KEY_PRESSED,
} event_type_t;

typedef struct {
    int cellX;
    int cellY;
    int cellValue;
} cell_clicked_payload_t;

typedef void (*event_callback_t)(void* payload);

void event_bus_init(void);
void event_bus_subscribe(event_type_t event_type, event_callback_t callback);
void event_bus_publish(event_type_t event_type, void* payload);

#endif