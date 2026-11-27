#include "wokwi-api.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/* Plantower PMS5003 simulator — real 32-byte frame format (manual V2.3):
   0x42 0x4D | frame_len=28 | 12x uint16 BE (PM1/2.5/10 cf1, PM1/2.5/10 atm,
   N0.3/N0.5/N1.0/N2.5/N5.0/N10 per 0.1L) | version | error | checksum(sum bytes 0..29). */

typedef struct {
  uart_t uart;
  pin_t pin_set;
  timer_t timer;
  uint32_t tick;
} chip_state_t;

static void put16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)(v & 0xFF); }

static void send_frame(chip_state_t *chip) {
  uint8_t f[32];
  memset(f, 0, sizeof(f));
  f[0] = 0x42; f[1] = 0x4D;
  f[2] = 0x00; f[3] = 0x1C;

  uint32_t t = chip->tick++;
  /* Diurnal-shaped synthetic air: base swings 20-70 ug/m3 with noise */
  uint16_t pm25 = (uint16_t)(45 + 25 * (0.5 + 0.5 * (t % 60) / 60.0) + (rand() % 9));
  uint16_t pm10 = pm25 + 10 + (rand() % 8);
  uint16_t pm1  = (uint16_t)(pm25 * 0.55);
  uint16_t n03  = (uint16_t)(700 + rand() % 400);
  uint16_t n05  = (uint16_t)(220 + rand() % 120);
  uint16_t n10  = (uint16_t)(70 + rand() % 40);
  uint16_t n25  = (uint16_t)(25 + rand() % 15);
  uint16_t n50  = (uint16_t)(6 + rand() % 5);
  uint16_t n100 = (uint16_t)(2 + rand() % 3);

  put16(f + 4,  pm1);  put16(f + 6,  pm25); put16(f + 8,  pm10);   /* CF1  */
  put16(f + 10, pm1);  put16(f + 12, pm25); put16(f + 14, pm10);   /* ATM  */
  put16(f + 16, n03);  put16(f + 18, n05);  put16(f + 20, n10);
  put16(f + 22, n25);  put16(f + 24, n50);  put16(f + 26, n100);
  f[28] = 0x02; /* firmware version byte */
  f[29] = 0x00; /* no error */

  uint16_t sum = 0;
  for (int i = 0; i < 30; i++) sum += f[i];
  put16(f + 30, sum);

  if (!uart_write(chip->uart, f, 32)) {
    printf("pms5003: uart busy, frame %u dropped\n", (unsigned)t);
  }
}

static void chip_timer_event(void *user_data) {
  chip_state_t *chip = (chip_state_t *)user_data;
  if (pin_read(chip->pin_set) == 0) return; /* SET low = sleep mode */
  send_frame(chip);
}

static uint8_t on_uart_write_done(void *user_data) { (void)user_data; return 0; }
static void on_uart_rx(void *user_data, uint8_t b) { (void)user_data; (void)b; }

void chip_init() {
  chip_state_t *chip = (chip_state_t *)chip_malloc(sizeof(chip_state_t));
  chip->tick = 0;

  chip->pin_set = pin_init("SET", INPUT_PULLUP); /* floating/high = run */

  const uart_config_t uart_cfg = {
    .tx = pin_init("TX", INPUT_PULLUP),
    .rx = pin_init("RX", INPUT),
    .baud_rate = 9600,
    .rx_data = on_uart_rx,
    .write_done = on_uart_write_done,
    .user_data = chip,
  };
  chip->uart = uart_init(&uart_cfg);

  const timer_config_t timer_cfg = { .callback = chip_timer_event, .user_data = chip };
  chip->timer = timer_init(&timer_cfg);
  timer_start(chip->timer, 1000000, true); /* fire every 1 s */
}
