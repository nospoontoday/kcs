#include "core/EventBus.h"

void EventBus::subscribe(EventId id, EventCallback callback) {
    if (count >= MAX_SUBSCRIPTIONS) return;
    subscriptions[count++] = {id, callback};
}

void EventBus::publish(const Event& event) {
    for (int i = 0; i < count; ++i) {
        if (subscriptions[i].id == event.id) {
            subscriptions[i].callback(event);
        }
    }
}
