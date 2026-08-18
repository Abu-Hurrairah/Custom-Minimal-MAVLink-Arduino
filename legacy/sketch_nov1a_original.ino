

// void setup() {
//   // put your setup code here, to run once:

// }

// void loop() {
//   // put your main code here, to run repeatedly:

// }









// #include <C:\Users\Abu Hurrairah\Documents\Arduino\libraries\mavlink\minimal\mavlink.h> // Include your custom MAVLink library

// // Define serial ports for communication
// #define SERIAL_BAUD 57600  // Pixhawk typically communicates at 57600 baud
// #define TELEMETRY_SERIAL Serial // Adjust as needed for your Arduino model

// // Function to handle incoming MAVLink messages
// void handleMavlinkMessage(mavlink_message_t *msg) {
//   switch (msg->msgid) {
//     case MAVLINK_MSG_ID_GLOBAL_POSITION_INT: {
//       // Decode the GLOBAL_POSITION_INT message
//       mavlink_global_position_int_t position;
//       mavlink_msg_global_position_int_decode(msg, &position);
      
//       // Print position details
//       Serial.print("Latitude: ");
//       Serial.println(position.lat / 1E7);  // Convert to degrees
//       Serial.print("Longitude: ");
//       Serial.println(position.lon / 1E7);  // Convert to degrees
//       Serial.print("Altitude: ");
//       Serial.println(position.alt / 1000.0); // Convert to meters
//       Serial.print("Relative Altitude: ");
//       Serial.println(position.relative_alt / 1000.0); // Convert to meters
//       Serial.print("Ground Speed (NED): ");
//       Serial.print("VN: "); Serial.print(position.vx / 100.0);  // Convert to m/s
//       Serial.print(", VE: "); Serial.print(position.vy / 100.0); // Convert to m/s
//       Serial.print(", VD: "); Serial.println(position.vz / 100.0); // Convert to m/s
//       break;
//     }
//     default:
//       break;
//   }
// }

// void setup() {
//   // Start serial communication
//   Serial.begin(57600);             // For debugging
//   TELEMETRY_SERIAL.begin(SERIAL_BAUD); // Serial to Pixhawk

//   Serial.println("Waiting for MAVLink messages...");
// }

// void loop() {
//   mavlink_message_t msg;
//   mavlink_status_t status;

//   // Listen to Pixhawk data on the serial port
//   while (TELEMETRY_SERIAL.available()) {
//     uint8_t c = TELEMETRY_SERIAL.read();
    
//     // Parse MAVLink data
//     if (mavlink_parse_char(MAVLINK_COMM_0, c, &msg, &status)) {
//       // We have a complete MAVLink message
//       handleMavlinkMessage(&msg);
//     }
//   }
// }






// #define MAVLINK_STX 0xFE // Start byte for MAVLink message

// class MavlinkCRC {
// public:
//     static const uint16_t X25_INIT_CRC = 0xffff;

//     static uint16_t crc_accumulate(uint8_t b, uint16_t crc) {
//         uint8_t ch = (uint8_t)(b ^ (uint8_t)(crc & 0x00ff));
//         ch = (uint8_t)(ch ^ (ch << 4));
//         return (uint16_t)((crc >> 8) ^ (ch << 8) ^ (ch << 3) ^ (ch >> 4));
//     }

//     static uint16_t crc_calculate(uint8_t *pBuffer, int length) {
//         if (length < 1) {
//             return 0xffff;
//         }

//         uint16_t crcTmp = X25_INIT_CRC;

//         for (int i = 0; i < length; i++) {
//             crcTmp = crc_accumulate(pBuffer[i], crcTmp);
//         }

//         return crcTmp;
//     }
// };

// class MAVLINK_MESSAGE_INFOS {
// public:
//     struct MessageInfo { // Define MessageInfo as a struct
//         uint8_t crc;
//     };

//     static MessageInfo GetMessageInfo(uint8_t messageType) {
//         // Message CRC lookup for Message ID 74 (VFR HUD)
//         // Assuming the CRC for message ID 74 is 20
//         return MessageInfo {20}; // Return an instance of MessageInfo
//     }
// };

// void setup() {
//     Serial.begin(57600);
//     Serial.println("Listening for MAVLink messages");
// }

