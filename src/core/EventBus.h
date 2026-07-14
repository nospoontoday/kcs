#pragma once

#include <cstdint>
#include "config/FeatureConfig.h"

// ============================================================================
// EVENT ID
// ============================================================================
enum class EventId : uint8_t {
    CoinInserted,
    PortSelected,
    ChargingStarted,
    ChargingFinished,
};

// ============================================================================
// BASE EVENT
// ============================================================================
struct Event {
    EventId id;
};

// ============================================================================
// DERIVED EVENTS
// ============================================================================
struct CoinInsertedEvent : Event {
    static constexpr EventId Id = EventId::CoinInserted;
    int portId;
    int amount;
};

struct PortSelectedEvent : Event {
    static constexpr EventId Id = EventId::PortSelected;
    int portId;
};

struct ChargingStartedEvent : Event {
    static constexpr EventId Id = EventId::ChargingStarted;
    int portId;
    int durationSeconds;
};

struct ChargingFinishedEvent : Event {
    static constexpr EventId Id = EventId::ChargingFinished;
    int portId;
};

// ============================================================================
// EVENT BUS
// ============================================================================
using EventCallback = void(*)(const Event&);

class EventBus {
public:
    void subscribe(EventId id, EventCallback callback);
    void publish(const Event& event);

private:
    static constexpr int MAX_SUBSCRIPTIONS = MAX_EVENT_SUBSCRIPTIONS;

    struct Subscription {
        EventId id;
        EventCallback callback;
    };

    Subscription subscriptions[MAX_SUBSCRIPTIONS];
    int count;
};
