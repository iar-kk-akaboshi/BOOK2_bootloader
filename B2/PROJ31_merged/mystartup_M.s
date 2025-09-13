

        PUBLIC  __APP_iar_program_start
        EXTERN  app_main
        EXTERN  exit
        EXTERN  __vector_table
        EXTWEAK __iar_data_init3

        SECTION .text:CODE:REORDER(1)
        THUMB
__APP_iar_program_start:   
        BL      app_main
        BL      exit




        END
