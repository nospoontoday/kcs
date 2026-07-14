#include "console/ConsoleCommands.h"
#include "console/ConsoleManager.h"
#include "core/ChargingStationManager.h"
#include "core/HealthMonitor.h"
#include "hal/Hal.h"
#include "config/FeatureConfig.h"

void cmdHelp(ConsoleManager& console) {
    int count = console.getCommandCount();
    console.println("Available commands:");
    for (int i = 0; i < count; ++i) {
        const ConsoleCommand& cmd = console.getCommand(i);
        console.print("  ");
        console.print(cmd.name);
        console.print("  - ");
        console.println(cmd.description);
    }
}

void cmdStatus(ConsoleManager& console) {
    console.println("Station status:");
    const ChargingStation* stations = getStations();
    int selected = getSelectedStation();

    for (int i = 0; i < NUM_STATIONS; ++i) {
        console.print("  Station ");
        console.print(String(i + 1).c_str());
        console.print(": state=");
        console.print(String(stations[i].state).c_str());
        console.print(" time=");
        console.print(String(getStationRemainingSeconds(i)).c_str());
        console.print("s");
        if (i == selected) {
            console.print(" [SELECTED]");
        }
        console.println();
    }
}

void cmdHealth(ConsoleManager& console) {
    healthPrintStatus();
}

void cmdVersion(ConsoleManager& console) {
    console.println("kcs v0.1.0");
}

void cmdUptime(ConsoleManager& console) {
    unsigned long ms = Hal::millis();
    unsigned long seconds = ms / 1000;
    unsigned long minutes = seconds / 60;
    unsigned long hours = minutes / 60;

    console.print("Uptime: ");
    console.print(String(hours).c_str());
    console.print("h ");
    console.print(String(minutes % 60).c_str());
    console.print("m ");
    console.print(String(seconds % 60).c_str());
    console.println("s");
}
