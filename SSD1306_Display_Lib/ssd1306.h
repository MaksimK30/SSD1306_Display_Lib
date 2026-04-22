#ifndef SSD1306_H
#define SSD1306_H

#include "ssd1306_conf.h"
//#include "ssd1306_icons.h"

#ifdef STM32F4
#include "stm32F4xx_hal.h"
#endif

#ifdef SSD1306_X_OFFSET
#define SSD1306_X_OFFSET_LOWER (SSD1306_X_OFFSET & 0x0F)
#define SSD1306_X_OFFSET_UPPER ((SSD1306_X_OFFSET >> 4) & 0x07)
#else
#define SSD1306_X_OFFSET_LOWER 0
#define SSD1306_X_OFFSET_UPPER 0
#endif

#include "ssd1306_fonts.h"

#ifdef SSD1306_USE_I2C
extern I@C_HandleTypeDef SSD1306_I2C_PORT;
#elif defined SSD1306_USE_SPI
extern SPI_HandleTypeDef SSD1306_SPI_PORT;
#else 
#error "You should define SSD1306_USE_I2C or SSD1306_USE_SPI"
#endif

//enum for screen colors
typedef enum {
	Black = 0x00, //Pixel is off
	White = 0x01 //Pixel is on
} SSD1306_COLOR;

typedef enum {
	SSD1306_OK = 0x00,
	SSD1306_ERR = 0x01 // Generic error
} SSD1306_Error_t;

//struct for screen transformations
typedef struct {
	uint16_t CurrentX;
	uint16_t CurrentY;
	uint8_t Initialized;
	uint8_t DisplayOn;
} SSD1306_t;

typedef struct {
	uint8_t x;
	uint8_t y;
} SSD1306_VERTEX;

//Procedure signatures
void ssd1306_Init(void);
void ssd1306_Fill(SSD1306_COLOR color);
void ssd1306_UpdateScreen(void);
void ssd1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color);
char ssd1306_WriteChar(char ch, FontDef font, SSD1306_COLOR color);
char ssd1306_WriteString(char *str, FontDef font, SSD1306_COLOR color);
void ssd1306_SetCursor(uint8_t x, uint8_t y);
void ssd1306_Line(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, SSD1306_COLOR color);
void ssd1306_DrawArc(uint8_t x, uint8_t y, uint8_t radius, uint16_t start_angle, uint16_t sweep, SSD1306_COLOR color);
void ssd1306_DrawCircle(uint8_t par_x, uint8_t par_y, uint8_t par_r, SSD1306_COLOR color);
void ssd1306_Polyline(const SSD1306_VERTEX *par_vertex, uint16_t par_size, SSD1306_COLOR color);
void ssd1306_DrawRectangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, SSD1306_COLOR color);
void ssd1306_DrawRectangleFill(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, SSD1306_COLOR color);
void ssd1306_DrawBitmap(uint8_t x, uint8_t y, const unsigned char* bitmap, uint8_t w, uint8_t h, SSD1306_COLOR color);
void ssd1306_SetContrast(const uint8_t value);
void ssd1306_SetDisplayOn(const uint8_t on);
uint8_t ssd1306_GetDisplayOn(void);
void ssd1306_Reset(void);
void ssd1306_WriteCommand(uint8_t byte);
void ssd1306_WriteData(uint8_t *buffer, size_t buff_size);
SSD1306_Error_t ssd1306_FillBuffer(uint8_t *buf, uint32_t len);

#endif //SSD1306_H
