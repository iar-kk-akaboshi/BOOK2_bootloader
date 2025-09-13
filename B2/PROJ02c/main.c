
__no_init  volatile unsigned int  RCC_IOPENR    @ 0x40021034;
__no_init  volatile unsigned int  GPIOA_MODER   @ 0x50000000;
__no_init  volatile unsigned int  GPIOA_OTYPER  @ 0x50000004;
__no_init  volatile unsigned int  GPIOA_PUPDR   @ 0x5000000C;
__no_init  volatile unsigned int  GPIOA_ODR     @ 0x50000014;

__no_init  volatile unsigned int  GPIOC_MODER   @ 0x50000800;
__no_init  volatile unsigned int  GPIOC_OTYPER  @ 0x50000804;
__no_init  volatile unsigned int  GPIOC_PUPDR   @ 0x5000080C;
__no_init  volatile unsigned int  GPIOC_IDR     @ 0x50000810;
__no_init  volatile unsigned int  GPIOC_ODR     @ 0x50000814;

void delay() {
  volatile int i;
  for (i=0;i<1000000;i++);
}

int main()  {

  RCC_IOPENR |=(0x01+0x04);    //  enable GPIOA&GPIOC  clock 

  //PC13 setting
  GPIOC_MODER  &=0xF3FFFFFF;  //PC13  Input mode
  GPIOC_PUPDR = (GPIOC_PUPDR &0xF3FFFFFF) | 0x04000000; //PC13 pull up
   
  ////PA5  setting
  GPIOA_MODER =(GPIOA_MODER &0xFFFFF3FF) | 0x00000400;
  GPIOA_OTYPER &=0xFFFFFFDF; // PA5 push-pull 
  GPIOA_PUPDR &= 0xFFFFF3FF; // No pull-up/down
  
  while(1) {
    int tmp =  GPIOC_IDR &0x2000;
    if ( tmp == 0 ) {    GPIOA_ODR |= 0x00000020; }
    else            {    GPIOA_ODR &= 0xFFFFFFDF;   }
     delay();          
  }
  
  return 0;
}
