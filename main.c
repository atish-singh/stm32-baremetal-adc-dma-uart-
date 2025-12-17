#include "stm32f401xc.h"
#include <stdint.h>

//Global buffer
volatile uint16_t adc_buffer[1];

//UART helper
static void uart_send_char(char c)
{
    while (!(USART2->SR & USART_SR_TXE));
    USART2->DR = c;
}

static void uart_send_uint(uint16_t val)
{
    uart_send_char((val / 1000) + '0');
    uart_send_char(((val / 100) % 10) + '0');
    uart_send_char(((val / 10) % 10) + '0');
    uart_send_char((val % 10) + '0');
    uart_send_char('\r');
    uart_send_char('\n');
}

//GPIO
static void gpio_init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    //PA0 → Analog (ADC)
    GPIOA->MODER |= (3 << (0 * 2));

    //PA2 → Alternate Function (USART2 TX)
    GPIOA->MODER &= ~(3 << (2 * 2));
    GPIOA->MODER |=  (2 << (2 * 2));
    GPIOA->AFR[0] |=  (7 << (2 * 4));
}

//UART
static void uart2_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    USART2->BRR = (42000000 / 115200);   // APB1 = 42 MHz
    USART2->CR1 = USART_CR1_TE | USART_CR1_UE;
}

//Timer (100 Hz + TRGO)
static void tim2_init(void)
{
    RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;

    TIM2->PSC = 8399;    // 84 MHz / 8400 = 10 kHz
    TIM2->ARR = 99;      // 10 kHz / 100 = 100 Hz

    TIM2->CR2 |= (2 << TIM_CR2_MMS_Pos); // TRGO on update event
    TIM2->CR1 |= TIM_CR1_CEN;
}

//ADC + DMA
static void adc_dma_init(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
    RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;

    //DMA2 Stream0 → ADC1
    DMA2_Stream0->PAR  = (uint32_t)&ADC1->DR;
    DMA2_Stream0->M0AR = (uint32_t)adc_buffer;
    DMA2_Stream0->NDTR = 1;

    DMA2_Stream0->CR =
        DMA_SxCR_MINC |
        DMA_SxCR_TCIE |
        DMA_SxCR_PSIZE_0 |
        DMA_SxCR_MSIZE_0;

    NVIC_EnableIRQ(DMA2_Stream0_IRQn);

    //ADC config
    ADC1->SQR3 = 0;  // Channel 0 (PA0)
    ADC1->CR2 |= ADC_CR2_DMA | ADC_CR2_DDS;

    //Trigger: TIM2 TRGO
    ADC1->CR2 |= (6 << ADC_CR2_EXTSEL_Pos);
    ADC1->CR2 |= ADC_CR2_EXTEN_0;

    DMA2_Stream0->CR |= DMA_SxCR_EN;
    ADC1->CR2 |= ADC_CR2_ADON;
}

//DMA ISR
void DMA2_Stream0_IRQHandler(void)
{
    if (DMA2->LISR & DMA_LISR_TCIF0)
    {
        DMA2->LIFCR |= DMA_LIFCR_CTCIF0;
        uart_send_uint(adc_buffer[0]);
    }
}

//main
int main(void)
{
    gpio_init();
    uart2_init();
    adc_dma_init();
    tim2_init();

    while (1)
    {
        __WFI();   // sleep until interrupt
    }
}
