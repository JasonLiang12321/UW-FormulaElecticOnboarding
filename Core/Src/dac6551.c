#include "dac6551.h"


static inline void cs_low(dac6551_t *d) { HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_RESET); }
static inline void cs_high(dac6551_t *d) { HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_SET); }


void dac6551_init(dac6551_t *d) {

	// Should chip select (CS) be initialized to high or low?
	cs_high(d);
	dac6551_write_code(d, 0);

	// First write: 0 V
}


HAL_StatusTypeDef dac6551_write_code(dac6551_t *d, uint16_t code)
{
	// Clamp to 12-bit
	// TODO: Code to clamp to 12-bit
	code &= 0xFFF;



	// Frame layout (24 bits total):
	// [23:18] = 000000 (don’t care)
	// [17:16] = PD1:PD0 (00 = normal)
	// [15:0] = data (MSB first)
	// We'll place our 12-bit code into the low 12 bits of the 16-bit data field.
	uint32_t frame = code << 4;
    uint8_t transmission[3];
    transmission[0] = (frame >> 16) & 0xFF;
    transmission[1] = (frame >> 8) & 0xFF;
    transmission[2] = frame & 0xFF;
    cs_low(d);
    HAL_StatusTypeDef status = HAL_SPI_Transmit(
            d->hspi,
            transmission,
            3,
            HAL_MAX_DELAY
        );
    cs_high(d);
	return status;
	// TODO: code to bit shift to match the expected frame layout


	// TODO: code to call HAL_SPI_Transmit()
}


HAL_StatusTypeDef dac6551_set_mv(dac6551_t *d, uint32_t mv)
{

	uint32_t code = (mv * 4095) / d->vref_mv;
	return dac6551_write_code(d, (uint16_t)code);
	// TODO: code to set d->vref_mv to function argument

	// TODO: convert mv request to bits

	// TODO: call dac6551_write_code(d, (uint16_t)code)
}
