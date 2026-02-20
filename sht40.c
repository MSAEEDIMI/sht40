#include "sht40.h"

unsigned char row[6];
unsigned int raw_temp;
unsigned int raw_hum;


int SHT40_is_conected(){
    I2C1_Start();
    if(I2C1_Wr(SHT40_ADDR << 1)){
         I2C1_Stop();
         return 0;
    }
    I2C1_Stop();
    return 1;
}


void SHT40_SoftReset() {
    I2C1_Start();
    I2C1_Wr(SHT40_ADDR << 1);
    I2C1_Wr(0x94);
    I2C1_Stop();
    Delay_ms(20);
}


void SHT40_ReadRaw() {

    I2C1_Start();
    I2C1_Wr(SHT40_ADDR << 1);
    I2C1_Wr(SHT40_CMD);
    I2C1_Stop();

    Delay_ms(10);

    I2C1_Start();
    I2C1_Wr((SHT40_ADDR << 1) | 1);

    row[0] = I2C1_Rd(1);
    row[1] = I2C1_Rd(1);
    row[2] = I2C1_Rd(1);
    row[3] = I2C1_Rd(1);
    row[4] = I2C1_Rd(1);
    row[5] = I2C1_Rd(0);

    I2C1_Stop();

    raw_temp = ((unsigned int)row[0] << 8) | row[1];
    raw_hum  = ((unsigned int)row[3] << 8) | row[4];
}


float SHT40_GetTemperature() {
    SHT40_ReadRaw();
    return -45.0 + (175.0 * raw_temp) / 65535.0;
}


float SHT40_GetHumidity() {
    float hum;

    SHT40_ReadRaw();

    hum = -6.0 + (125.0 * raw_hum) / 65535.0;

    if (hum > 100.0) hum = 100.0;
    if (hum < 0.0)   hum = 0.0;

    return hum;
}
