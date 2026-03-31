#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"
#include "misc.h"
#include "stm32f401re_exti.h"
#include "stm32f401re_syscfg.h"

/* LED PA0 */
#define LED_PORT       GPIOA
#define LED_PIN        GPIO_Pin_0
#define LED_CLK        RCC_AHB1Periph_GPIOA

/* BUTTON PB3 */
#define BUTTON_PORT    GPIOB
#define BUTTON_PIN     GPIO_Pin_3
#define BUTTON_CLK     RCC_AHB1Periph_GPIOB

volatile uint8_t Status = 0;

/* ================= LED INIT ================= */
void Led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_AHB1PeriphClockCmd(LED_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LED_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;

    GPIO_Init(LED_PORT, &GPIO_InitStructure);
}

/* ================= LED CONTROL ================= */
void LedControl_SetStatus(uint8_t status)
{
    if (status)
        GPIO_SetBits(LED_PORT, LED_PIN);
    else
        GPIO_ResetBits(LED_PORT, LED_PIN);
}

/* ================= DELAY ================= */
void Delay(volatile uint32_t time)
{
    while(time--);
}

/* ================= INTERRUPT INIT ================= */
void Interrupt_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* Clock GPIOB */
    RCC_AHB1PeriphClockCmd(BUTTON_CLK, ENABLE);

    /* PB3 input pull-up */
    GPIO_InitStructure.GPIO_Pin   = BUTTON_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;
    GPIO_Init(BUTTON_PORT, &GPIO_InitStructure);

    /* SYSCFG */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);

    /* Connect EXTI3 to PB3 */
    SYSCFG_EXTILineConfig(EXTI_PortSourceGPIOB, EXTI_PinSource3);

    /* EXTI config */
    EXTI_InitStructure.EXTI_Line    = EXTI_Line3;
    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* NVIC */
    NVIC_InitStructure.NVIC_IRQChannel = EXTI3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

/* ================= ISR ================= */
void EXTI3_IRQHandler(void)
{
    if (EXTI_GetFlagStatus(EXTI_Line3) == SET)
    {
        Status = 1;

        EXTI_ClearITPendingBit(EXTI_Line3);
    }
}

/* ================= MAIN ================= */
int main(void)
{
    SystemCoreClockUpdate();

    Led_Init();
    Interrupt_Init();

    uint8_t ledState = 0;

    while(1)
    {
        if (Status == 1)
        {
            /* Đảo trạng thái LED */
            ledState = !ledState;
            LedControl_SetStatus(ledState);

            Delay(500000);

            /* Trả về trạng thái ban đầu */
            ledState = !ledState;
            LedControl_SetStatus(ledState);

            Status = 0;
        }
    }
}
