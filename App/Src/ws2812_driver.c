#include <stdlib.h>
#include <string.h>
#include "main.h"
#include "ws2812_driver.h"

// Number of zero bytes to send to latch the values into the pixels
// Approx 1.2us per byte
// some chips apparently need 300+
#define LATCH_BYTE_COUNT 50

/* A buffer with enough bytes for one RGB pixel
   Each byte is a single bit on the wire.  Using the SPI
   peripheral to send.
   We've configured the SPI peripheral for 5Mbps and 6 bit
   transfers.  That means 6 bits take 1.2us.
   A byte containing 0x3c will make 0.8us high then 0.4us low (a 1 in WS2812 terms)
   A byte containing 0x30 will make 0.4us high then 0.8us low (a 0 in WS2812 terms)
*/
uint8_t pixel_buffer[24 * 61];

const uint8_t blank_frame[20 * 50] = {0};
volatile int frame_ready = 0;
volatile int frame_idx = 0;

void ws2812_isr(void)
{
    while (LL_SPI_IsActiveFlag_TXP(SPI1))
    {
        if (frame_ready)
        {
            if (frame_idx < sizeof(pixel_buffer))
            {
                LL_SPI_TransmitData8(SPI1, pixel_buffer[frame_idx++]);
            }
            else if (frame_idx < sizeof(pixel_buffer) + LATCH_BYTE_COUNT)
            {
                LL_SPI_TransmitData8(SPI1, 0);
                frame_idx++;
            }
            else
            {
                LL_SPI_TransmitData8(SPI1, 0);
                frame_idx = 0;
                frame_ready = 0;
            }
        }
        else
        {
            LL_SPI_TransmitData8(SPI1, 0);
        }
    }
}

void ws2812_start(void)
{
    LL_SPI_Enable(SPI1);
    // SPI1->CR1 |= SPI_CR1_SPE;
    // SPI1->IER |= SPI_IER_TXPIE;
    LL_SPI_EnableIT_TXP(SPI1);
    // stuff the FIFO to start with
    while(LL_SPI_IsActiveFlag_TXP(SPI1))
    {
        LL_SPI_TransmitData8(SPI1, 0);
    }
    LL_SPI_StartMasterTransfer(SPI1);
    // SPI1->CR1 |= SPI_CR1_CSTART;
}

void ws2812_show_pattern(uint8_t *rgb_values, size_t pixels)
{
    while (frame_ready) {;} // wait for the last transmit to complete
    for(size_t pixel = 0; pixel < pixels; pixel++)
    {
        // red
        uint8_t red = rgb_values[pixel * 3];
        for (size_t bit = 0; bit < 8; bit++)
        {
            if (red & (1 << (7 - bit)))
            {
                pixel_buffer[24 * pixel + 8 + bit] = 0x3c;
            }
            else
            {
                pixel_buffer[24 * pixel + 8 + bit] = 0x30;
            }
        }
        uint8_t green = rgb_values[pixel*3+1];
        for (size_t bit = 0; bit < 8; bit++)
        {
            if (green & (1 << (7 - bit)))
            {
                pixel_buffer[24 * pixel + bit] = 0x3c;
            }
            else
            {
                pixel_buffer[24 * pixel + bit] = 0x30;
            }
        }
        uint8_t blue = rgb_values[pixel*3+2];
        for (size_t bit = 0; bit < 8; bit++)
        {
            if (blue & (1 << (7 - bit)))
            {
                pixel_buffer[24 * pixel + 16 + bit] = 0x3c;
            }
            else
            {
                pixel_buffer[24 * pixel + 16 + bit] = 0x30;
            }
        }
    }
    frame_ready = 1;
}
