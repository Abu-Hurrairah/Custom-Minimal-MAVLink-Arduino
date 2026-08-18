#include "mavlink/minimal/mavlink.h"

int main()
{
    mavlink_message_t message = {};
    mavlink_heartbeat_t heartbeat = {};
    mavlink_global_position_int_t position = {};

    mavlink_msg_heartbeat_pack(
        1,
        1,
        &message,
        0,
        0,
        0,
        0,
        3,
        3
    );

    mavlink_msg_heartbeat_decode(
        &message,
        &heartbeat
    );

    if (heartbeat.system_status != 3)
    {
        return 1;
    }

    mavlink_msg_global_position_int_pack(
        1,
        1,
        &message,
        1000,
        100000000,
        200000000,
        1000,
        500,
        1,
        2,
        3,
        9000
    );

    mavlink_msg_global_position_int_decode(
        &message,
        &position
    );

    if (position.alt != 1000)
    {
        return 2;
    }

    if (position.hdg != 9000)
    {
        return 3;
    }

    return 0;
}
