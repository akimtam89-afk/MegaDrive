#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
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
#define WIDTH 320
#define HEIGHT 240
static const char *TAG = "CYD_DISPLAY_TEST";
static spi_device_handle_t tft;

static void glyph5x7(char c, uint8_t g[5])
{
    memset(g, 0, 5);
    if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
    switch (c) {
    case 'A': { uint8_t a[5]={0x7E,0x11,0x11,0x11,0x7E}; memcpy(g,a,5); break; }
    case 'B': { uint8_t a[5]={0x7F,0x49,0x49,0x49,0x36}; memcpy(g,a,5); break; }
    case 'C': { uint8_t a[5]={0x3E,0x41,0x41,0x41,0x22}; memcpy(g,a,5); break; }
    case 'D': { uint8_t a[5]={0x7F,0x41,0x41,0x22,0x1C}; memcpy(g,a,5); break; }
    case 'E': { uint8_t a[5]={0x7F,0x49,0x49,0x49,0x41}; memcpy(g,a,5); break; }
    case 'F': { uint8_t a[5]={0x7F,0x09,0x09,0x09,0x01}; memcpy(g,a,5); break; }
    case 'G': { uint8_t a[5]={0x3E,0x41,0x49,0x49,0x7A}; memcpy(g,a,5); break; }
    case 'H': { uint8_t a[5]={0x7F,0x08,0x08,0x08,0x7F}; memcpy(g,a,5); break; }
    case 'I': { uint8_t a[5]={0x00,0x41,0x7F,0x41,0x00}; memcpy(g,a,5); break; }
    case 'J': { uint8_t a[5]={0x20,0x40,0x41,0x3F,0x01}; memcpy(g,a,5); break; }
    case 'K': { uint8_t a[5]={0x7F,0x08,0x14,0x22,0x41}; memcpy(g,a,5); break; }
    case 'L': { uint8_t a[5]={0x7F,0x40,0x40,0x40,0x40}; memcpy(g,a,5); break; }
    case 'M': { uint8_t a[5]={0x7F,0x02,0x0C,0x02,0x7F}; memcpy(g,a,5); break; }
    case 'N': { uint8_t a[5]={0x7F,0x04,0x08,0x10,0x7F}; memcpy(g,a,5); break; }
    case 'O': { uint8_t a[5]={0x3E,0x41,0x41,0x41,0x3E}; memcpy(g,a,5); break; }
    case 'P': { uint8_t a[5]={0x7F,0x09,0x09,0x09,0x06}; memcpy(g,a,5); break; }
    case 'Q': { uint8_t a[5]={0x3E,0x41,0x51,0x21,0x5E}; memcpy(g,a,5); break; }
    case 'R': { uint8_t a[5]={0x7F,0x09,0x19,0x29,0x46}; memcpy(g,a,5); break; }
    case 'S': { uint8_t a[5]={0x46,0x49,0x49,0x49,0x31}; memcpy(g,a,5); break; }
    case 'T': { uint8_t a[5]={0x01,0x01,0x7F,0x01,0x01}; memcpy(g,a,5); break; }
    case 'U': { uint8_t a[5]={0x3F,0x40,0x40,0x40,0x3F}; memcpy(g,a,5); break; }
    case 'V': { uint8_t a[5]={0x1F,0x20,0x40,0x20,0x1F}; memcpy(g,a,5); break; }
    case 'W': { uint8_t a[5]={0x3F,0x40,0x38,0x40,0x3F}; memcpy(g,a,5); break; }
    case 'X': { uint8_t a[5]={0x63,0x14,0x08,0x14,0x63}; memcpy(g,a,5); break; }
    case 'Y': { uint8_t a[5]={0x07,0x08,0x70,0x08,0x07}; memcpy(g,a,5); break; }
    case 'Z': { uint8_t a[5]={0x61,0x51,0x49,0x45,0x43}; memcpy(g,a,5); break; }
    case '0': { uint8_t a[5]={0x3E,0x51,0x49,0x45,0x3E}; memcpy(g,a,5); break; }
    case '1': { uint8_t a[5]={0x00,0x42,0x7F,0x40,0x00}; memcpy(g,a,5); break; }
    case '2': { uint8_t a[5]={0x42,0x61,0x51,0x49,0x46}; memcpy(g,a,5); break; }
    case '3': { uint8_t a[5]={0x21,0x41,0x45,0x4B,0x31}; memcpy(g,a,5); break; }
    case '4': { uint8_t a[5]={0x18,0x14,0x12,0x7F,0x10}; memcpy(g,a,5); break; }
    case '5': { uint8_t a[5]={0x27,0x45,0x45,0x45,0x39}; memcpy(g,a,5); break; }
    case '6': { uint8_t a[5]={0x3C,0x4A,0x49,0x49,0x30}; memcpy(g,a,5); break; }
    case '7': { uint8_t a[5]={0x01,0x71,0x09,0x05,0x03}; memcpy(g,a,5); break; }
    case '8': { uint8_t a[5]={0x36,0x49,0x49,0x49,0x36}; memcpy(g,a,5); break; }
    case '9': { uint8_t a[5]={0x06,0x49,0x49,0x29,0x1E}; memcpy(g,a,5); break; }
    case '-': g[0]=0x08; g[1]=0x08; g[2]=0x08; g[3]=0x08; g[4]=0x08; break;
    case '.': g[2]=0x60; break;
    case ':': g[2]=0x36; break;
    case '/': g[0]=0x20; g[1]=0x10; g[2]=0x08; g[3]=0x04; g[4]=0x02; break;
    case '(': g[1]=0x1C; g[2]=0x22; g[3]=0x41; break;
    case ')': g[1]=0x41; g[2]=0x22; g[3]=0x1C; break;
    case '_': g[0]=0x40; g[1]=0x40; g[2]=0x40; g[3]=0x40; g[4]=0x40; break;
    default: break;
    }
}

