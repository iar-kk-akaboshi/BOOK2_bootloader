/**************************************************
 *
 * Part one of the system initialization code, contains low-level
 * initialization, plain thumb variant.
 *
 * Copyright 2008 IAR Systems. All rights reserved.
 *
 * $Revision: 65537 $
 *
 **************************************************/

;
; The modules in this file are included in the libraries, and may be replaced
; by any user-defined modules that define the PUBLIC symbol __iar_program_start or
; a user defined start symbol.
; To override the cstartup defined in the library, simply add your modified
; version to the workbench project.
;
; The vector table is normally located at address 0.
; When debugging in RAM, it can be located in RAM, aligned to at least 2^6.
; The name "__vector_table" has special meaning for C-SPY, which
; is where to find the SP start value.
; If vector table is not located at address 0, the user has to initialize the  NVIC vector
; table register (VTOR) before using interrupts.
;
; Cortex-M version
;

        MODULE  ?vector_table

        AAPCS INTERWORK, VFP_COMPATIBLE, RWPI_COMPATIBLE
        PRESERVE8


        ;; Forward declaration of sections.
        SECTION CSTACK:DATA:NOROOT(3)

        EXTERN  __APP_iar_program_start
        PUBLIC  __MYvector_table

        SECTION RAM_intvec:CODE:ROOT(2)

        DATA

__MYvector_table
        DCD     sfe(CSTACK)
        DCD     __APP_iar_program_start

        DCD     NMI_Handler
        DCD     HardFault_Handler
        DCD     0
        DCD     0
        DCD     0
        DCD     0
        DCD     0
        DCD     0
        DCD     0
        DCD     SVC_Handler
        DCD     0
        DCD     0
        DCD     PendSV_Handler
        DCD     SysTick_Handler
        ; External Interrupts
        DCD     __default_handler       ; Window Watchdog
        DCD     __default_handler       ; Reserved
        DCD     __default_handler       ; RTC through EXTI Line
        DCD     __default_handler       ; FLASH
        DCD     __default_handler       ; RCC
        DCD     __default_handler       ; EXTI Line 0 and 1
        DCD     __default_handler       ; EXTI Line 2 and 3
        DCD     __default_handler       ; EXTI Line 4 to 15
        DCD     __default_handler       ; Reserved
        DCD     __default_handler       ; DMA1 Channel 1
        DCD     __default_handler       ; DMA1 Channel 2 and Channel 3
        DCD     __default_handler       ; DMAMUX
        DCD     __default_handler       ; ADC1
        DCD     TIM1_BRK_UP_TRG_COM_IRQHandler ; TIM1 Break,Update,and so on
        DCD     __default_handler             ; TIM1 Capture Compare
        /* Ç±ÇÍà»ç~ÇÕé¿ëïÇ≥Ç⁄ÇËÇ‹ÇµÇΩ  */

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;
;; Default interrupt handlers.
;;

        PUBWEAK NMI_Handler
        PUBWEAK HardFault_Handler
        PUBWEAK SVC_Handler
        PUBWEAK PendSV_Handler
        PUBWEAK SysTick_Handler
        PUBWEAK TIM1_BRK_UP_TRG_COM_IRQHandler
		
        SECTION .text:CODE:REORDER:NOROOT(1)
        THUMB

NMI_Handler
HardFault_Handler
SVC_Handler
PendSV_Handler
SysTick_Handler
Default_Handler
TIM1_BRK_UP_TRG_COM_IRQHandler
__default_handler
        B __default_handler

        END
