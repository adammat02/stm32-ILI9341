/* vim: set ai et ts=4 sw=4: */
#include "ili9341.h"
#include "stm32g4xx_hal.h"

// #define BUFF_SIZE
//   ((ILI9341_WIDTH >= ILI9341_HEIGHT) ? ILI9341_WIDTH : ILI9341_HEIGHT)
#define BUFF_SIZE ((ILI9341_WIDTH * ILI9341_HEIGHT)/10)

static uint16_t line_buffer[BUFF_SIZE];

static void ILI9341_Select() {
  HAL_GPIO_WritePin(ILI9341_CS_GPIO_Port, ILI9341_CS_Pin, GPIO_PIN_RESET);
}

void ILI9341_Unselect() {
  HAL_GPIO_WritePin(ILI9341_CS_GPIO_Port, ILI9341_CS_Pin, GPIO_PIN_SET);
}

static void ILI9341_Reset() {
  HAL_GPIO_WritePin(ILI9341_RES_GPIO_Port, ILI9341_RES_Pin, GPIO_PIN_RESET);
  HAL_Delay(5);
  HAL_GPIO_WritePin(ILI9341_RES_GPIO_Port, ILI9341_RES_Pin, GPIO_PIN_SET);
}

static void ILI9341_WriteCommand(uint8_t cmd) {
  HAL_GPIO_WritePin(ILI9341_DC_GPIO_Port, ILI9341_DC_Pin, GPIO_PIN_RESET);
  HAL_SPI_Transmit(&ILI9341_SPI_PORT, &cmd, sizeof(cmd), HAL_MAX_DELAY);
  HAL_GPIO_WritePin(ILI9341_DC_GPIO_Port, ILI9341_DC_Pin, GPIO_PIN_SET);
}

static void ILI9341_WriteData(uint8_t *buff, size_t buff_size) {
  HAL_SPI_Transmit(&ILI9341_SPI_PORT, buff, buff_size, HAL_MAX_DELAY);
}

static void ILI9341_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1,
                                     uint16_t y1) {
  // column address set
  ILI9341_WriteCommand(0x2A); // CASET
  {
    uint8_t data[] = {(x0 >> 8) & 0xFF, x0 & 0xFF, (x1 >> 8) & 0xFF, x1 & 0xFF};
    ILI9341_WriteData(data, sizeof(data));
  }

  // row address set
  ILI9341_WriteCommand(0x2B); // RASET
  {
    uint8_t data[] = {(y0 >> 8) & 0xFF, y0 & 0xFF, (y1 >> 8) & 0xFF, y1 & 0xFF};
    ILI9341_WriteData(data, sizeof(data));
  }

  // write to RAM
  ILI9341_WriteCommand(0x2C); // RAMWR
}