static void tft_command(uint8_t cmd)
{
    gpio_set_level(TFT_DC, 0);
    spi_transaction_t t = { .length = 8, .tx_buffer = &cmd };
    ESP_ERROR_CHECK(spi_device_polling_transmit(tft, &t));
}

static void tft_data(const uint8_t *buf, int len)
{
    gpio_set_level(TFT_DC, 1);
    spi_transaction_t t = { .length = len * 8, .tx_buffer = buf };
    ESP_ERROR_CHECK(spi_device_polling_transmit(tft, &t));
}

static void tft_data8(uint8_t value) { tft_data(&value, 1); }

static void set_window(int x0, int y0, int x1, int y1)
{
    uint8_t b[4];
    tft_command(0x2A);
    b[0]=x0>>8; b[1]=x0; b[2]=x1>>8; b[3]=x1; tft_data(b,4);
    tft_command(0x2B);
    b[0]=y0>>8; b[1]=y0; b[2]=y1>>8; b[3]=y1; tft_data(b,4);
    tft_command(0x2C);
}

static void fill_rect(int x, int y, int w, int h, uint16_t color)
{
    if (x<0 || y<0 || x+w>WIDTH || y+h>HEIGHT || w<=0 || h<=0) return;
    uint8_t line[WIDTH*2];
    for (int i=0;i<w;i++) { line[2*i]=color>>8; line[2*i+1]=color&0xFF; }
    set_window(x,y,x+w-1,y+h-1);
    gpio_set_level(TFT_DC,1);
    for (int row=0;row<h;row++) {
        spi_transaction_t t={.length=w*16,.tx_buffer=line};
        ESP_ERROR_CHECK(spi_device_polling_transmit(tft,&t));
    }
}

static void draw_text(int x, int y, const char *s, uint16_t fg, uint16_t bg)
{
    uint8_t rowbuf[WIDTH*2];
    int n=(int)strlen(s);
    int w=n*6;
    if (w>WIDTH-x) w=WIDTH-x;
    if (w<=0 || y<0 || y+7>=HEIGHT) return;
    set_window(x,y,x+w-1,y+7);
    gpio_set_level(TFT_DC,1);
    for (int py=0;py<8;py++) {
        for (int px=0;px<w;px++) {
            int ci=px/6, cx=px%6;
            uint8_t g[5]={0};
            if (ci<n && cx<5) glyph5x7(s[ci],g);
            bool on=(ci<n && cx<5 && py<7 && ((g[cx]>>py)&1));
            uint16_t c=on?fg:bg;
            rowbuf[2*px]=c>>8; rowbuf[2*px+1]=c&0xFF;
        }
        tft_data(rowbuf,w*2);
    }
}

static void init_tft(void)
{
    gpio_config_t io={.pin_bit_mask=(1ULL<<TFT_DC)|(1ULL<<TFT_BL),.mode=GPIO_MODE_OUTPUT};
    ESP_ERROR_CHECK(gpio_config(&io));
    gpio_set_level(TFT_BL,1);
    spi_bus_config_t bus={.mosi_io_num=TFT_MOSI,.miso_io_num=-1,.sclk_io_num=TFT_SCLK,
        .quadwp_io_num=-1,.quadhd_io_num=-1,.max_transfer_sz=WIDTH*HEIGHT*2};
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST,&bus,SPI_DMA_CH_AUTO));
    spi_device_interface_config_t dev={.clock_speed_hz=40000000,.mode=0,.spics_io_num=TFT_CS,.queue_size=1};
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST,&dev,&tft));
    vTaskDelay(pdMS_TO_TICKS(100));
    tft_command(0x01); vTaskDelay(pdMS_TO_TICKS(150));
    tft_command(0x11); vTaskDelay(pdMS_TO_TICKS(120));
    tft_command(0x3A); tft_data8(0x55);
    tft_command(0x36); tft_data8(0x68); /* Landscape, upright, not mirrored. */
    tft_command(0x29); vTaskDelay(pdMS_TO_TICKS(100));
}

