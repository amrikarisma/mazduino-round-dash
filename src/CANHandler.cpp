#include "CANHandler.h"
#include "DisplayConfig.h"
#include "Config.h"
#include "DataTypes.h"
#include <esp32_can.h>
#include "Arduino.h"

void setupCAN() {
  CAN0.setCANPins(GPIO_NUM_17, GPIO_NUM_16); // RX, TX
  CAN0.begin(getCanSpeed());                // Use configurable CAN speed
  CAN0.watchFor(0x360);                      // RPM, MAP, TPS
  CAN0.watchFor(0x361);                      // Fuel Pressure
  CAN0.watchFor(0x362);                      // Ignition Angle (Leading)
  CAN0.watchFor(0x368);                      // AFR 01
  CAN0.watchFor(0x369);                      // Trigger System Error Count
  CAN0.watchFor(0x370);                      // VSS
  CAN0.watchFor(0x372);                      // Voltage
  CAN0.watchFor(0x3E0);                      // CLT, IAT
  CAN0.watchFor(0x3E4);                      // Indicator

  isCANMode = true;  // Set communication mode indicator
  Serial.printf("CAN mode aktif. Speed: %u bps\n", getCanSpeed());
}

void canTask(void *pvParameters) {
  while (1) {
    handleCANCommunication();
    vTaskDelay(1);
  }
}

void handleCANCommunication() {
  static uint32_t lastRefresh = millis();
  uint32_t elapsed = millis() - lastRefresh;
  refreshRate = (elapsed > 0) ? (1000 / elapsed) : 0;
  lastRefresh = millis();
  unsigned long currentTime = millis();
  
  isCANMode = true;  // We're in CAN mode when this function is called
  
  if (CAN0.available()) {
    CAN_FRAME can_message;
    if (CAN0.read(can_message)) {
      // Process data based on ID
      switch (can_message.id) {
        case 0x360: {
          rpm = (can_message.data.byte[0] << 8) | can_message.data.byte[1];
          uint16_t map = (can_message.data.byte[2] << 8) | can_message.data.byte[3];
          uint16_t tps_raw = (can_message.data.byte[4] << 8) | can_message.data.byte[5];
          mapData = map / 10.0;
          tps = tps_raw / 10.0;
          break;
        }
        case 0x361: {
          uint16_t fuel_pressure = (can_message.data.byte[0] << 8) | can_message.data.byte[1];
          fp = fuel_pressure / 10 - 101.3;
          break;
        }
        case 0x368: {
          uint16_t afr_raw = (can_message.data.byte[0] << 8) | can_message.data.byte[1];
          float lambda = afr_raw / 1000.0;
          afrConv = lambda * 14.7;
          break;
        }
        case 0x369: {
          uint16_t trigger_raw = (can_message.data.byte[0] << 8) | can_message.data.byte[1];
          triggerError = trigger_raw;
          break;
        }
        case 0x370: {
          uint16_t vss_raw = (can_message.data.byte[0] << 8) | can_message.data.byte[1];
          vss = vss_raw / 10.0;
          break;
        }
        case 0x372: {
          uint16_t voltage = (can_message.data.byte[0] << 8) | can_message.data.byte[1];
          bat = voltage / 10.0;
          break;
        }
        case 0x3E0: {
          uint16_t clt_raw = (can_message.data.byte[0] << 8) | can_message.data.byte[1];
          uint16_t iat_raw = (can_message.data.byte[2] << 8) | can_message.data.byte[3];
          float clt_k = clt_raw / 10.0;
          float iat_k = iat_raw / 10.0;
          clt = clt_k - 273.15;
          iat = iat_k - 273.15;
          break;
        }
        case 0x3E4: {
          // Indicators/Status bits - Haltech CAN protocol format
          // Based on Haltech CAN Protocol documentation
          
          uint8_t byte1 = can_message.data.byte[1];
          uint8_t byte2 = can_message.data.byte[2]; 
          uint8_t byte3 = can_message.data.byte[3];
          uint8_t byte7 = can_message.data.byte[7];
          
          // Byte 1 status bits
          // 1:4 = Decel Cut Active, 1:2 = Brake Pedal Switch, 1:1 = Clutch Switch
          dfco = (byte1 & 0x10) ? true : false;           // Byte 1, bit 4 - Decel Cut Active
          
          // Byte 2 status bits  
          // 2:7 = Launch Control Active, 2:1 = Torque Reduction Active
          launch = (byte2 & 0x80) ? true : false;         // Byte 2, bit 7 - Launch Control Active
          rev = (byte2 & 0x02) ? true : false;            // Byte 2, bit 1 - Torque Reduction Active (REV limiter)
          
          // Byte 3 status bits
          // 3:5 = Air Con Request, 3:4 = Air Con Output, 3:0 = Thermo-fan 1 On
          airCon = (byte3 & 0x10) ? true : false;         // Byte 3, bit 4 - Air Con Output
          fan = (byte3 & 0x01) ? true : false;            // Byte 3, bit 0 - Thermo-fan 1 On
          
          // Byte 7 status bits
          // 7:0 = Traction Control Light
          syncStatus = (byte7 & 0x01) ? true : false;     // Using TC Light as sync indicator
          
          break;
        }
        case 0x362: {
          uint16_t adv_raw = (can_message.data.byte[4] << 8) | can_message.data.byte[5];
          adv = adv_raw / 10.0;
          break;
        }
        default:
          break;
    }
    } else {
      Serial.println("Error reading CAN message.");
    }
  }

}