void ILI9341_Init() {
  ILI9341_Select();
  ILI9341_Reset();

  // command list is based on https://github.com/martnak/STM32-ILI9341

  // SOFTWARE RESET
  ILI9341_WriteCommand(0x01);
  HAL_Delay(1000);

  // POWER CONTROL A
  ILI9341_WriteCommand(0xCB);
  {
    uint8_t data[] = {0x39, 0x2C, 0x00, 0x34, 0x02};
    ILI9341_WriteData(data, sizeof(data));
  }

  // POWER CONTROL B
  ILI9341_WriteCommand(0xCF);
  {
    uint8_t data[] = {0x00, 0xC1, 0x30};
    ILI9341_WriteData(data, sizeof(data));
  }

  // DRIVER TIMING CONTROL A
  ILI9341_WriteCommand(0xE8);
  {
    uint8_t data[] = {0x85, 0x00, 0x78};
    ILI9341_WriteData(data, sizeof(data));
  }

  // DRIVER TIMING CONTROL B
  ILI9341_WriteCommand(0xEA);
  {
    uint8_t data[] = {0x00, 0x00};
    ILI9341_WriteData(data, sizeof(data));
  }

  // POWER ON SEQUENCE CONTROL
  ILI9341_WriteCommand(0xED);
  {
    uint8_t data[] = {0x64, 0x03, 0x12, 0x81};
    ILI9341_WriteData(data, sizeof(data));
  }

  // PUMP RATIO CONTROL
  ILI9341_WriteCommand(0xF7);
  {
    uint8_t data[] = {0x20};
    ILI9341_WriteData(data, sizeof(data));
  }

  // POWER CONTROL,VRH[5:0]
  ILI9341_WriteCommand(0xC0);
  {
    uint8_t data[] = {0x23};
    ILI9341_WriteData(data, sizeof(data));
  }

  // POWER CONTROL,SAP[2:0];BT[3:0]
  ILI9341_WriteCommand(0xC1);
  {
    uint8_t data[] = {0x10};
    ILI9341_WriteData(data, sizeof(data));
  }

  // VCM CONTROL
  ILI9341_WriteCommand(0xC5);
  {
    uint8_t data[] = {0x3E, 0x28};
    ILI9341_WriteData(data, sizeof(data));
  }

  // VCM CONTROL 2
  ILI9341_WriteCommand(0xC7);
  {
    uint8_t data[] = {0x86};
    ILI9341_WriteData(data, sizeof(data));
  }

  // MEMORY ACCESS CONTROL
  ILI9341_WriteCommand(0x36);
  {
    uint8_t data[] = {0x48};
    ILI9341_WriteData(data, sizeof(data));
  }

  // PIXEL FORMAT
  ILI9341_WriteCommand(0x3A);
  {
    uint8_t data[] = {0x55};
    ILI9341_WriteData(data, sizeof(data));
  }

  // FRAME RATIO CONTROL, STANDARD RGB COLOR
  ILI9341_WriteCommand(0xB1);
  {
    uint8_t data[] = {0x00, 0x18};
    ILI9341_WriteData(data, sizeof(data));
  }

  // DISPLAY FUNCTION CONTROL
  ILI9341_WriteCommand(0xB6);
  {
    uint8_t data[] = {0x08, 0x82, 0x27};
    ILI9341_WriteData(data, sizeof(data));
  }

  // 3GAMMA FUNCTION DISABLE
  ILI9341_WriteCommand(0xF2);
  {
    uint8_t data[] = {0x00};
    ILI9341_WriteData(data, sizeof(data));
  }

  // GAMMA CURVE SELECTED
  ILI9341_WriteCommand(0x26);
  {
    uint8_t data[] = {0x01};
    ILI9341_WriteData(data, sizeof(data));
  }

  // POSITIVE GAMMA CORRECTION
  ILI9341_WriteCommand(0xE0);
  {
    uint8_t data[] = {0x0F, 0x31, 0x2B, 0x0C, 0x0E, 0x08, 0x4E, 0xF1,
                      0x37, 0x07, 0x10, 0x03, 0x0E, 0x09, 0x00};
    ILI9341_WriteData(data, sizeof(data));
  }

  // NEGATIVE GAMMA CORRECTION
  ILI9341_WriteCommand(0xE1);
  {
    uint8_t data[] = {0x00, 0x0E, 0x14, 0x03, 0x11, 0x07, 0x31, 0xC1,
                      0x48, 0x08, 0x0F, 0x0C, 0x31, 0x36, 0x0F};
    ILI9341_WriteData(data, sizeof(data));
  }

  // EXIT SLEEP
  ILI9341_WriteCommand(0x11);
  HAL_Delay(120);

  // TURN ON DISPLAY
  ILI9341_WriteCommand(0x29);

  // MADCTL
  ILI9341_WriteCommand(0x36);
  {
    uint8_t data[] = {ILI9341_ROTATION};
    ILI9341_WriteData(data, sizeof(data));
  }

  ILI9341_Unselect();
}

void ILI9341_DrawPixel(uint16_t x, uint16_t y, uint16_t color) {
  if ((x >= ILI9341_WIDTH) || (y >= ILI9341_HEIGHT))
    return;

  ILI9341_Select();

  ILI9341_SetAddressWindow(x, y, x + 1, y + 1);
  uint8_t data[] = {color >> 8, color & 0xFF};
  ILI9341_WriteData(data, sizeof(data));

  ILI9341_Unselect();
}

static void ILI9341_WriteChar(uint16_t x, uint16_t y, char ch, FontDef font,
                              uint16_t color, uint16_t bgcolor, uint8_t size) {
  uint32_t i, b, j;
  uint16_t data;
  uint16_t count = 0;
  uint8_t scale_x, scale_y;

  if (size == 0)
    size = 1; // Minimum size is 1

  // Calculate scaled dimensions
  uint16_t scaled_width = font.width * size;
  uint16_t scaled_height = font.height * size;

  ILI9341_SetAddressWindow(x, y, x + scaled_width - 1, y + scaled_height - 1);

  for (i = 0; i < font.height; i++) {
    b = font.data[(ch - 32) * font.height + i];

    // Repeat each row 'size' times for vertical scaling
    for (scale_y = 0; scale_y < size; scale_y++) {
      for (j = 0; j < font.width; j++) {
        if ((b << j) & 0x8000) {
          data = __REV16(color);
        } else {
          data = __REV16(bgcolor);
        }

        // Repeat each pixel 'size' times for horizontal scaling
        for (scale_x = 0; scale_x < size; scale_x++) {
          line_buffer[count] = data;
          count++;
          if (count == BUFF_SIZE) {
            ILI9341_WriteData((uint8_t *)line_buffer, count * 2);
            count = 0;
          }
        }
      }
    }
  }
  if (count != 0) {
    ILI9341_WriteData((uint8_t *)line_buffer, count * 2);
  }
}

