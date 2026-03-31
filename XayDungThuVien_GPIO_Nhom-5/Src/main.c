#include <stdio.h>
#include <stdint.h>
#include "stm32f401re.h"
#include "stm32f401re_rcc.h"
#include "stm32f401re_gpio.h"

/* ================== DEFINE ================== */
#define BUTTON_PRESS      0
#define BUTTON_RELEASE    1

// LED GREEN (PA0)
#define LED_GPIO_PORT     GPIOA
#define LED_GPIO_PIN      GPIO_Pin_0
#define LED_GPIO_CLOCK_EN RCC_AHB1Periph_GPIOA

// BUZZER (PC9)
#define BUZZER_GPIO_PORT     GPIOC
#define BUZZER_GPIO_PIN      GPIO_Pin_9
#define BUZZER_GPIO_CLOCK_EN RCC_AHB1Periph_GPIOC

// BUTTON B2 (PB3)
#define BUTTON_GPIO_PORT     GPIOB
#define BUTTON_GPIO_PIN      GPIO_Pin_3
#define BUTTON_GPIO_CLOCK_EN RCC_AHB1Periph_GPIOB

/* ================== FUNCTION PROTOTYPE ================== */
static void mainInit(void);
static void led_Init(void);
static void buzzer_Init(void);
static void buttonB2_Init(void);

/* ================== MAIN ================== */
int main(void)
{
    mainInit();

    while(1)
    {
        // đọc trạng thái nút
        if(GPIO_ReadInputDataBit(BUTTON_GPIO_PORT, BUTTON_GPIO_PIN) == BUTTON_PRESS)
        {
            // nhấn -> bật LED + Buzzer
            GPIO_SetBits(LED_GPIO_PORT, LED_GPIO_PIN);
            GPIO_SetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
        }
        else
        {
            // nhả -> tắt LED + Buzzer
            GPIO_ResetBits(LED_GPIO_PORT, LED_GPIO_PIN);
            GPIO_ResetBits(BUZZER_GPIO_PORT, BUZZER_GPIO_PIN);
        }
    }
}

/* ================== INIT ================== */
static void mainInit(void)
{
    led_Init();
    buzzer_Init();
    buttonB2_Init();
}

/* ================== LED INIT ================== */
static void led_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // cấp clock GPIOA
    RCC_AHB1PeriphClockCmd(LED_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = LED_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_DOWN;

    GPIO_Init(LED_GPIO_PORT, &GPIO_InitStructure);
}

/* ================== BUZZER INIT ================== */
static void buzzer_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // cấp clock GPIOC
    RCC_AHB1PeriphClockCmd(BUZZER_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin   = BUZZER_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;

    GPIO_Init(BUZZER_GPIO_PORT, &GPIO_InitStructure);
}

/* ================== BUTTON INIT ================== */
static void buttonB2_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // cấp clock GPIOB
    RCC_AHB1PeriphClockCmd(BUTTON_GPIO_CLOCK_EN, ENABLE);

    GPIO_InitStructure.GPIO_Pin  = BUTTON_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    GPIO_Init(BUTTON_GPIO_PORT, &GPIO_InitStructure);
}
