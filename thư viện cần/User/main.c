// File: User/main.c

#include "stm32f10x.h"

// Khai báo các hàm c?u hình
void GPIO_Configuration(void);
void TIM1_PWM_Configuration(void);

int main(void)
{
    // C?u hình chân GPIO cho tín hi?u PWM
    GPIO_Configuration();
    
    // C?u hình Timer 1 d? phát xung PWM
    TIM1_PWM_Configuration();
    
    // Vòng l?p chính không c?n làm gì c?.
    // Timer s? t? d?ng phát xung PWM ? ch? d? n?n.
    while(1)
    {
    }
}

/**
  * @brief  C?u hình chân PA8 (TIM1_CH1) là ngõ ra PWM.
  * @param  None
  * @retval None
  */
void GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // C?p clock cho Port A và AFIO
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE);
    
    /* C?u hình chân PA8 (TIM1_CH1) là Alternate Function Push-Pull */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

/**
  * @brief  C?u hình Timer 1 d? phát xung PWM 1kHz, duty cycle 30%.
  * @param  None
  * @retval None
  */
void TIM1_PWM_Configuration(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef       TIM_OCInitStructure;

    /*---------- BU?C 1: C?P CLOCK CHO TIMER 1 ----------*/
    // Timer 1 là m?t ngo?i vi nâng cao, n?m trên bus APB2
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);

    /*---------- BU?C 2: C?U HÌNH CÁC THÔNG S? TH?I GIAN ----------*/
    // D?a trên các tính toán ? trên
    TIM_TimeBaseStructure.TIM_Prescaler = 71;    // B? chia t?n
    TIM_TimeBaseStructure.TIM_Period = 999;      // Giá tr? d?m t?i (ARR)
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up; // Ð?m lên
    TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);

    /*---------- BU?C 3: C?U HÌNH KÊNH PWM (CHANNEL 1) ----------*/
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; // Ch? d? PWM1
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; // B?t ngõ ra cho kênh này
    TIM_OCInitStructure.TIM_Pulse = 300; // Giá tr? so sánh (CCR), quy?t d?nh duty cycle
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; // Xung ? m?c cao khi b? d?m < CCR
    
    // Áp d?ng c?u hình cho Kênh 1 (Channel 1)
    TIM_OC1Init(TIM1, &TIM_OCInitStructure);
    TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);

    /*---------- BU?C 4: KÍCH HO?T TIMER ----------*/
    // Kích ho?t b? d?m c?a TIM1
    TIM_Cmd(TIM1, ENABLE);
    
    // Ð?i v?i Timer nâng cao (TIM1, TIM8), c?n ph?i b?t ngõ ra chính
    TIM_CtrlPWMOutputs(TIM1, ENABLE);
}


#ifdef  USE_FULL_ASSERT
/**
  * @brief  Hàm này du?c g?i khi có l?i tham s? trong các hàm c?a thu vi?n SPL.
  * @param  file: Tên file ngu?n noi x?y ra l?i.
  * @param  line: Dòng code noi x?y ra l?i.
  * @retval None
  */
void assert_param(uint8_t* file, uint32_t line)
{ 
  while (1)
  {
  }
}
#endif