void ILI9341_WriteString(uint16_t x, uint16_t y, const char *str, FontDef font,
                         uint16_t color, uint16_t bgcolor, uint8_t size) {
  if (size == 0)
    size = 1; // Minimum size is 1

  uint16_t scaled_width = font.width * size;
  uint16_t scaled_height = font.height * size;

  ILI9341_Select();

  while (*str) {
    if (x + scaled_width > ILI9341_WIDTH) {
      x = 0;
      y += scaled_height;

      if (*str == ' ') {
        // skip spaces in the beginning of the new line
        str++;
        continue;
      }
    }

    // Skip drawing if character would be completely off screen vertically
    if (y >= ILI9341_HEIGHT) {
      break;
    }

    ILI9341_WriteChar(x, y, *str, font, color, bgcolor, size);
    x += scaled_width;
    str++;
  }

  ILI9341_Unselect();
}

void ILI9341_FillRectangle(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                           uint16_t color) {
  // clipping
  if ((x >= ILI9341_WIDTH) || (y >= ILI9341_HEIGHT))
    return;
  if ((x + w - 1) >= ILI9341_WIDTH)
    w = ILI9341_WIDTH - x;
  if ((y + h - 1) >= ILI9341_HEIGHT)
    h = ILI9341_HEIGHT - y;

  ILI9341_Select();
  ILI9341_SetAddressWindow(x, y, x + w - 1, y + h - 1);

  // Prepare whole line in a single buffer
  uint16_t pixel = __REV16(color);
  uint16_t count = 0;
  uint32_t total_pixels = (uint32_t)w * h;

  for (uint32_t i = 0; i < total_pixels; ++i) {
    line_buffer[count] = pixel;
    count++;
    if (count == BUFF_SIZE) {
      ILI9341_WriteData((uint8_t *)line_buffer, count * 2);
      count = 0;
    }
  }
  if (count != 0) {
    ILI9341_WriteData((uint8_t *)line_buffer, count * 2);
  }
  ILI9341_Unselect();
}

void ILI9341_FillScreen(uint16_t color) {
  ILI9341_FillRectangle(0, 0, ILI9341_WIDTH, ILI9341_HEIGHT, color);
}

void ILI9341_DrawVLine(uint16_t x, uint16_t y, uint16_t l, uint16_t color) {
  if ((x >= ILI9341_WIDTH) || (y >= ILI9341_HEIGHT))
    return;
  if ((y + l - 1) >= ILI9341_HEIGHT)
    return;

  uint16_t pixel = __REV16(color);
  for (uint8_t i = 0; i < l; ++i)
    line_buffer[i] = pixel;

  ILI9341_Select();
  ILI9341_SetAddressWindow(x, y, x, y + l - 1);
  ILI9341_WriteData((uint8_t *)line_buffer, sizeof(uint16_t) * l);
  ILI9341_Unselect();
}

void ILI9341_DrawHLine(uint16_t x, uint16_t y, uint16_t l, uint16_t color) {
  if ((x >= ILI9341_WIDTH) || (y >= ILI9341_HEIGHT))
    return;
  if ((x + l - 1) >= ILI9341_WIDTH)
    return;

  uint16_t pixel = __REV16(color);
  for (uint8_t i = 0; i < l; ++i)
    line_buffer[i] = pixel;

  ILI9341_Select();
  ILI9341_SetAddressWindow(x, y, x + l - 1, y);
  ILI9341_WriteData((uint8_t *)line_buffer, sizeof(uint16_t) * l);
  ILI9341_Unselect();
}

void ILI9341_DrawFrame(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                       uint16_t color) {
  if ((x >= ILI9341_WIDTH) || (y >= ILI9341_HEIGHT))
    return;
  if ((x + w - 1) >= ILI9341_WIDTH)
    w = ILI9341_WIDTH - x;
  if ((y + h - 1) >= ILI9341_HEIGHT)
    h = ILI9341_HEIGHT - y;

  ILI9341_DrawHLine(x, y, w, color);
  ILI9341_DrawHLine(x, y + h - 1, w, color);
  ILI9341_DrawVLine(x, y, h, color);
  ILI9341_DrawVLine(x + w - 1, y, h, color);
}

