
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC   2
#define TFT_BL   21

#define WIDTH  320
#define HEIGHT 240

static spi_device_handle_t tft;

static void command(uint8_t cmd)
{
    gpio_set_level(TFT_DC, 0);
    spi_transaction_t t = {
        .length = 8,
        .tx_buffer = &cmd
    };
    spi_device_polling_transmit(tft, &t);
}

static void data(const uint8_t *buf, int len)
{
    gpio_set_level(TFT_DC, 1);
    spi_transaction_t t = {
        .length = len * 8,
        .tx_buffer = buf
    };
    spi_device_polling_transmit(tft, &t);
}

static void data8(uint8_t value)
{
    data(&value, 1);
}

static void set_window(int x0, int y0, int x1, int y1)
{
    uint8_t b[4];

    command(0x2A);
    b[0] = x0 >> 8; b[1] = x0;
    b[2] = x1 >> 8; b[3] = x1;
    data(b, 4);

    command(0x2B);
    b[0] = y0 >> 8; b[1] = y0;
    b[2] = y1 >> 8; b[3] = y1;
    data(b, 4);

    command(0x2C);
}

static void fill_rect(int x, int y, int w, int h, uint16_t color)
{
    if (x < 0 || y < 0 || x + w > WIDTH || y + h > HEIGHT)
        return;

    set_window(x, y, x + w - 1, y + h - 1);

    uint8_t line[WIDTH * 2];

    for (int i = 0; i < w; i++) {
        line[i * 2] = color >> 8;
        line[i * 2 + 1] = color & 0xFF;
    }

    gpio_set_level(TFT_DC, 1);

    for (int row = 0; row < h; row++) {
        spi_transaction_t t = {
            .length = w * 16,
            .tx_buffer = line
        };
        spi_device_polling_transmit(tft, &t);
    }
}

static void init_tft(void)
{
    gpio_config_t io = {
        .pin_bit_mask = (1ULL << TFT_DC) | (1ULL << TFT_BL),
        .mode = GPIO_MODE_OUTPUT
    };
    gpio_config(&io);

    gpio_set_level(TFT_BL, 1);

    spi_bus_config_t bus = {
        .mosi_io_num = TFT_MOSI,
        .miso_io_num = -1,
        .sclk_io_num = TFT_SCLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = WIDTH * HEIGHT * 2
    };

    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST, &bus, SPI_DMA_CH_AUTO));

    spi_device_interface_config_t dev = {
        .clock_speed_hz = 40000000,
        .mode = 0,
        .spics_io_num = TFT_CS,
        .queue_size = 1
    };

    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST, &dev, &tft));

    vTaskDelay(pdMS_TO_TICKS(100));

    command(0x01);
    vTaskDelay(pdMS_TO_TICKS(150));

    command(0x11);
    vTaskDelay(pdMS_TO_TICKS(120));

    command(0x3A);
    data8(0x55);

    command(0x36);
    data8(0x28);

    command(0x29);
    vTaskDelay(pdMS_TO_TICKS(100));
}

void app_main(void)
{
    ESP_LOGI("MEGADRIVE", "Graphics test starting");

    init_tft();

    fill_rect(0, 0, WIDTH, HEIGHT, 0x0841);

    for (int x = 0; x < WIDTH; x += 40) {
        fill_rect(x, 0, 2, HEIGHT, 0x2104);
    }

    for (int y = 0; y < HEIGHT; y += 40) {
        fill_rect(0, y, WIDTH, 2, 0x2104);
    }

    int x = 0;
    int direction = 1;

    while (1) {
        fill_rect(x, 100, 24, 24, 0x0841);

        x += 5 * direction;

        if (x >= WIDTH - 24 || x <= 0)
            direction = -direction;

        fill_rect(x, 100, 24, 24, 0xF800);

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
