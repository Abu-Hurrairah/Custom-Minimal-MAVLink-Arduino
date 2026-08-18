/*
 * TransmitHeartbeatAndPosition.ino
 *
 * Demonstrates packet generation with the two messages contained in
 * the custom minimal generated headers.
 *
 * Arduino Mega:
 *   Serial1 -> MAVLink endpoint
 */

#include <mavlink/minimal/mavlink.h>

#define MAVLINK_SERIAL Serial1

static const uint32_t MAVLINK_BAUD = 57600U;

static const uint8_t SYSTEM_ID = 42U;
static const uint8_t COMPONENT_ID = 1U;

static void sendMessage(
    mavlink_message_t &message
)
{
    uint8_t buffer[MAVLINK_MAX_PACKET_LEN];

    const uint16_t length =
        mavlink_msg_to_send_buffer(
            buffer,
            &message
        );

    MAVLINK_SERIAL.write(
        buffer,
        length
    );
}

static void sendHeartbeat()
{
    mavlink_message_t message;

    const uint8_t type = 0U;
    const uint8_t autopilot = 0U;
    const uint8_t base_mode = 0U;
    const uint32_t custom_mode = 0U;
    const uint8_t system_status = 3U;
    const uint8_t mavlink_version = 3U;

    mavlink_msg_heartbeat_pack(
        SYSTEM_ID,
        COMPONENT_ID,
        &message,
        type,
        autopilot,
        base_mode,
        custom_mode,
        system_status,
        mavlink_version
    );

    sendMessage(message);
}

static void sendGlobalPosition()
{
    mavlink_message_t message;

    const uint32_t time_boot_ms = millis();

    /*
     * Example coordinates and motion data.
     * Replace these values with real application data.
     */
    const int32_t latitude = 248230720;
    const int32_t longitude = 466535030;
    const int32_t altitude_mm = 550000;
    const int32_t relative_altitude_mm = 12000;

    const int16_t velocity_north_cms = 0;
    const int16_t velocity_east_cms = 0;
    const int16_t velocity_down_cms = 0;

    const uint16_t heading_cdeg = 9000;

    mavlink_msg_global_position_int_pack(
        SYSTEM_ID,
        COMPONENT_ID,
        &message,
        time_boot_ms,
        latitude,
        longitude,
        altitude_mm,
        relative_altitude_mm,
        velocity_north_cms,
        velocity_east_cms,
        velocity_down_cms,
        heading_cdeg
    );

    sendMessage(message);
}

void setup()
{
    MAVLINK_SERIAL.begin(MAVLINK_BAUD);
}

void loop()
{
    static uint32_t last_heartbeat_ms = 0U;
    static uint32_t last_position_ms = 0U;

    const uint32_t now = millis();

    if ((now - last_heartbeat_ms) >= 1000U)
    {
        last_heartbeat_ms = now;
        sendHeartbeat();
    }

    if ((now - last_position_ms) >= 200U)
    {
        last_position_ms = now;
        sendGlobalPosition();
    }
}
