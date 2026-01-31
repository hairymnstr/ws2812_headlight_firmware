#ifndef _WS2812_DRIVER_H
#define _WS2812_DRIVER_H 1

void ws2812_isr(void);
void ws2812_start(void);
void ws2812_show_pattern(uint8_t *rgb_values, size_t pixels);

#endif /* ifndef _WS2812_DRIVER_H */
