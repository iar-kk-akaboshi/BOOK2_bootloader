#include <intrinsics.h>

__no_init  volatile unsigned int  RCC_CR        @ 0x40021000;
__no_init  volatile unsigned int  RCC_APBENR1   @ 0x4002103C;
__no_init  volatile unsigned int  RCC_IOPENR    @ 0x40021034;
__no_init  volatile unsigned int  GPIOA_MODER   @ 0x50000000;
__no_init  volatile unsigned int  GPIOA_OTYPER  @ 0x50000004;
__no_init  volatile unsigned int  GPIOA_OSPEEDR @ 0x50000008;
__no_init  volatile unsigned int  GPIOA_PUPDR   @ 0x5000000C;
__no_init  volatile unsigned int  GPIOA_ODR     @ 0x50000014;
__no_init  volatile unsigned int  GPIOA_AFRL    @ 0x50000020;

__no_init  volatile unsigned int UART2_CR1      @ 0x40004400;
__no_init  volatile unsigned int UART2_CR2      @ 0x40004404;
__no_init  volatile unsigned int UART2_CR3      @ 0x40004408;
__no_init  volatile unsigned int UART2_BRR      @ 0x4000440C;
__no_init  volatile unsigned int UART2_PQR      @ 0x40004418;

__no_init  volatile unsigned int UART2_ISR      @ 0x4000441C;
__no_init  volatile unsigned int UART2_ICR      @ 0x40004420;

__no_init  volatile unsigned int UART2_RDR      @ 0x40004424;
__no_init  volatile unsigned int UART2_TDR      @ 0x40004428;

__no_init  volatile unsigned int UART2_PRESC    @ 0x4000442C;

__no_init  volatile unsigned int  VTOR          @ 0xE000ED08;


#include <stdio.h>

void delay() {
  volatile int i;
  for (i=0;i<1000000;i++);
}

unsigned int  __write(int file, unsigned char const *ptr, unsigned int len)
{
  unsigned int  idx;
  unsigned char const *pdata = ptr;
  
  for (idx = 0; idx < len; idx++)
  {
    UART2_TDR = *pdata;
    pdata++;
    while( !(UART2_ISR&0x40)  );
  }
  return len;
}

unsigned int *p1;
unsigned int t1;
void (*fp)(); 
unsigned char *pRAM;
int main()  {
  int i=0;
  char buf[500];
  RCC_CR &= 0xFFFFC7FF;    // Clear HSIDIV
  while(!(( (RCC_CR)>>10 ) & 0x1) );   // CHECK  HSIRDY
  
  RCC_IOPENR |=0x01; //  enable GPIOA  clock   
  RCC_APBENR1 |= 0x00020000; // USART2 enable
  // GPIO:A02:  TX
  GPIOA_MODER  = ( GPIOA_MODER &0xFFFFFFCF) | 0x00000020; // PA2 Alternate
  GPIOA_OTYPER &= 0xFFFFFFFB;  // PA2: push pull
  GPIOA_OSPEEDR&= 0xFFFFFFCF;  // PA2: very slow
  GPIOA_PUPDR  = (GPIOA_PUPDR  &0xFFFFFFCF  ) | 0x00000010; // PA2 Pullup
  GPIOA_AFRL   = ( GPIOA_AFRL  &0xFFFFF0FF  ) | 0x00000100; // PA2 AF1
  //  GPIO:A03: RX
  GPIOA_MODER  = ( GPIOA_MODER &0xFFFFFF3F) | 0x00000080; // PA3 Alternate
  GPIOA_OTYPER &= 0xFFFFFFF7;  // PA3: push pull
  GPIOA_OSPEEDR&= 0xFFFFFF3F;  // PA3: very slow
  GPIOA_PUPDR  = (GPIOA_PUPDR  &0xFFFFFF3F  ) | 0x00000040; // PA3 Pullup
  GPIOA_AFRL   = ( GPIOA_AFRL  &0xFFFF0FFF  ) | 0x00001000; // PA3 AF1
  
  // UART2 setting
  UART2_CR1 &=0xFFFFFFFE; // USART2 disable
  UART2_CR1 =0x0000000c;// 0x0000060c;
  UART2_CR2 = 0x0;
  UART2_CR3 = 0x0;
  UART2_PRESC = 0x0;
  UART2_BRR = 417;  // CPU 48MHzsetting / 115200 bps
  UART2_CR1 |= 0x00000001; //USART2 enable
  
  pRAM = (unsigned char *)0x20000000;
  do {
    if ( (UART2_ISR&0x20) ) { 
      //buf[i++] = UART2_RDR;
      *pRAM = (unsigned char)UART2_RDR;
      pRAM++;
      i++;
    }
    //    delay(); 
  }while ( i < 395 );
  printf("Recvieve =%d\n", i);
  
  
  {
    
    VTOR=0x20000000;
    p1 = (unsigned int *)0x20000000U;
    t1 = *p1;
    __set_MSP(t1);
    p1++;
    t1 = *p1;
    fp = (void(*)(void))*p1;
    fp();
  }
  
  
  
  return 0;
}
