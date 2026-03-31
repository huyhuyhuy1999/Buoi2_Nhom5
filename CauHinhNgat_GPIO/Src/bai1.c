#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"
#include "stm32f401re_exti.h"
#include "stm32f401re_syscfg.h"
#include "misc.h"

#define LED_GPIO_PORT        GPIOA
#define LED_GPIO_PIN         GPIO_Pin_5
#define LEDControl_SetClock  RCC_AHB1Periph_GPIOA

#define BUTTON_IT_GPIO_PORT  GPIOC
#define BUTTON_IT_GPIO_PIN   GPIO_Pin_13
#define BUTTON_IT_SetClock   RCC_AHB1Periph_GPIOC

volatile uint8_t Status = 0;

/* ================= LED INIT ================= */
void Led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(LEDControl_SetClock, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;

    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);
}

/* ================= LED CONTROL ================= */
void LedControl_SetStatus(uint8_t status)
{
    if(status == 1)
    {
        GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN);
    }
    else
    {
        GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PIN);
    }
}

/* ================= INTERRUPT INIT ================= */
void Interrupt_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* Enable clock GPIOC */
    RCC_AHB1PeriphClockCmd(BUTTON_IT_SetClock, ENABLE);

    /* Configure PC13 as input */
    GPIO_InitStructure.GPIO_Pin   = BUTTON_IT_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;

    GPIO_Init(BUTTON_IT_GPIO_PORT, &GPIO_InitStructure);

    /* Enable SYSCFG */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);

    /* Connect EXTI Line13 to PC13 */
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOC, EXTI_PinSource13);

    /* Configure EXTI Line13 */
    EXTI_InitStructure.EXTI_Line    = EXTI_Line13;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling; // nhấn nút
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;

    EXTI_Init(&EXTI_InitStructure);

    /* NVIC */
    NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

    NVIC_Init(&NVIC_InitStructure);
}

/* ================= INTERRUPT HANDLER ================= */
void EXTI15_10_IRQHandler(void)
{
    if(EXTI_GetFlagStatus(EXTI_Line13) == SET)
    {
        Status = 1;   // báo có ngắt

        EXTI_ClearITPendingBit(EXTI_Line13);
    }
}

/* ================= MAIN ================= */
int main(void)
{
    SystemCoreClockUpdate();
    Led_Init();
    Interrupt_Init();

    while(1)
    {
        if(Status == 1)
        {
            LedControl_SetStatus(1);

            for(volatile int i = 0; i < 500000; i++); // delay

            LedControl_SetStatus(0);

            Status = 0;
        }
    }
}
