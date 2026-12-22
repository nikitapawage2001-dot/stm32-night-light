#include "stm32f4xx_hal.h"

#define DARK_LEVEL  1200U
#define LIGHT_LEVEL 1600U

static ADC_HandleTypeDef adc;

static void setup_adc(void)
{
    __HAL_RCC_ADC1_CLK_ENABLE();
    adc.Instance = ADC1;
    adc.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
    adc.Init.Resolution = ADC_RESOLUTION_12B;
    adc.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    adc.Init.NbrOfConversion = 1;
    adc.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    adc.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
    if (HAL_ADC_Init(&adc) != HAL_OK) {
        while (1) {} // Stop here in the debugger if setup fails.
    }

    ADC_ChannelConfTypeDef channel = {0};
    channel.Channel = ADC_CHANNEL_0;
    channel.Rank = 1;
    channel.SamplingTime = ADC_SAMPLETIME_480CYCLES;
    if (HAL_ADC_ConfigChannel(&adc, &channel) != HAL_OK) {
        while (1) {}
    }
}

static int update_light(uint32_t reading, int on)
{
    if (reading < DARK_LEVEL) return 1;
    if (reading > LIGHT_LEVEL) return 0;
    return on; // Keep the previous state near the threshold.
}

int main(void)
{
    HAL_Init();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitTypeDef pin = {0};
    pin.Pin = GPIO_PIN_0;
    pin.Mode = GPIO_MODE_ANALOG;
    pin.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &pin);

    pin.Pin = GPIO_PIN_5;
    pin.Mode = GPIO_MODE_OUTPUT_PP;
    HAL_GPIO_Init(GPIOA, &pin);
    setup_adc();

    int on = 0;
    while (1) {
        if (HAL_ADC_Start(&adc) == HAL_OK &&
            HAL_ADC_PollForConversion(&adc, 10) == HAL_OK) {
            uint32_t reading = HAL_ADC_GetValue(&adc);
            on = update_light(reading, on);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5,
                              on ? GPIO_PIN_SET : GPIO_PIN_RESET);
        }
        HAL_ADC_Stop(&adc);
        HAL_Delay(100);
    }
}
