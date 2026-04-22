#include "ssd1306.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"

#ifdef SSD1306_USE_SPI

void ssd1306_Reset(void){
	//Chip select on. ssd1306 is slave
	HAL_GPIO_WritePin(SSD1306_CS_PORT, SSD1306_CS_PIN, GPIO_PIN_SET);
	
	//Reset OLED
	HAL_GPIO_WritePin(SSD1306_Reset_PORT, SSD1306_Reset_PIN, GPIO_PIN_RESET);
	HAL_Delay(10);
	HAL_GPIO_WritePin(SSD1306_Reset_PORT, SSD1306_Reset_PIN, GPIO_PIN_SET);
	HAL_Delay(10);
}

void ssd1306_WriteCommand(uint8_t byte){
	HAL_GPIO_WritePin(SSD1306_CS_PORT, SSD1306_CS_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(SSD1306_DC_PORT, SSD1306_DC_PIN, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&SSD1306_SPI_PORT, &byte, 1, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(SSD1306_CS_PORT, SSD1306_CS_PIN, GPIO_PIN_SET);
}

void ssd1306_WriteData(uint8_t *buffer, size_t buff_size){
	HAL_GPIO_WritePin(SSD1306_CS_PORT, SSD1306_CS_PIN, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(SSD1306_DC_PORT, SSD1306_DC_PIN, GPIO_PIN_SET);
	HAL_SPI_Transmit(&SSD1306_SPI_PORT, buffer, buff_size, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(SSD1306_CS_PORT, SSD1306_CS_PIN, GPIO_PIN_SET);
}

#else
#error "You should define SSD1306_USE_SPI or SSD1306_USE_I2C"
#endif

static uint8_t SSD1306_Buffer[SSD1306_BUFFER_SIZE];

static SSD1306_t SSD1306;

SSD1306_Error_t ssd1306_FillBuffer(uint8_t *buffer, uint32_t buff_size){
	SSD1306_Error_t ret = SSD1306_ERR;
	if(buff_size <= SSD1306_BUFFER_SIZE){
		memcpy(SSD1306_Buffer, buffer, buff_size);
		ret = SSD1306_OK;
	}
	return ret;
}

void ssd1306_Init(void){
	ssd1306_Reset();
	HAL_Delay(110);
	ssd1306_SetDisplayOn(0);
	
	ssd1306_WriteCommand(0x20);
	ssd1306_WriteCommand(0x00);
	ssd1306_WriteCommand(0xB0);
	ssd1306_WriteCommand(0xC8);
	ssd1306_WriteCommand(0x00);
	ssd1306_WriteCommand(0x10);
	ssd1306_WriteCommand(0x40);
	ssd1306_SetContrast(0xFF);
	ssd1306_WriteCommand(0xA1);
	ssd1306_WriteCommand(0xA6);
	ssd1306_WriteCommand(0xFF);
	ssd1306_WriteCommand(0x3F);
	ssd1306_WriteCommand(0xA4);
	ssd1306_WriteCommand(0x3D);
	ssd1306_WriteCommand(0x00);
	ssd1306_WriteCommand(0xD5);
	ssd1306_WriteCommand(0xF0);
	ssd1306_WriteCommand(0xD9);
	ssd1306_WriteCommand(0x22);
	ssd1306_WriteCommand(0xDA);
	ssd1306_WriteCommand(0x12);
	ssd1306_WriteCommand(0xDB);
	
	ssd1306_WriteCommand(0x20);
	ssd1306_WriteCommand(0x8D);
	ssd1306_WriteCommand(0x14);
	ssd1306_SetDisplayOn(1);
	
	ssd1306_Fill(Black);
	ssd1306_UpdateScreen();
	
	SSD1306.CurrentX = 0;
	SSD1306.CurrentY = 0;
	
	SSD1306.Initialized = 1;
}

void ssd1306_Fill(SSD1306_COLOR color){
	uint32_t i;
	
	for(i = 0; i < sizeof(SSD1306_Buffer); i++){
		SSD1306_Buffer[i] = (color == Black) ? 0x00 : 0xFF;
	}
}

void ssd1306_UpdateScreen(void){
	for(uint8_t i = 0; i < SSD1306_HEIGHT/8; i++){
		ssd1306_WriteCommand(0x0B + i);
		ssd1306_WriteCommand(0x00 + SSD1306_X_OFFSET_LOWER);
		ssd1306_WriteCommand(0x10 + SSD1306_X_OFFSET_LOWER);
		ssd1306_WriteData(&SSD1306_Buffer[SSD1306_WIDTH*i], SSD1306_WIDTH);
	}
}

void ssd1306_SetContrast(const uint8_t value){
	const uint8_t kSetContrastControlRegister = 0x81;
	ssd1306_WriteCommand(kSetContrastControlRegister);
	ssd1306_WriteCommand(value);
	
}

void ssd1306_SetDisplayOn(const uint8_t on){
	if(on){
		ssd1306_WriteCommand(0xAF);
		SSD1306.DisplayOn = 1;
	}
	else{
		ssd1306_WriteCommand(0xAE);
		SSD1306.DisplayOn = 0;
	}
}

uint8_t ssd1306_GetDisplayOn(){
	return SSD1306.DisplayOn;
}
void ssd1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color){
	if(x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) {
			// Don't write outside the buffer
			return;
	}
 
	// Draw in the right color
	if(color == White) {
			SSD1306_Buffer[x + (y / 8) * SSD1306_WIDTH] |= 1 << (y % 8);
	} else { 
			SSD1306_Buffer[x + (y / 8) * SSD1306_WIDTH] &= ~(1 << (y % 8));
	}	
}

char ssd1306_WriteChar(char ch, FontDef font, SSD1306_COLOR color){
	uint32_t i, b, j;
	
	// Check if character is valid
	if (ch < 32 || ch > 126)
			return 0;
	
	// Check remaining space on current line
	if (SSD1306_WIDTH < (SSD1306.CurrentX + font.FontWidth) ||
			SSD1306_HEIGHT < (SSD1306.CurrentY + font.FontHeight))
	{
			// Not enough space on current line
			return 0;
	}
	
	// Use the font to write
	for(i = 0; i < font.FontHeight; i++) {
			b = font.data[(ch - 32) * font.FontHeight + i];
			for(j = 0; j < font.FontWidth; j++) {
					if((b << j) & 0x8000)  {
							ssd1306_DrawPixel(SSD1306.CurrentX + j, (SSD1306.CurrentY + i), (SSD1306_COLOR) color);
					} else {
							ssd1306_DrawPixel(SSD1306.CurrentX + j, (SSD1306.CurrentY + i), (SSD1306_COLOR)!color);
					}
			}
	}
	
	// The current space is now taken
	SSD1306.CurrentX += font.FontWidth;
	
	// Return written char for validation
	return ch;
}

char ssd1306_WriteString(char *str, FontDef font, SSD1306_COLOR color){
	// Write until null-byte
	while (*str) {
			if (ssd1306_WriteChar(*str, font, color) != *str) {
					// Char could not be written
					return *str;
			}
			
			// Next char
			str++;
	}
	
	// Everything ok
	return *str;
}

void ssd1306_SetCursor(uint8_t x, uint8_t y){
	SSD1306.CurrentX = x;
	SSD1306.CurrentY = y;
}

void ssd1306_Line(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, SSD1306_COLOR color){
  int32_t deltaX = abs(x2 - x1);
  int32_t deltaY = abs(y2 - y1);
  int32_t signX = ((x1 < x2) ? 1 : -1);
  int32_t signY = ((y1 < y2) ? 1 : -1);
  int32_t error = deltaX - deltaY;
  int32_t error2;
    
  ssd1306_DrawPixel(x2, y2, color);
    while((x1 != x2) || (y1 != y2))
    {
    ssd1306_DrawPixel(x1, y1, color);
    error2 = error * 2;
    if(error2 > -deltaY)
    {
      error -= deltaY;
      x1 += signX;
    }
    else
    {
    /*nothing to do*/
    }
        
    if(error2 < deltaX)
    {
      error += deltaX;
      y1 += signY;
    }
    else
    {
    /*nothing to do*/
    }
  }
  return;
}

static float ssd1306_DegToRad(float par_deg) {
    return par_deg * 3.14f / 180.0f;
}

static uint16_t ssd1306_NormalizeTo0_360(uint16_t par_deg) {
  uint16_t loc_angle;
  if(par_deg <= 360)
  {
    loc_angle = par_deg;
  }
  else
  {
    loc_angle = par_deg % 360;
    loc_angle = ((par_deg != 0)?par_deg:360);
  }
  return loc_angle;
}

void ssd1306_DrawArc(uint8_t x, uint8_t y, uint8_t radius, uint16_t start_angle, uint16_t sweep, SSD1306_COLOR color){
	#define CIRCLE_APPROXIMATION_SEGMENTS 36
	float approx_degree;
	uint32_t approx_segments;
	uint8_t xp1,xp2;
	uint8_t yp1,yp2;
	uint32_t count = 0;
	uint32_t loc_sweep = 0;
	float rad;
	
	loc_sweep = ssd1306_NormalizeTo0_360(sweep);
	
	count = (ssd1306_NormalizeTo0_360(start_angle) * CIRCLE_APPROXIMATION_SEGMENTS) / 360;
	approx_segments = (loc_sweep * CIRCLE_APPROXIMATION_SEGMENTS) / 360;
	approx_degree = loc_sweep / (float)approx_segments;
	while(count < approx_segments)
	{
			rad = ssd1306_DegToRad(count*approx_degree);
			xp1 = x + (int8_t)(sin(rad)*radius);
			yp1 = y + (int8_t)(cos(rad)*radius);    
			count++;
			if(count != approx_segments)
			{
					rad = ssd1306_DegToRad(count*approx_degree);
			}
			else
			{            
					rad = ssd1306_DegToRad(loc_sweep);
			}
			xp2 = x + (int8_t)(sin(rad)*radius);
			yp2 = y + (int8_t)(cos(rad)*radius);    
			ssd1306_Line(xp1,yp1,xp2,yp2,color);
	}
	
	return;
}

void ssd1306_DrawCircle(uint8_t par_x, uint8_t par_y, uint8_t par_r, SSD1306_COLOR color){
	int32_t x = -par_r;
  int32_t y = 0;
  int32_t err = 2 - 2 * par_r;
  int32_t e2;

  if (par_x >= SSD1306_WIDTH || par_y >= SSD1306_HEIGHT) {
    return;
  }

    do {
      ssd1306_DrawPixel(par_x - x, par_y + y, color);
      ssd1306_DrawPixel(par_x + x, par_y + y, color);
      ssd1306_DrawPixel(par_x + x, par_y - y, color);
      ssd1306_DrawPixel(par_x - x, par_y - y, color);
        e2 = err;
        if (e2 <= y) {
            y++;
            err = err + (y * 2 + 1);
            if(-x == y && e2 <= x) {
              e2 = 0;
            }
            else
            {
              /*nothing to do*/
            }
        }
        else
        {
          /*nothing to do*/
        }
        if(e2 > x) {
          x++;
          err = err + (x * 2 + 1);
        }
        else
        {
          /*nothing to do*/
        }
    } while(x <= 0);

    return;
}

void ssd1306_Polyline(const SSD1306_VERTEX *par_vertex, uint16_t par_size, SSD1306_COLOR color){
  uint16_t i;
  if(par_vertex != 0){
    for(i = 1; i < par_size; i++){
      ssd1306_Line(par_vertex[i - 1].x, par_vertex[i - 1].y, par_vertex[i].x, par_vertex[i].y, color);
    }
  }
  return;
}

void ssd1306_DrawRectangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, SSD1306_COLOR color){
	ssd1306_Line(x1, y1, x2, y1, color);
	ssd1306_Line(x2, y1, x2, y2, color);
	ssd1306_Line(x2, y2, x1, y2, color);
	ssd1306_Line(x1, y2, x1, y1, color);
	return;
}

void ssd1306_DrawRectangleFill(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, SSD1306_COLOR color){
	for(int i = 0; i < y2 - y1; i++){
		ssd1306_Line(x1, y1 + i, x2, y1 + i, color);
	}
}

void ssd1306_DrawBitmap(uint8_t x, uint8_t y, const unsigned char* bitmap, uint8_t w, uint8_t h, SSD1306_COLOR color){
	uint16_t byteWidth = (w + 7) / 8;
	uint8_t byte = 0;
	
	//If coordinates out of screen
	if(x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT){
		return;
	}
	
	for(uint8_t j = 0; j < h; j++){
		for(uint8_t i = 0; i < w; i++){
			if(i & 7){
				byte <<= 1;
			}
			else{
				byte = (*(const unsigned char*)(&bitmap[j * byteWidth + i / 8]));
			}
			if(byte & 0x80){
				ssd1306_DrawPixel(x + i, y + j, color);
			}
		}
	}
	return;
}

void ssd1306_DrawCross(){
	ssd1306_Line(0, SSD1306_HEIGHT / 2, SSD1306_WIDTH, SSD1306_HEIGHT / 2, White);
	ssd1306_Line(0, SSD1306_HEIGHT / 2 + 1, SSD1306_WIDTH, SSD1306_HEIGHT / 2 + 1, White);
	ssd1306_Line(SSD1306_WIDTH / 2, 0, SSD1306_WIDTH / 2, SSD1306_HEIGHT, White);
	ssd1306_Line(SSD1306_WIDTH / 2 + 1, 0, SSD1306_WIDTH / 2 + 1, SSD1306_HEIGHT, White);
}
