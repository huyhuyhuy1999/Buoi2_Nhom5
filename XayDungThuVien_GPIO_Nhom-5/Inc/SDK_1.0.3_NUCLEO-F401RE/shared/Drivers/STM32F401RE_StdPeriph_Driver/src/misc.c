#include "misc.h"

void NVIC_PriorityGroupConfig(uint32_t NVIC_PriorityGroup)
{
    NVIC_SetPriorityGrouping((uint32_t)((NVIC_PriorityGroup >> 8U) & 0x7U));
}

void NVIC_Init(NVIC_InitTypeDef* NVIC_InitStruct)
{
    uint32_t priority_group;
    uint32_t priority;
    IRQn_Type irq_channel;

    if (NVIC_InitStruct == 0)
    {
        return;
    }

    priority_group = NVIC_GetPriorityGrouping();
    priority = NVIC_EncodePriority(priority_group,
                                   NVIC_InitStruct->NVIC_IRQChannelPreemptionPriority,
                                   NVIC_InitStruct->NVIC_IRQChannelSubPriority);
    irq_channel = (IRQn_Type)NVIC_InitStruct->NVIC_IRQChannel;

    NVIC_SetPriority(irq_channel, priority);

    if (NVIC_InitStruct->NVIC_IRQChannelCmd != DISABLE)
    {
        NVIC_EnableIRQ(irq_channel);
    }
    else
    {
        NVIC_DisableIRQ(irq_channel);
    }
}

void NVIC_SetVectorTable(uint32_t NVIC_VectTab, uint32_t Offset)
{
    SCB->VTOR = NVIC_VectTab | (Offset & (uint32_t)0x1FFFFF80U);
}

void NVIC_SystemLPConfig(uint8_t LowPowerMode, FunctionalState NewState)
{
    if (NewState != DISABLE)
    {
        SCB->SCR |= LowPowerMode;
    }
    else
    {
        SCB->SCR &= (uint32_t)(~LowPowerMode);
    }
}

void SysTick_CLKSourceConfig(uint32_t SysTick_CLKSource)
{
    if (SysTick_CLKSource == SysTick_CLKSource_HCLK)
    {
        SysTick->CTRL |= SysTick_CTRL_CLKSOURCE_Msk;
    }
    else
    {
        SysTick->CTRL &= (uint32_t)(~SysTick_CTRL_CLKSOURCE_Msk);
    }
}