// void loop() {
//     static uint8_t buffer[256]; // Buffer to store the MAVLink message
//     static uint8_t index = 0;    // Index for the buffer

//     // Check if data is available
//     while (Serial.available()) {
//         uint8_t byte = Serial.read();

//         // Detect start of MAVLink message
//         if (byte == MAVLINK_STX) {
//             index = 0; // Reset buffer index for new message
//         }

//         // Store the byte in the buffer if within bounds
//         if (index < sizeof(buffer)) {
//             buffer[index++] = byte;
//         } else {
//             Serial.println("Buffer overflow! Resetting index.");
//             index = 0; 
//         }

//         // Check if we've received enough bytes for a MAVLink message
//         if (index >= 36) { // Minimum length of MAVLink message
//             uint8_t messageType = buffer[5]; // Get message type (message ID)

//             // Calculate the checksum for the received message (excluding the start byte and checksum)
//             uint16_t checksum = MavlinkCRC::crc_calculate(buffer + 1, index - 3); // Exclude STX and checksum bytes
//             uint8_t messageCRC = buffer[index - 1]; // Last byte is the CRC

//             // Check if the calculated checksum matches the received checksum
//             if (checksum == messageCRC) {
//                 Serial.println("Checksum valid!");
//             } else {
//                 Serial.print("Checksum invalid! Expected: ");
//                 Serial.print(messageCRC);
//                 Serial.print(", Calculated: ");
//                 Serial.println(checksum);
//             }

//             // Reset index after processing the message
//             index = 0; 
//         }
//     }
// }










// #define MAVLINK_STX 0xFE // Start byte for MAVLink message

// class MavlinkCRC {
// public:
//     static const uint16_t X25_INIT_CRC = 0xffff;

//     static uint16_t crc_accumulate(uint8_t b, uint16_t crc) {
//         uint8_t ch = (uint8_t)(b ^ (uint8_t)(crc & 0x00ff));
//         ch = (uint8_t)(ch ^ (ch << 4));
//         return (uint16_t)((crc >> 8) ^ (ch << 8) ^ (ch << 3) ^ (ch >> 4));
//     }

//     static uint16_t crc_calculate(uint8_t *pBuffer, int length) {
//         if (length < 1) {
//             return 0xffff;
//         }

//         uint16_t crcTmp = X25_INIT_CRC;

//         for (int i = 0; i < length; i++) {
//             crcTmp = crc_accumulate(pBuffer[i], crcTmp);
//         }

//         return crcTmp;
//     }
// };

// class MAVLINK_MESSAGE_INFOS {
// public:
//     struct MessageInfo {
//         uint8_t crc;
//     };

//     static MessageInfo GetMessageInfo(uint8_t messageType) {
//         // Example: Return CRC for Message ID 74 (VFR HUD)
//         return MessageInfo {20}; // Replace with actual CRC for message type
//     }
// };

// void setup() {
//     Serial.begin(57600);
//     Serial.println("Listening for MAVLink messages");
// }

// void loop() {
//     static uint8_t buffer[256]; // Buffer to store the MAVLink message
//     static uint8_t index = 0;    // Index for the buffer

//     // Check if data is available
//     while (Serial.available()) {
//         uint8_t byte = Serial.read();

//         // Detect start of MAVLink message
//         if (byte == MAVLINK_STX) {
//             index = 0; // Reset buffer index for new message
//         }

//         // Store the byte in the buffer if within bounds
//         if (index < sizeof(buffer)) {
//             buffer[index++] = byte;
//         } else {
//             Serial.println("Buffer overflow! Resetting index.");
//             index = 0; 
//         }

//         // Check if we've received enough bytes for a MAVLink message
//         if (index >= 36) { // Minimum length of MAVLink message
//             uint8_t messageType = buffer[5]; // Get message type (message ID)

//             // Calculate the checksum for the received message (excluding the start byte and checksum)
//             uint16_t checksum = MavlinkCRC::crc_calculate(buffer + 1, index - 2); // Exclude STX and checksum bytes
//             uint8_t messageCRC = buffer[index - 1]; // Last byte is the CRC

//             // Check if the calculated checksum matches the received checksum
//             if (checksum == messageCRC) {
//                 Serial.println("Checksum valid!");
//             } else {
//                 Serial.print("Checksum invalid! Expected: ");
//                 Serial.print(messageCRC);
//                 Serial.print(", Calculated: ");
//                 Serial.println(checksum);
//             }

