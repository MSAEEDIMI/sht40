#ifndef _sht40_h_
#define _sht40_h_


#define SHT40_ADDR  0x44
#define SHT40_CMD   0xFD

int SHT40_is_conected();
void SHT40_SoftReset();
float SHT40_GetTemperature();
float SHT40_GetHumidity();

#endif