
#include "agv_i2cScanner.h"
#include <Wire.h>
#include "agv_globals.h"
#include "utils/agv_logging.h"



agv_i2cInfo_t i2cInfo;

bool agv_i2c_isExistingAddress(uint8_t i2c_address) {

     Wire.begin();
     Wire.beginTransmission(i2c_address);
     return Wire.endTransmission() ? false : true;
}

void agv_i2c_scanForDevices()
{

  i2cInfo.devicesFound =0;
  for(uint8_t address = 1; address < 127; address++ )
  {
     if(agv_i2c_isExistingAddress(address))
     {
        i2cInfo.i2cAddressList[i2cInfo.devicesFound] = address;
        i2cInfo.devicesFound++;
     }
      if(i2cInfo.devicesFound == I2C_ADDRESSBUFFERSIZE)
         break;
  }

}


void agv_i2c_printDevices() {
    agv_i2c_scanForDevices();  // Ruft die Scan-Funktion auf, um die Geräte zu finden

    if (i2cInfo.devicesFound == 0) {
        logger::info("I2C", "No I2C devices found");
    } else {
        for (uint8_t i = 0; i < i2cInfo.devicesFound; i++) {
            uint8_t address = i2cInfo.i2cAddressList[i];
            String addrStr = "Dev ";
            if (i < 9) {
                addrStr += "0";
            }
            addrStr += String(i + 1) + ". addr= " + String(address, DEC) + ", 0x" + String(address, HEX);
            logger::info("I2C", addrStr);
        }
    }
}