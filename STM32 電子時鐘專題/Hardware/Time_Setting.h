#ifndef __TIME_SETTING_H__
#define __TIME_SETTING_H__

uint16_t GetMaxDay(uint16_t mon,uint16_t year);
void TimeSetting(uint8_t *SettingMode,uint8_t KeyNum,uint16_t *hr,uint16_t *min,volatile uint16_t *sec,uint16_t *am_pm,uint16_t *day,uint16_t *mon,uint16_t *year);

#endif