//             // Reset index after processing the message
//             index = 0; 
//         }
//     }
// }













#define MAVLINK_STX 0xFE // Start byte for MAVLink message
#define MAVLINK_MSG_ID_GLOBAL_POSITION_INT 33 // ID for GLOBAL_POSITION_INT message
#define MAVLINK_HEARTBEAT_ID 0x00 // Heartbeat message ID
#define X25_INIT_CRC 0xffff // Initial CRC value
#define X25_VALIDATE_CRC 0xf0b8 // Validated CRC value

void setup() {
    Serial.begin(57600);
    Serial.println("Listening for Heartbeat and Altitude");
}

void loop() {
    static uint8_t buffer[256]; // Buffer to store the MAVLink message
    static uint8_t index = 0;    // Index for the buffer

    // Check if data is available
    while (Serial.available()) {
        uint8_t byte = Serial.read();

        // Detect start of MAVLink message
        if (byte == MAVLINK_STX) {
            index = 0; // Reset buffer index for new message
        }

        // Store the byte in the buffer if within bounds
        if (index < sizeof(buffer)) {
            buffer[index++] = byte;
        } else {
            Serial.println("Buffer overflow! Resetting index.");
            index = 0; 
        }

        // Check if we've received enough bytes for a MAVLink message
        if (index >= 36) { // Minimum length of MAVLink message
            // Process Heartbeat message
            if (buffer[5] == MAVLINK_HEARTBEAT_ID) {
                Serial.println("Heartbeat detected!");
            }

            // Process GLOBAL_POSITION_INT message
            if (buffer[5] == MAVLINK_MSG_ID_GLOBAL_POSITION_INT) {
                handleGlobalPositionInt(buffer, index);
            }
            
            // Reset index after processing the message
            index = 0; 
        }
    }
}

void handleGlobalPositionInt(uint8_t *buffer, uint8_t length) {
    Serial.print("Received GLOBAL_POSITION_INT (Hex): ");
    for (int i = 0; i < length; i++) {
        Serial.print(buffer[i], HEX);
        Serial.print(" ");
    }
    Serial.println(); // New line for better readability

    // Extract altitude
    if (length >= 33) { // Ensure the buffer has enough length for altitude extraction
        int32_t altitude = *(int32_t*)&buffer[29]; // Altitude is at index 29 for GLOBAL_POSITION_INT
        // Serial.print("Altitude (mm): ");
        // Serial.println(altitude);
    } else {
        Serial.println("Received GLOBAL_POSITION_INT message is too short!");
    }

    // Check checksum
    if (verifyChecksum(buffer, length)) {
        Serial.println("Checksum valid.");
    } else {
        Serial.println("Checksum invalid!");
    }
}

// Function to verify the MAVLink checksum
bool verifyChecksum(uint8_t *buffer, uint8_t length) {
    if (length < 1) {
        return false; // No valid data to check
    }

    // Calculate initial checksum for the message excluding start byte and checksum
    uint16_t checksum = crc_calculate(buffer, length - 2); // Exclude last two bytes (checksum)

    // Accumulate the messageInfo crc value into the checksum
    checksum = crc_accumulate(buffer[length - 1], checksum); // Last byte is the message CRC

    // Check against expected checksum (last two bytes in buffer)
    uint16_t expected_crc = (buffer[length - 2] << 8) | buffer[length - 1]; // Last two bytes in buffer
    return (checksum == expected_crc);
}

// Function to accumulate CRC
uint16_t crc_accumulate(uint8_t b, uint16_t crc) {
    byte ch = (byte)(b ^ (byte)(crc & 0x00ff));
    ch = (byte)(ch ^ (ch << 4));
    return (uint16_t)((crc >> 8) ^ (ch << 8) ^ (ch << 3) ^ (ch >> 4));
}

// Function to calculate CRC for a buffer
uint16_t crc_calculate(uint8_t *pBuffer, int length) {
    if (length < 1) {
        return 0xffff; // No data to calculate
    }

    uint16_t crcTmp = X25_INIT_CRC;

    for (int i = 0; i < length; i++) {
        crcTmp = crc_accumulate(pBuffer[i], crcTmp);
    }

    return crcTmp;
}
