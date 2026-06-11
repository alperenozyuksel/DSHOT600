#include "stm32f4xx.h"
#include <stdio.h>
#define TELEM 0

// 

int main(void) {



    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN; 
    GPIOA->MODER &= ~(3 << 16);          
    GPIOA->MODER |= (2 << 16);           
    GPIOA->AFR[1] &= ~(0xF << 0);        
    GPIOA->AFR[1] |= (1 << 0);           

    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;  /
    TIM1->CR1 |= TIM_CR1_OPM;            
    TIM1->CCER |= TIM_CCER_CC1E;         


    while (1)
    {
        int pwm = 1000;       
        int birlesik_paket = (pwm << 1) | TELEM;

        int grup1 =  birlesik_paket        & 0xF; 
        int grup2 = (birlesik_paket >> 4)  & 0xF; 
        int grup3 = (birlesik_paket >> 8)  & 0xF; 

        int xor1 = grup3 ^ grup2;
        int xor2 = xor1 ^ grup1;


        int son_paket = (birlesik_paket << 4) | xor2;


        for (int i = 15; i >= 0; i--) {
        
            int anlik_bit = (son_paket >> i) & 1;

            if (anlik_bit == 1) {
                TIM1->CCR1 = 60;          
                TIM1->ARR = 79;           
                TIM1->CR1 |= TIM_CR1_CEN; 
        }   else {
                TIM1->CCR1 = 30;          
                TIM1->ARR = 79;          
                TIM1->CR1 |= TIM_CR1_CEN; 
        }
        
            while (TIM1->CR1 & TIM_CR1_CEN) {
                // Bekle
            }
        
        
        
        }
    
        for(volatile int bekleme = 0; bekleme < 500; bekleme++);

    }

}
