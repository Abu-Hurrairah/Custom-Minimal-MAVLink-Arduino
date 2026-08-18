/*
 * ReceiveHeartbeatAndPosition.ino
 *
 * Uses the custom generated minimal MAVLink headers that contain:
 * - HEARTBEAT (ID 0)
 * - GLOBAL_POSITION_INT (ID 33)
 *
 * Arduino Mega example:
 *   Serial  -> PC debug output
 *   Serial1 -> Pixhawk telemetry
 */

#include <mavlink/minimal/mavlink.h>

#define DEBUG_SERIAL   Serial
#define MAVLINK_SERIAL Serial1

static const uint32_t DEBUG_BAUD = 115200U;
static const uint32_t MAVLINK_BAUD = 57600U;

static void printHeartbeat(
    const mavlink_message_t &message
)
{
    mavlink_heartbeat_t heartbeat;

    mavlink_msg_heartbeat_decode(
        &message,
        &heartbeat
    );

    DEBUG_SERIAL.println();
    DEBUG_SERIAL.println("HEARTBEAT");
    DEBUG_SERIAL.print("  system id: ");
    DEBUG_SERIAL.println(message.sysid);
    DEBUG_SERIAL.print("  component id: ");
    DEBUG_SERIAL.println(message.compid);
    DEBUG_SERIAL.print("  type: ");
    DEBUG_SERIAL.println(heartbeat.type);
    DEBUG_SERIAL.print("  autopilot: ");
    DEBUG_SERIAL.println(heartbeat.autopilot);
    DEBUG_SERIAL.print("  base mode: ");
    DEBUG_SERIAL.println(heartbeat.base_mode);
    DEBUG_SERIAL.print("  custom mode: ");
    DEBUG_SERIAL.println(heartbeat.custom_mode);
    DEBUG_SERIAL.print("  system status: ");
    DEBUG_SERIAL.println(heartbeat.system_status);
}

static void printGlobalPosition(
    const mavlink_message_t &message
)
{
    mavlink_global_position_int_t position;

    mavlink_msg_global_position_int_decode(
        &message,
        &position
    );

    DEBUG_SERIAL.println();
    DEBUG_SERIAL.println("GLOBAL_POSITION_INT");

    DEBUG_SERIAL.print("  latitude: ");
    DEBUG_SERIAL.println(
        (double)position.lat / 10000000.0,
        7
    );

    DEBUG_SERIAL.print("  longitude: ");
    DEBUG_SERIAL.println(
        (double)position.lon / 10000000.0,
        7
    );

    DEBUG_SERIAL.print("  altitude MSL (m): ");
    DEBUG_SERIAL.println(
        (double)position.alt / 1000.0,
        3
    );

    DEBUG_SERIAL.print("  relative altitude (m): ");
    DEBUG_SERIAL.println(
        (double)position.relative_alt / 1000.0,
        3
    );

    DEBUG_SERIAL.print("  vx (m/s): ");
    DEBUG_SERIAL.println(
        (double)position.vx / 100.0,
        2
    );

    DEBUG_SERIAL.print("  vy (m/s): ");
    DEBUG_SERIAL.println(
        (double)position.vy / 100.0,
        2
    );

    DEBUG_SERIAL.print("  vz (m/s): ");
    DEBUG_SERIAL.println(
        (double)position.vz / 100.0,
        2
    );

    if (position.hdg != UINT16_MAX)
    {
        DEBUG_SERIAL.print("  heading (deg): ");
        DEBUG_SERIAL.println(
            (double)position.hdg / 100.0,
            2
        );
    }
}

static void handleMavlinkMessage(
    const mavlink_message_t &message
)
{
    switch (message.msgid)
    {
        case MAVLINK_MSG_ID_HEARTBEAT:
            printHeartbeat(message);
            break;

        case MAVLINK_MSG_ID_GLOBAL_POSITION_INT:
            printGlobalPosition(message);
            break;

        default:
            /*
             * This generated dialect intentionally contains only
             * HEARTBEAT and GLOBAL_POSITION_INT message definitions.
             */
            break;
    }
}

void setup()
{
    DEBUG_SERIAL.begin(DEBUG_BAUD);
    MAVLINK_SERIAL.begin(MAVLINK_BAUD);

    DEBUG_SERIAL.println(
        "Custom Minimal MAVLink receiver"
    );
    DEBUG_SERIAL.println(
        "Waiting for HEARTBEAT and GLOBAL_POSITION_INT..."
    );
}

void loop()
{
    static mavlink_message_t message;
    static mavlink_status_t status;

    while (MAVLINK_SERIAL.available() > 0)
    {
        const uint8_t byte_in =
            (uint8_t)MAVLINK_SERIAL.read();

        if (mavlink_parse_char(
                MAVLINK_COMM_0,
                byte_in,
                &message,
                &status))
        {
            handleMavlinkMessage(message);
        }
    }
}
