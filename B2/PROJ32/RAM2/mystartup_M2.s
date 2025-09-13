

        PUBLIC  __iar_program_start
        EXTERN  main
        EXTERN  exit
        EXTERN  __vector_table
        EXTWEAK __iar_data_init3

        SECTION .text:CODE:REORDER(1)
        THUMB
__iar_program_start:   
        bl      __iar_data_init3
        BL      main
        BL      exit

        REQUIRE __vector_table


        END