static void fill_rect(int x, int y, int w, int h, uint16_t color)
{
    if (x<0 || y<0 || x+w>WIDTH || y+h>HEIGHT || w<=0 || h<=0) return;
    uint8_t line[WIDTH*2];
    for (int i=0;i<w;i++) { line[2*i]=color>>8; line[2*i+1]=color&0xFF; }
    set_window(x,y,x+w-1,y+h-1);
    gpio_set_level(TFT_DC,1);
    for (int row=0;row<h;row++) {
        spi_transaction_t t={.length=w*16,.tx_buffer=line};
        ESP_ERROR_CHECK(spi_device_polling_transmit(tft,&t));
    }
}

static void draw_text(int x, int y, const char *s, uint16_t fg, uint16_t bg)
{
    uint8_t rowbuf[WIDTH*2];
    int n=(int)strlen(s);
    int w=n*6;
    if (w>WIDTH-x) w=WIDTH-x;
    if (w<=0 || y<0 || y+7>=HEIGHT) return;
    set_window(x,y,x+w-1,y+7);
    gpio_set_level(TFT_DC,1);
    for (int py=0;py<8;py++) {
        for (int px=0;px<w;px++) {
            int ci=px/6, cx=px%6;
            uint8_t g[5]={0};
            if (ci<n && cx<5) glyph5x7(s[ci],g);
            bool on=(ci<n && cx<5 && py<7 && ((g[cx]>>py)&1));
            uint16_t c=on?fg:bg;
            rowbuf[2*px]=c>>8; rowbuf[2*px+1]=c&0xFF;
        }
        tft_data(rowbuf,w*2);
    }
}

static void init_tft(void)
{
    gpio_config_t io={.pin_bit_mask=(1ULL<<TFT_DC)|(1ULL<<TFT_BL),.mode=GPIO_MODE_OUTPUT};
    ESP_ERROR_CHECK(gpio_config(&io));
    gpio_set_level(TFT_BL,1);
    spi_bus_config_t bus={.mosi_io_num=TFT_MOSI,.miso_io_num=-1,.sclk_io_num=TFT_SCLK,
        .quadwp_io_num=-1,.quadhd_io_num=-1,.max_transfer_sz=WIDTH*HEIGHT*2};
    ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST,&bus,SPI_DMA_CH_AUTO));
    spi_device_interface_config_t dev={.clock_speed_hz=40000000,.mode=0,.spics_io_num=TFT_CS,.queue_size=1};
    ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST,&dev,&tft));
    vTaskDelay(pdMS_TO_TICKS(100));
    tft_command(0x01); vTaskDelay(pdMS_TO_TICKS(150));
    tft_command(0x11); vTaskDelay(pdMS_TO_TICKS(120));
    tft_command(0x3A); tft_data8(0x55);
    tft_command(0x36); tft_data8(0x68); /* Landscape, upright, not mirrored. */
    tft_command(0x29); vTaskDelay(pdMS_TO_TICKS(100));
}

void app_main(void)
{
    ESP_LOGI(TAG, "CYD ILI9341 display test starting");
    init_tft();

    fill_rect(0,0,WIDTH,HEIGHT,0x0841);
    fill_rect(0,0,WIDTH,36,0x001F);
    draw_text(12,14,"DENDY / NES",0xFFFF,0x001F);
    draw_text(12,58,"CYD DISPLAY TEST",0x07E0,0x0841);
    draw_text(12,82,"ILI9341 320 X 240",0xFFFF,0x0841);

    /* Color bars verify RGB565 order and full-screen addressing. */
    fill_rect(16,122,44,24,0xF800);
    fill_rect(68,122,44,24,0x07E0);
    fill_rect(120,122,44,24,0x001F);
    fill_rect(172,122,44,24,0xFFFF);
    fill_rect(224,122,44,24,0xFFE0);
    draw_text(16,164,"RED GREEN BLUE WHITE YELLOW",0xFFFF,0x0841);
    draw_text(16,198,"DISPLAY OK - TOUCH NEXT",0x07E0,0x0841);
    ESP_LOGI(TAG, "Display test pattern drawn");
    while (1) vTaskDelay(pdMS_TO_TICKS(1000));
}
