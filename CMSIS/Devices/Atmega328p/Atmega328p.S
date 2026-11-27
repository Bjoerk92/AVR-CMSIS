/* Custom ATmega328P startup; vector table and initialization are not implemented yet. */

.section .vectors, "ax", @progbits
.global __vectors
__vectors:
    jmp __reset
    jmp INT0_IRQ                // IRQ number 0: External Interrupt Request 0
    jmp INT1_IRQ                // IRQ number 1: External Interrupt Request 1
    jmp PCINT0_IRQ              // IRQ number 2: Pin Change Interrupt Request 0
    jmp PCINT1_IRQ              // IRQ number 3: Pin Change Interrupt Request 1
    jmp PCINT2_IRQ              // IRQ number 4: Pin Change Interrupt Request 2
    jmp WDT_IRQ                 // IRQ number 5: Watchdog Time-out Interrupt
    jmp TIMER2_COMPA_IRQ        // IRQ number 6: Timer/Counter2 Compare Match A
    jmp TIMER2_COMPB_IRQ        // IRQ number 7: Timer/Counter2 Compare Match B
    jmp TIMER2_OVF_IRQ          // IRQ number 8: Timer/Counter2 Overflow
    jmp TIMER1_CAPT_IRQ         // IRQ number 9: Timer/Counter1 Capture Event
    jmp TIMER1_COMPA_IRQ        // IRQ number 10: Timer/Counter1 Compare Match A
    jmp TIMER1_COMPB_IRQ        // IRQ number 11: Timer/Counter1 Compare Match B
    jmp TIMER1_OVF_IRQ          // IRQ number 12: Timer/Counter1 Overflow
    jmp TIMER0_COMPA_IRQ        // IRQ number 13: Timer/Counter0 Compare Match A
    jmp TIMER0_COMPB_IRQ        // IRQ number 14: Timer/Counter0 Compare Match B
    jmp TIMER0_OVF_IRQ          // IRQ number 15: Timer/Counter0 Overflow
    jmp SPI_STC_IRQ             // IRQ number 16: SPI Serial Transfer Complete
    jmp USART_RX_IRQ            // IRQ number 17: USART, Rx Complete
    jmp USART_UDRE_IRQ          // IRQ number 18: USART, Data Register Empty
    jmp USART_TX                // IRQ number 19: USART, Tx Complete
    jmp ADC_IRQ                 // IRQ number 21: ADC Conversion Complete
    jmp EE_READY_IRQ            // IRQ number 22: EEPROM Ready
    jmp ANALOG_COMP_IRQ         // IRQ number 23: Analog Comparator
    jmp TWI_IRQ                 // IRQ number 24: 2-Wire Serial Interface (I2C)
    jmp SPM_READY_IRQ           // IRQ number 25: Store Program Memory Ready

.text 

/* defines */
.equ SPH, 0x3E
.equ SPL, 0x3D
.equ RAMEND, 0x08FF


/**
 * /brief Reset function
 */
__reset: 
    cli
    ldi r16, hi8(RAMEND)
    out SPH, r16
    ldi r16, lo8(RAMEND)
    out SPL, r16
    clr r1

    call main

/* Keep the processor here if main returns. */
.Lhang:
    rjmp .Lhang

/* Trap any interrupt whose vector has no dedicated handler. */
__bad_interrupt: 
    rjmp __bad_interrupt