static inline void plot8(uint16_t xc, uint16_t yc, uint16_t x, uint16_t y,
                         uint16_t color) {
  ILI9341_DrawPixel(xc + x, yc + y, color);
  ILI9341_DrawPixel(xc - x, yc + y, color);
  ILI9341_DrawPixel(xc + x, yc - y, color);
  ILI9341_DrawPixel(xc - x, yc - y, color);

  ILI9341_DrawPixel(xc + y, yc + x, color);
  ILI9341_DrawPixel(xc - y, yc + x, color);
  ILI9341_DrawPixel(xc + y, yc - x, color);
  ILI9341_DrawPixel(xc - y, yc - x, color);
}

void ILI9341_DrawCircle(uint16_t xc, uint16_t yc, uint16_t r, uint16_t color) {
  uint16_t x = 0;
  uint16_t y = r;
  uint16_t d = 1 - r;

  plot8(xc, yc, x, y, color);

  while (x < y) {
    x++;
    if (d < 0) {
      d += (2 * x + 1);
    } else {
      y--;
      d += (2 * (x - y) + 1);
    }
    plot8(xc, yc, x, y, color);
  }
}

void ILI9341_FillCircle(uint16_t xc, uint16_t yc, uint16_t r, uint16_t color) {
  uint16_t x = 0;
  uint16_t y = r;
  uint16_t d = 1 - r;

  ILI9341_DrawHLine(xc - r, yc, 2 * r + 1, color);

  while (x < y) {
    x++;
    if (d < 0) {
      d += (2 * x + 1);
    } else {
      y--;
      d += (2 * (x - y) + 1);
    }

    ILI9341_DrawHLine(xc - x, yc + y, 2 * x + 1, color);
    ILI9341_DrawHLine(xc - x, yc - y, 2 * x + 1, color);
    ILI9341_DrawHLine(xc - y, yc + x, 2 * y + 1, color);
    ILI9341_DrawHLine(xc - y, yc - x, 2 * y + 1, color);
  }
}

void ILI9341_DrawImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
                       const uint16_t *data) {
  if ((x >= ILI9341_WIDTH) || (y >= ILI9341_HEIGHT))
    return;
  if ((x + w - 1) >= ILI9341_WIDTH)
    return;
  if ((y + h - 1) >= ILI9341_HEIGHT)
    return;

  ILI9341_Select();
  ILI9341_SetAddressWindow(x, y, x + w - 1, y + h - 1);
  ILI9341_WriteData((uint8_t *)data, sizeof(uint16_t) * w * h);
  ILI9341_Unselect();
}

static inline uint8_t read_1bpp(const uint8_t *bmp, int w, int x, int y) {
  const int bytes_per_row = (w + 7) >> 3;
  const int idx = y * bytes_per_row + (x >> 3);
  return (bmp[idx] & (1u << (7 - (x & 7)))) != 0;
}

void ILI9341_DrawBitmap(uint16_t x, uint16_t y, const uint8_t *data, uint16_t w,
                        uint16_t h, uint16_t color, uint16_t bg_color) {
  if ((x >= ILI9341_WIDTH) || (y >= ILI9341_HEIGHT))
    return;
  if ((x + w - 1) >= ILI9341_WIDTH)
    return;
  if ((y + h - 1) >= ILI9341_HEIGHT)
    return;

  ILI9341_Select();
  ILI9341_SetAddressWindow(x, y, x + w - 1, y + h - 1);

  uint16_t count = 0;

  for (uint16_t i = 0; i < h; i++) {
    for (uint16_t j = 0; j < w; j++) {

      uint8_t on = read_1bpp(data, w, j, i);
      line_buffer[count] = on ? __REV16(color) : __REV16(bg_color);
      count++;

      if (count == BUFF_SIZE) {
        ILI9341_WriteData((uint8_t *)line_buffer, count * 2);
        count = 0;
      }
    }
  }

  if (count != 0) {
    ILI9341_WriteData((uint8_t *)line_buffer, count * 2);
  }

  ILI9341_Unselect();
}

void ILI9341_InvertColors(bool invert) {
  ILI9341_Select();
  ILI9341_WriteCommand(invert ? 0x21 /* INVON */ : 0x20 /* INVOFF */);
  ILI9341_Unselect();
}
