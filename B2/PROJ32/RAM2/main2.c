__no_init  volatile unsigned int  RCC_CR        @ 0x40021000;
__no_init  volatile unsigned int  RCC_IOPENR    @ 0x40021034;
__no_init  volatile unsigned int RCC_APBENR2    @ 0x40021040;

__no_init  volatile unsigned short TIM1_CR1     @ 0x40012C00;
__no_init  volatile unsigned int TIM1_CR2       @ 0x40012C04;
__no_init  volatile unsigned short TIM1_DIER    @ 0x40012C0C;
__no_init  volatile unsigned int TIM1_SR        @ 0x40012C10;
__no_init  volatile unsigned int TIM1_CNT       @ 0x40012C24;
__no_init  volatile unsigned int TIM1_PSC       @ 0x40012C28;
__no_init  volatile unsigned int TIM1_ARR       @ 0x40012C2C;


__no_init  volatile unsigned int  GPIOA_MODER   @ 0x50000000;
__no_init  volatile unsigned int  GPIOA_OTYPER  @ 0x50000004;
__no_init  volatile unsigned int  GPIOA_PUPDR   @ 0x5000000C;
__no_init  volatile unsigned int  GPIOA_ODR     @ 0x50000014;


__no_init volatile unsigned int NVIC_ISER0   @ 0xE000E100;
__no_init volatile unsigned int VTOR     @ 0xE000ED08;

__root int CompilerVersion=__VER__;
int TIM1count=0;
extern unsigned int __vector_table;

void TIM1_BRK_UP_TRG_COM_IRQHandler () {
  if ( TIM1count % 2 ) {
    GPIOA_ODR &= 0xFFFFFFBF;
  } else {
    GPIOA_ODR |= 0x00000040;
  }  
  TIM1count++;
  TIM1_SR =0x0;
}


int main()  {
  VTOR = (unsigned int )&__vector_table;
  /////////////////
  RCC_APBENR2 |= 0x00000800; //TIM1 clock enable
  TIM1_PSC=0x1FF;  // TIM1: prescaler
  TIM1_DIER |=0x0001; // TIM1: Update interrupt enable
  TIM1_CR1 = 0x0001; // TIM1:Counter enable
  NVIC_ISER0 |= 0x00002000; // enable TIM1 interrupt
    
   //  enable GPIOA  clock 
  RCC_IOPENR |=0x01;
   
  // P6 setting
  GPIOA_MODER =(GPIOA_MODER &0xFFFFCFFF) | 0x00001000;  // PA6 output
  GPIOA_OTYPER &=0xFFFFFFBF; // PA6 push-pull 
  GPIOA_PUPDR &= 0xFFFFFCFF; // No pull-up/down
  
  while(1) {
  }
  
  return 0;
}
