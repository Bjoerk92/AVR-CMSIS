/**
 * @file Atmega328p.h
 * @author Anders Bjørk (anders.bjoerk.unf@gmail.com)
 * @brief Atmega328p Register struct and definition.
 * @version 0.1
 * @date 2026-10-27
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

#include "avr_compiler.h"
#include "avr_gcc.h"

/***
    \brief Base address offset
    \note First 0x1F address are reserved for R1-31
 */
#define BASE_REGISTER_OFFSET    0x20U

/*****************************************************************************/
/* Register base addresses                                                   */
/*****************************************************************************/

#define PINB_BASE_ADDRESS               (0x23U) // Port B input register
#define PINC_BASE_ADDRESS               (0x26U) // Port C input register
#define PIND_BASE_ADDRESS               (0x29U) // Port D input register
#define TIFR_BASE_ADDRESS               (0x35U) // Timer/Counter interrupt flag registers
#define PCIFR_BASE_ADDRESS              (0x3BU) // Pin change interrupt flag register
#define EXTERNAL_INTERRUPT_BASE_ADDRESS (0x3CU) // External interrupt flag and mask registers
#define GPIOR0_BASE_ADDRESS             (0x3EU) // General-purpose I/O register 0
#define GPIOR1_BASE_ADDRESS             (0x4AU) // General-purpose I/O register 1
#define GPIOR2_BASE_ADDRESS             (0x4BU) // General-purpose I/O register 2
#define EEPROM_BASE_ADDRESS             (0x3FU) // EEPROM control and address/data registers
#define GTCCR_BASE_ADDRESS              (0x43U) // General Timer/Counter Control Register
#define TIMER0_BASE_ADDRESS             (0x44U) // Timer/Counter0 register block
#define TIMER1_BASE_ADDRESS             (0x80U) // Timer/Counter1 register block
#define TIMER2_BASE_ADDRESS             (0xB0U) // Timer/Counter2 register block
#define TIMSK_0_BASE_ADDRESS            (0x6EU) // Timer/Counter0 interrupt mask register
#define TIMSK_1_BASE_ADDRESS            (0x6FU) // Timer/Counter1 interrupt mask register
#define TIMSK_2_BASE_ADDRESS            (0x70U) // Timer/Counter2 interrupt mask register
#define SPI_BASE_ADDRESS                (0x4CU) // SPI register block
#define ACRC_BASE_ADDRESS               (0x50U) // Analog comparator control and status register
#define SMCR_BASE_ADDRESS               (0x53U) // Sleep Mode Control Register
#define MCUxR_BASE_ADDRESS              (0x54U) // MCU status and control registers
#define SPMCSR_BASE_ADDRESS             (0x57U) // Store Program Memory Control and Status Register
#define WDTCSR_BASE_ADDRESS             (0x60U) // Watchdog Timer Control and Status Register
#define CLKPR_BASE_ADDRESS              (0x61U) // Clock Prescale Register
#define PPR_BASE_ADDRESS                (0x64U) // Power Reduction Register
#define OSCCAL_BASE_ADDRESS             (0x66U) // Oscillator Calibration Register
#define DIDR_BASE_ADDRESS               (0x7EU) // Digital Input Disable registers
#define TWI_BASE_ADDRESS                (0xB8U) // Two-Wire Interface register block
#define USART_BASE_ADDRESS              (0xC0U) // USART Control and Status registers

#define TIMER_BASE_ADDRESS {((void*)TIMER0_BASE_ADDRESS), ((void*)TIMER1_BASE_ADDRESS), ((void*)TIMER2_BASE_ADDRESS)} // Timer register block addresses by timer ID
#define TIMSK_BASE_ADDRESS {((void*)TIMSK_0_BASE_ADDRESS), ((void*)TIMSK_1_BASE_ADDRESS), ((void*)TIMSK_2_BASE_ADDRESS)} // Timer interrupt mask addresses by timer ID


/*****************************************************************************/
/* Pin Register define                                                       */
/*****************************************************************************/

/**
 * @brief 
 * 
 */
typedef struct
{
    union INPUT_Ttag {
        struct
        {
            uint8_t num_1 : 1;
            uint8_t num_2 : 1;
            uint8_t num_3 : 1;
            uint8_t num_4 : 1;
            uint8_t num_5 : 1;
            uint8_t num_6 : 1;
            uint8_t num_7 : 1;
        }bin;
        uint8_t raw;
    } Input;

    union DIRECTION_Ttag {
        struct
        {
            uint8_t num_1 : 1;
            uint8_t num_2 : 1;
            uint8_t num_3 : 1;
            uint8_t num_4 : 1;
            uint8_t num_5 : 1;
            uint8_t num_6 : 1;
            uint8_t num_7 : 1;
        }bin;
        uint8_t raw;
    } Direction;

    union DATA_Ttag {
        struct
        {
            uint8_t num_1 : 1;
            uint8_t num_2 : 1;
            uint8_t num_3 : 1;
            uint8_t num_4 : 1;
            uint8_t num_5 : 1;
            uint8_t num_6 : 1;
            uint8_t num_7 : 1;
        }bin;
        uint8_t raw;
    } Data;
}pin_t;

#define PIN_B_SIZE          (8U)
#define PIN_C_SIZE          (7U)
#define PIN_D_SIZE          (8U)

#define MAX_PINS            (PIN_B_SIZE + PIN_C_SIZE + PIN_D_SIZE)
typedef enum PIN_GROUP_ID_Etag
{   
    PIN_B = 0,
    PIN_C,
    PIN_D
}pin_group_id_e;

/*****************************************************************************/
/* Timer Interrupt Define                                                    */
/*****************************************************************************/

typedef struct 
{
    union TIFR0_Ttag
    {
        struct
        {
            uint8_t TOV0 : 1;       // Timer/Counter0 Overflow Flag
            uint8_t OCF0A : 1;      // Timer/Counter0 Output Compare Match A Flag
            uint8_t OCF0B : 1;      // Timer/Counter0 Output Compare Match B Flag
            uint8_t reserved : 5;   // Reserved - unused bits
        }bin;
        uint8_t raw;
    }tifr0_t;                       // Timer/Counter0 Interrupt Flag Register

    union TIFR1_Ttag
    {
        struct
        {
            uint8_t TOV1 : 1;       // Timer/Counter1 Overflow Flag
            uint8_t OCF1A : 1;      // Timer/Counter1 Output Compare Match A Flag
            uint8_t OCF1B : 1;      // Timer/Counter1 Output Compare Match B Flag
            uint8_t reserved : 2;   // Reserved - unused bits
            uint8_t ICF1 : 1;       // Timer/Counter1 Input Capture Flag
            uint8_t reserved2 : 2;  // Reserved - unused bits
        }bin;
        uint8_t raw;
    }tifr1_t;                       // Timer/Counter1 Interrupt Flag Register

    union TIFR2_Ttag
    {
        struct
        {
            uint8_t TOV2 : 1;       // Timer/Counter2 Overflow Flag
            uint8_t OCF2A : 1;      // Timer/Counter2 Output Compare Match A Flag
            uint8_t OCF2B : 1;      // Timer/Counter2 Output Compare Match B Flag
            uint8_t reserved : 5;   // Reserved - unused bits
        }bin;
        uint8_t raw;
    }tifr2_t;                       // Timer/Counter2 Interrupt Flag Register
} tifr_t;

/*****************************************************************************/
/* Pin Change Interrupt Flag Register                                        */
/*****************************************************************************/

typedef union 
{
    struct
    {
        uint8_t PCIF0 : 1;      // Pin Change Interrupt Flag 0
        uint8_t PCIF1 : 1;      // Pin Change Interrupt Flag 1
        uint8_t PCIF2 : 1;      // Pin Change Interrupt Flag 2
        uint8_t reserved : 5;   // Reserved - unused bits
    }bin;
    uint8_t raw;
}pcifr_t;

/*****************************************************************************/
/* External Interrupt Flag Register                                          */
/*****************************************************************************/

typedef struct 
{
    union EIFR_Ttag
    {
        struct
        {
            uint8_t INTF0 : 1;      // External Interrupt Flag 0
            uint8_t INTF1 : 1;      // External Interrupt Flag 1
            uint8_t INTF2 : 1;      // External Interrupt Flag 2
            uint8_t reserved : 5;   // Reserved - unused bits
        }bin;
        uint8_t raw;
    }eifr_t;                       // External Interrupt Flag Register

    union EIMSK_Ttag
    {
        struct
        {
            uint8_t INT0 : 1;       // External Interrupt Request 0 Enable
            uint8_t INT1 : 1;       // External Interrupt Request 1 Enable
            uint8_t INT2 : 1;       // External Interrupt Request 2 Enable
            uint8_t reserved : 5;   // Reserved - unused bits
        }bin;
        uint8_t raw;
    }eimsk_t;                      // External Interrupt Mask Register
}ei_t;

/*****************************************************************************/
/* General purpose registers                                                 */
/*****************************************************************************/

typedef uint8_t GPIOR_t;

/*****************************************************************************/
/* Eeprom registers                                                          */
/*****************************************************************************/

/**
 * @brief Defines the Eeprom registers
 * 
 */
typedef struct 
{
    union EECR_Ttag
    {
        struct
        {
            uint8_t EERE : 1;      // EEPROM Read Enable
            uint8_t EEWE : 1;      // EEPROM Write Enable
            uint8_t EEMWE : 1;     // EEPROM Master Write Enable
            uint8_t EERIE : 1;     // EEPROM Ready Interrupt Enable
            uint8_t reserved : 4;  // Reserved - unused bits
        }bin;
        uint8_t raw;
    }eecr_t;                       // EEPROM Control Register

    union EEDR_Ttag
    {
        struct
        {
            uint8_t EEDR : 8;      // EEPROM Data Register
        }bin;
        uint8_t raw;
    }eedr_t;                       // EEPROM Data Register

    union EEAR_Ttag
    {
        struct
        {
            uint8_t EEARL : 8;     // EEPROM Address Register Low Byte
            uint8_t EEARH : 2;     // EEPROM Address Register High Byte
            uint8_t reserved : 6;  // Reserved - unused bits
        }bin;
        uint16_t raw;
    }eear_t;                       // EEPROM Address Register
}eeprom_t;

/*****************************************************************************/
/* General Timer/Counter control registers                                   */
/*****************************************************************************/

/**
 * @brief Defines the General timer/counter control register
 * 
 */
typedef struct 
{
    uint8_t PSRSYNC : 1;    // Prescaler Reset for Synchronous Timer/Counters
    uint8_t PSRASY : 1;     // Prescaler Reset for Asynchronous Timer/Counters
    uint8_t reserved : 5;   // Reserved - unused bits
    uint8_t TSM : 1;        // Timer/Counter Synchronization Mode            
}gtccr_t;   // General Timer/Counter Control Register

/*****************************************************************************/
/* Timer/Counter 0 and 2 registers                                           */
/*****************************************************************************/

/**
 * @brief Timer/Counter 0 and 2 registers
 * 
 */
typedef struct 
{   
    union 
    {
        struct
        {
            uint8_t WGM_LOW : 2;    // Wave generator low bits (0 and 1)
            uint8_t reserved : 2;   // Reserved - unused bits
            uint8_t COMnB : 2;      // Compare Output mode for Channel B
            uint8_t COMnA : 2;      // Compare Output Mode for Channel A
        }bin;
        uint8_t raw;
    }tccrA_t;                      // Timer/Counter Control Register A

    union 
    {
        struct
        {
            uint8_t Clk_scale : 3;  // Clock prescaler selection
            uint8_t WGM_HIGH : 1;   // Waveform Generation Mode bit 2
            uint8_t reserved : 2;   // Reserved - unused bits
            uint8_t FOCnA : 1;      // Force Output Compare for Channel A
            uint8_t FOCnB : 1;      // Force Output Compare for Channel B
        }bin;
        uint8_t raw;
    }tccrB_t;                      // Timer/Counter Control Register B

    uint8_t TCNTn;                 // Timer/Counter Register
    uint8_t OCRnA;                 // Output Compare Register A
    uint8_t OCRnB;                 // Output Compare Register B
}Timer_8bit_t;

/**
 * @brief Timer/Counter 1 registers
 * 
 */
typedef struct 
{   
    union 
    {
        struct
        {
            uint8_t WGM_LOW : 2;    // Wave generator low bit (0 / 1)
            uint8_t reserved : 2;   // Reserved - unused bits
            uint8_t COMnB : 2;      // Compare Output mode for Channel B
            uint8_t COMnA : 2;      // Compare Output Mode for Channel A
        }bin;
        uint8_t raw;
    }tccrA_t;                      // Timer/Counter Control Register A

    union 
    {
        struct
        {
            uint8_t Clk_scale : 3;  // Clock prescaler selection
            uint8_t WGM_HIGH : 2;   // Wave generator high bit (2 / 3)
            uint8_t reserved : 1;   // Reserved - unused bits
            uint8_t ICE : 2;      // Input Capture option bits
        }bin;
        uint8_t raw;
    }tccrB_t;                      // Timer/Counter Control Register B

    union
    {
        struct 
        {
            uint8_t reserved : 6;   // reserved
            uint8_t FOCnA : 1;      // Force Output Compare for Channel A
            uint8_t FOCnB : 1;      // Force Output Compare for Channel B
        }bin;
        uint8_t raw;
    }tccrC_t;

    uint8_t reserved;               // Reserved for alignment
    uint16_t TCNTn;                 // Timer/Counter Register
    uint16_t OCRnA;                 // Output Compare Register A
    uint16_t OCRnB;                 // Output Compare Register B
}Timer_16bit_t;

/**
 * @brief Enum defining the Timer
 * 
 */
typedef enum Timer_wgm_etag
{
    // 8-bit timer waveform generation modes
    TIMER_8BIT_WGM_NORMAL = 0,                      // Normal mode: counter counts from 0 to 0xFF then wraps
    TIMER_8BIT_WGM_PWM_PHASE_CORRECT = 1,           // Phase-correct PWM: dual-slope output
    TIMER_8BIT_WGM_CTC = 2,                         // Clear Timer on Compare Match (CTC)
    TIMER_8BIT_WGM_FAST_PWM = 3,                    // Fast PWM: single-slope output
    TIMER_8BIT_WGM_PWM_PHASE_CORRECT_OCR = 5,       // Phase-correct PWM using OCRn as TOP
    TIMER_8BIT_WGM_FAST_PWM_OCR = 7,                // Fast PWM using OCRn as TOP

    // 16-bit timer waveform generation modes
    TIMER_16BIT_WGM_NORMAL = 0,                     // Normal mode: counter counts from 0 to 0xFFFF and wraps
    TIMER_16BIT_WGM_PWM_PHASE_CORRECT_8BIT = 1,     // Phase-correct PWM, TOP = 0x00FF
    TIMER_16BIT_WGM_PWM_PHASE_CORRECT_9BIT = 2,     // Phase-correct PWM, TOP = 0x01FF
    TIMER_16BIT_WGM_PWM_PHASE_CORRECT_10BIT = 3,    // Phase-correct PWM, TOP = 0x03FF
    TIMER_16BIT_WGM_CTC_OCRnA = 4,                   // CTC mode, TOP = OCR1A
    TIMER_16BIT_WGM_FAST_PWM_8BIT = 5,               // Fast PWM, TOP = 0x00FF
    TIMER_16BIT_WGM_FAST_PWM_9BIT = 6,               // Fast PWM, TOP = 0x01FF
    TIMER_16BIT_WGM_FAST_PWM_10BIT = 7,              // Fast PWM, TOP = 0x03FF
    TIMER_16BIT_WGM_PWM_PHASE_FREQ_CORRECT_ICRn = 8, // Phase/frequency-correct PWM, TOP = ICR1
    TIMER_16BIT_WGM_PWM_PHASE_FREQ_CORRECT_OCRnA = 9, // Phase/frequency-correct PWM, TOP = OCR1A
    TIMER_16BIT_WGM_PWM_PHASE_CORRECT_ICRn = 10,     // Phase-correct PWM, TOP = ICR1
    TIMER_16BIT_WGM_PWM_PHASE_CORRECT_OCRnA = 11,    // Phase-correct PWM, TOP = OCR1A
    TIMER_16BIT_WGM_CTC_ICRn = 12,                   // CTC mode, TOP = ICR1
    TIMER_16BIT_WGM_RESERVED1 = 13,                  // Reserved / not used
    TIMER_16BIT_WGM_FAST_PWM_ICRn = 14,               // Fast PWM, TOP = ICR1
    TIMER_16BIT_WGM_FAST_PWM_OCRnA = 15              // Fast PWM, TOP = OCR1A
} Timer_wgm_e;

/**
 * @brief enum defining the clock selection options
 * 
 */
typedef enum Timer_clk_select_etag
{
    No_clock_source = 0,            // No clock source - Timer/counter stopped
    clk_raw,                        // No prescaling - raw clock input. 
    clk_div_8,                      // clock signal / 8
    clk_div_64,                     // clock signal / 64
    clk_div_256,                    // clock signal / 256
    clk_div_1024,                   // clock signal / 1024
    clk_external_T0_falling,        // external clock source on T0, count on falling edge
    clk_external_T0_rising,         // external clock source on T0, count on rising edge
}Timer_clk_select_e;

/**
 * @brief Enum defining the Timers compare options.
 * 
 */
typedef enum Timer_compare_etag
{
    Normal_mode = 0,                // Normal mode 
    Toggle_OC_on_compare_match,     // Toggle OCxA/B on compare match - 
    Clear_OC_on_compare_match,      // Clear OCxA/B on compare match
    Set_OC_on_compare_match         // Set OCxA/B on compare match
}Timer_compare_e;

typedef enum Timer_Input_cap_opt_etag
{
    Falling_edge_No_noise_cancel = 0,
    Rising_edge_no_noise_cancel = 1,
    Falling_edge_with_noise_cancel = 2,
    Rising_edge_with_noise_cancel = 3
}Timer_Input_cap_opt_e;

typedef enum Timer_cmp_channels_etag
{
    Channel_A = 0,
    Channel_B
}Timer_cmp_channels_e;

/**
 * @brief enum defining the timer identity
 * 
 */
typedef enum Timer_id_etag
{
    timer_0 = 0,
    timer_1,
    timer_2,
}Timer_id_e;

typedef Timer_8bit_t    Timer_0_t;  // typedef for timer 0
typedef Timer_16bit_t   Timer_1_t;  // typedef for timer 1
typedef Timer_8bit_t    Timer_2_t;  // typedef for timer 2

#define MAX_TIMERS          (0x03U) // number of Timers
#define TIMER_CMP_CHANNELS  (0x02U) // Number of Timer compare channels

/*****************************************************************************/
/* Timer interrupt mask registers                                            */
/*****************************************************************************/

/**
 * @brief Define the 8-bit timer interrupt register
 * 
 */
typedef union timsk_8bit_ttag
{
    struct {
        uint8_t TOIE : 1;       // Timer overflow 
        uint8_t OCIEA : 1;      // Output compare channel A
        uint8_t OCIEB : 1;      // Output compare channel B
        uint8_t reserved : 5;   // reserved
    }b;
    uint8_t raw;
}timsk_8bit_t;

/**
 * @brief Define the 16-bit timer interrupt register
 * 
 */
typedef union timsk_16Bit_ttag
{
    struct {
        uint8_t TOIE : 1;       // Timer overflow
        uint8_t OCIEA : 1;      // Output compare channel A
        uint8_t OCIEB : 1;      // Output compare channel B
        uint8_t reserved : 2;   // reserved
        uint8_t ICIE : 1;       // Input capture 
        uint8_t reserved2: 2;   // reserved
    }b;
    uint8_t raw;
}timsk_16bit_t;

/**
 * @brief Union defining the timer interrupt 
 * 
 */
typedef union timsk_ttag
{
    timsk_8bit_t timer_8_bit;       // IRQ register defines for Timer 0/2
    timsk_16bit_t timer_16_bit;     // IRQ register defines for Timer 1
    uint8_t raw;
} timsk_t;

/*****************************************************************************/
/* SPI registers                                                             */
/*****************************************************************************/

/**
 * @brief Defines the SPI registers
 * 
 */
typedef struct 
{
    union SPCR_Ttag
    {
        struct
        {
            uint8_t SPR0 : 1;       // SPI Clock Rate Select bit 0
            uint8_t SPR1 : 1;       // SPI Clock Rate Select bit 1
            uint8_t CPHA : 1;       // Clock Phase
            uint8_t CPOL : 1;       // Clock Polarity
            uint8_t MSTR : 1;       // Master/Slave Select
            uint8_t DORD : 1;       // Data Order
            uint8_t SPE : 1;        // SPI Enable
            uint8_t SPIE : 1;       // SPI Interrupt Enable
        }bin;
        uint8_t raw;
    }spcr_t;                        // SPI Control Register

    union SPSR_Ttag
    {
        struct
        {
            uint8_t SPI2X : 1;      // Double SPI Speed Bit
            uint8_t reserved : 5;   // Reserved - unused bits
            uint8_t WCOL : 1;       // Write Collision Flag
            uint8_t SPIF : 1;       // SPI Interrupt Flag
        }bin;
        uint8_t raw;
    }spsr_t;                        // SPI Status Register

    uint8_t SPDR;                       // SPI Data Register

}SPI_t;

/*****************************************************************************/
/* Analog Comparator                                                         */
/*****************************************************************************/

/**
 * @brief Defines the analog comparator control and status register
 * 
 */
typedef union ACRC_ttag
{
    struct ACRC_BYTES_Ttag
    {
        uint8_t ACIS : 2;   // Analog comparator Interrupt mode select
        uint8_t ACIC : 1;   // Analog Comparator input capture Enable
        uint8_t ACIE : 1;   // Analog comparator interrupt enable
        uint8_t ACI  : 1;   // Analog comparator interrupt flag
        uint8_t ACO  : 1;   // Analog comparator output
        uint8_t ACBG : 1;   // Analog comparator bandgap select
        uint8_t ACD  : 1;   // Analog comparator disable
    }b;
    uint8_t raw;
}ACRC_t;

/*****************************************************************************/
/* Sleep mode Control register                                               */
/*****************************************************************************/

/**
 * @brief Defines the Sleep mode control register
 * 
 */
typedef union SMCR_Utag
{
    struct 
    {
        uint8_t SE : 1;         // Sleep enable
        uint8_t SM : 3;         // Sleep mode
        uint8_t reserved : 4;   // Reserved
    }b;
    uint8_t raw;
}SMCR_t;            // sleep mode control registers

/**
 * @brief Enumeration for sleep mode
 * 
 */
typedef enum SLEEP_MODE_Etag
{
    SM_IDLE = 0,
    SM_ADC_NOISE_REDUCTION,
    SM_POWER_DOWN,
    SM_POWER_SAVE,
    SM_STANDBY = 6, 
    SM_EXTERNAL_STANDBY = 7
}sleep_mode_e;

/*****************************************************************************/
/* MCU Registers                                                             */
/*****************************************************************************/

/**
 * @brief Defines the Atmega328P MCU registers
 * 
 */
typedef struct MCUxR_Ttag
{
    union MCUSR_Utag
    {
        struct
        {
            uint8_t PORF : 1;       // Power-on Reset Flag
            uint8_t EXTRF : 1;      // External Reset Flag
            uint8_t BORF : 1;       // Brown-out Reset Flag
            uint8_t WDRF : 1;       // Watchdog System Reset Flag
            uint8_t reserved : 4;   // reserved
        }b;
        uint8_t raw;
    }MCUSR_t;   // MCU Status Registers

    union MCUCR_Utag
    {
        struct
        {
            uint8_t IVCE : 1;       // Interrupt Vector Change Enable
            uint8_t IVSEL : 1;      // Interrupt Vector Select
            uint8_t reserved : 2;   // reserved
            uint8_t PUD : 1;        // Pull-up disabled
            uint8_t BODSE : 1;      // BOD Sleep 
            uint8_t BODS : 1;       // BOD Sleep Enable
        }b; 
        uint8_t raw;
    }MCURCc_t;   // MCU Control Registers
}MCUxR_t; 


/*****************************************************************************/
/* Store program memory                                                      */
/*****************************************************************************/

/**
 * @brief Define the store program memory control register
 * 
 */
typedef union SPMCSR_Utag
{
    struct
    {
        uint8_t SPMEN : 1;      // Store Program memory
        uint8_t PGERS : 1;      // Page Erase
        uint8_t PGWRT : 1;      // Page write
        uint8_t BLBSET : 1;     // Boot lock bit set
        uint8_t RWWSRE : 1;     // Read-While-Write Section Read Enable
        uint8_t SIGRD : 1;      // Signature Row Read
        uint8_t RWWSB : 1;      // Read-While-Write Section Busy
        uint8_t SPMIE : 1;      // SPM Interrupt Enable
    }b;
    uint8_t raw;
}SPMCSR_t;  // Store Program Memory Control and Status Register


/*****************************************************************************/
/* Watchdog controller                                                       */
/*****************************************************************************/

/**
 * @brief Defines the watchdog registers.
 * 
 */
typedef union WDTCSR_Utag
{
    struct {
        uint8_t WPDx : 3;   // Watchdog prescaler selector
        uint8_t WDE : 1;    // Watchdog System Reset enable
        uint8_t WDCE : 1;   // Watchdog Change enable
        uint8_t WDPh : 1;   // Watchdog enable 512/1024 prescaler
        uint8_t WDIE : 1;   // Watchdog Interrupt enable
        uint8_t WDIF : 1;   // Watchdog Interrupt flag
    }b;
    uint8_t raw;
}WDTCSR_t;

/*****************************************************************************/
/* Clock Prescale Register                                                   */
/*****************************************************************************/

/**
 * @brief Defining clock prescale register
 * 
 */
typedef union CLKPR_Utag
{
    struct {
        uint8_t CLKPSx : 4;     // Clock prescaler devision factor selector
        uint8_t reserved : 3;   // reserved
        uint8_t CLKPC : 1;      // Clock prescaler change enable
    }b;
    uint8_t raw;
}CLKPR_t;

typedef enum CLK_Prescaler_etag
{
    CLK_DIV_FACTOR_1 = 0,
    CLK_DIV_FACTOR_2,
    CLK_DIV_FACTOR_4,
    CLK_DIV_FACTOR_8,
    CLK_DIV_FACTOR_16,
    CLK_DIV_FACTOR_32,
    CLK_DIV_FACTOR_64,
    CLK_DIV_FACTOR_128,
    CLK_DIV_FACTOR_256
}CLK_Prescaler_e;

/*****************************************************************************/
/* Power Reduction Register                                                  */
/*****************************************************************************/

/**
 * @brief Defines Power Reduction Register
 * 
 */
typedef union PPR_ttag 
{
    struct {
        uint8_t PRADC : 1;          // Power Reduction ADC
        uint8_t PRUSART0 : 1;       // Power Reduction USART0 
        uint8_t PRSPI : 1;          // Power Redunction SPI
        uint8_t PRTIM1 : 1;         // Power Reduction Timer 1
        uint8_t reserved : 1;       // Reserved
        uint8_t PRTIM0 : 1;         // Power Reduction Timer 0 
        uint8_t PTRIM2 : 1;         // Power Reduction Timer 2
        uint8_t PRTWI : 1;          // Power Reduction I2C 
    }b;
    uint8_t raw;
}PPR_t;

/*****************************************************************************/
/* Oscillator Calibration Register                                           */
/*****************************************************************************/

/**
 * @brief Define the OSCCAL register
 * 
 */
typedef uint8_t OSCCAL_t;

/*****************************************************************************/
/* ADC Registers                                                             */
/*****************************************************************************/

/**
 * @brief Stucts defining the ADC register block.
 * 
 */
typedef struct ADC_ttag
{
    uint16_t Data_register;     // ADC Data register 
    union ADCSRA_t
    {
        struct
        {
            uint8_t ADPS : 3;   // ADC Prescaler Select bits
            uint8_t ADIE : 1;   // ADC Interrupt enable
            uint8_t ADIF : 1;   // ADC Interrupt flag
            uint8_t ADATE : 1;  // ADC Auto Trigger Enable
            uint8_t ADSC : 1;   // ADC Start Conversion
            uint8_t ADEN : 1;   // ADC Enable
        }b;
        uint8_t raw;
    }ADCSRA;                    // ADC Control and status register A

    union
    {
        struct
        {
            uint8_t ADTS : 3;       // ADC Auto Trigger source
            uint8_t reserved : 3;   // Reserved bit always 0
            uint8_t ACME : 1;       // Analog Comparator Multiplexer Enable
            uint8_t align : 1;      // Align bit, always 0
        }b;
        uint8_t raw;
    }ADCSRB;                    // ADC Control and status register B

    union
    {
        struct
        {
            uint8_t MUX : 4;        // Analog Channel Selection bit
            uint8_t reserved: 1;    // Reserved bit, always 0
            uint8_t ADLAR : 1;      // ADC Left Adjust result. 
            uint8_t REFS : 2;       // Reference Selection bits.
        }b;
        uint8_t raw;
    }ADMUX;                         // ADC Multiplexer Selection Register.
}ADC_t;

#define ADC_BASE_ADDRES (0x78U)

/**
 * @brief Enum defining the ADC Prescaler selection
 * 
 */
typedef enum ADPS_etag
{
    DIV_FACTOR_2 = 0,       // ADC Prescaler divition factor 2
    DIV_FACTOR_4 = 2,       // ADC Prescaler divition factor 4
    DIV_FACTOR_8 = 3,       // ADC Prescaler divition factor 8
    DIV_FACTOR_16 = 4,      // ADC Prescaler divition factor 16
    DIV_FACTOR_32 = 5,      // ADC Prescaler divition factor 32
    DIV_FACTOR_64 = 6,      // ADC Prescaler divition factor 64
    DIV_FACTOR_128 = 7      // ADC Prescaler divition factor 128
}APDS_e;

/**
 * @brief Enum defining the ADC auto trigger source selections
 * 
 */
typedef enum ADTS_etag
{
    FREE_RUNNING_MODE = 0,  // Free runnig mode
    ANALOG_COMPARATOR,      // Analog comparator
    EXTERNAL_IRQ_REQ_0,     // External Interrupt Request 0
    TIMER0_CMP_MATCH_A,     // Timer/Counter 0 Compare Match A
    TIMER0_OVERFLOW,        // Timer/Counter 0 Overflow
    TIMER1_CMP_MATCH_B,     // Timer/Counter 1 Compare Match B
    TIMER1_OVERFLOW,        // Timer/Counter 1 Overflow 
    TIMER1_CAP_EVENT,       // Timer/Counter 1 Capture Event
}ADTS_e;

/**
 * @brief Enum defining the ADC MUX input selection.
 * @note if you change the ADC input doing a conversion, the change will not be done
 *       before the conversion is done!
 * 
 */
typedef enum MUX_etag
{
    ADC0 = 0,       // ADC Pin 0
    ADC1,           // ADC Pin 1
    ADC2,           // ADC Pin 2
    ADC3,           // ADC Pin 3
    ADC4,           // ADC Pin 4
    ADC5,           // ADC Pin 5
    ADC6,           // ADC Pin 6
    ADC7,           // ADC Pin 7
    ADC8_Temp,      // ADC Pin 8 - Resered for Temp sensor!
    V1_1 = 14,      // 1.1 Volt (Vbg)
    GND = 15        // Ground (0V)
}MUX_e;

/**
 * @brief Enum defining the ADC's Reference voltage selection.
 * 
 */
typedef enum ADC_REFS_etag
{
    AREF = 0,           // Internal Vref turned off
    AV_cc,              // AV_cc with external capacitor at AREF pin
    INTERNAL_1_1V = 2,  // Internal 1.1 Voltage Reference with external Capacitro AREF Pin. 
}adc_refs_e;

/*****************************************************************************/
/* Digital Input Disable registers                                           */
/*****************************************************************************/

/**
 * @brief Stuct defining the Digital Input Disable registers.
 * 
 */
typedef struct DIDR_ttag
{
    union
    {
        struct
        {
            uint8_t ADC : 6;        // ADC pin 0:5
            uint8_t reserved : 2;   // reserved, always 0
        }b;
        uint8_t raw;
    }DIDR0;                         // Digital Input disable register 0

    union
    {
        struct 
        {
            uint8_t AINxD : 2;      // Digital Input disable 0:1
            uint8_t reserved : 6;   // reserved, always 0
        }b;
        uint8_t raw;
    }DIDR1;                         // Digital Input disable register 1

}DIDR_t;

/*****************************************************************************/
/* Asynchronous Status Register                                              */
/*****************************************************************************/

/**
 * @brief Union that define the Asynchronous Status register.
 * 
 */
typedef union ASSR_ttag
{
    struct
    {
        uint8_t TCR2BU : 2;     // Timer/Counter Control Register2 update busy A/B
        uint8_t OCR2BU : 2;     // Output Compare Register2 update busy A/B
        uint8_t TCN2UB : 1;     // Timer/Counter2 Update busy
        uint8_t AS2 : 1;        // Asynchronous Timer/Counter2
        uint8_t EXCLK : 1;      // Enable External Clock Input
        uint8_t align : 1;      // Align bit, always 0
    }b;
    uint8_t raw;
}ASSR_t;

/*****************************************************************************/
/* TWI(I2C) Registers                                                        */
/*****************************************************************************/

typedef struct TWI_ttag
{
    uint8_t TWBR;       // Bit rate Register
    
    union
    {
        struct
        {
            uint8_t TWPS : 2;       // Prescaler bits
            uint8_t reserved : 1;   // reserved bit, always 0
            uint8_t TWS : 5;        // Status code
        }b;
        uint8_t raw;
    }TWSR;                  // TWI Status Register

    union 
    {
        struct
        {
            uint8_t TWGCE : 1;      // TWI General Call Recognition enable bit
            uint8_t TWA : 7;        // TWI Slave address register
        }b;
        uint8_t raw;
    }TWAR;                  // TWI slave address register

    uint8_t TWDR;           // TWI Data register.

    union
    {
        struct
        {
            uint8_t TWIE : 1;       // TWI Interrupt enable
            uint8_t reserved : 1;   // reserved bit, always 0
            uint8_t TWEN : 1;       // TWI enable bit
            uint8_t TWWC : 1;       // TWI Write Collision flag
            uint8_t TWSTO : 1;      // TWI Stop Condition bit
            uint8_t TWSTA : 1;      // TWI Start condition
            uint8_t TWEA : 1;       // TWI Enable Acknoledge bit
            uint8_t TWINT : 1;      // TWI interrupt flag 
        }b;
        uint8_t raw;
    }TWCR;                  // TWI Control register

    union
    {
        struct
        {
            uint8_t reserved : 1;   // Reserved bit
            uint8_t TWAM: 7;        // TWI Address mask registe
        }b;
        uint8_t raw;
    }TWAMR;
}TWI_t;

/**
 * @brief enum defining the TWI Prescaler bit.
 * 
 * @note to figureout the prescaler and bite rate value use this formular:
 *          
 *          SCL_freq = (CPU clock) / (16 + (2 * TWBR) * Prescaler)
 * 
 */
typedef enum TWI_Prescaler_etag
{
    PRESCALER_1 = 0,
    PRESCALER_4,
    PRESCALER_16,
    PRESCALER_64
}TWI_Prescaler_e;

/**
 * @brief TWI status values from TWSR bits 7:3.
 * @note Values are the datasheet status codes shifted right by three.
 */
typedef enum TWS_Status_etag
{
    TWS_BUS_ERROR = 0x00U,                  // 0x00
    TWS_START = 0x01U,                      // 0x08
    TWS_REPEATED_START = 0x02U,             // 0x10
    TWS_MT_SLA_W_ACK = 0x03U,               // 0x18
    TWS_MT_SLA_W_NACK = 0x04U,              // 0x20
    TWS_MT_DATA_ACK = 0x05U,                // 0x28
    TWS_MT_DATA_NACK = 0x06U,               // 0x30
    TWS_ARBITRATION_LOST = 0x07U,           // 0x38
    TWS_MR_SLA_R_ACK = 0x08U,               // 0x40
    TWS_MR_SLA_R_NACK = 0x09U,              // 0x48
    TWS_MR_DATA_ACK = 0x0AU,                // 0x50
    TWS_MR_DATA_NACK = 0x0BU,               // 0x58
    TWS_SR_SLA_W_ACK = 0x0CU,               // 0x60
    TWS_SR_ARBITRATION_LOST_SLA_W_ACK = 0x0DU, // 0x68
    TWS_SR_GENERAL_CALL_ACK = 0x0EU,        // 0x70
    TWS_SR_ARBITRATION_LOST_GENERAL_CALL_ACK = 0x0FU, // 0x78
    TWS_SR_DATA_ACK = 0x10U,                // 0x80
    TWS_SR_DATA_NACK = 0x11U,               // 0x88
    TWS_SR_GENERAL_CALL_DATA_ACK = 0x12U,   // 0x90
    TWS_SR_GENERAL_CALL_DATA_NACK = 0x13U,  // 0x98
    TWS_SR_STOP_OR_REPEATED_START = 0x14U,  // 0xA0
    TWS_ST_SLA_R_ACK = 0x15U,               // 0xA8
    TWS_ST_ARBITRATION_LOST_SLA_R_ACK = 0x16U, // 0xB0
    TWS_ST_DATA_ACK = 0x17U,                // 0xB8
    TWS_ST_DATA_NACK = 0x18U,               // 0xC0
    TWS_ST_LAST_DATA_ACK = 0x19U,           // 0xC8
    TWS_NO_INFO = 0x1FU                    // 0xF8
} TWS_Status_e;

/*****************************************************************************/
/* UART register                                                             */
/*****************************************************************************/

/**
 * @brief Struct defining the UART register block
 * 
 */
typedef struct UART_ttag
{
    union
    {
        struct
        {
            uint8_t MPCM : 1;   // Multi-processor Communication mode.
            uint8_t U2X : 1;    // Double USART Transmission speed
            uint8_t UPE : 1;    // USART Parity Error 
            uint8_t DOR : 1;    // Data OverRun
            uint8_t FE : 1;     // Fram Error
            uint8_t UDRE : 1;   // USART Data Register empty
            uint8_t TXC : 1;    // USART Transmit Complete
            uint8_t RXC : 1;    // USART Receive Complete
        }b;
        uint8_t raw;
    } UCSR0A;                   // USART Control and status register A

    union
    {
        struct 
        {
            uint8_t TXB8 : 1;   // Transmit Data bit 8
            uint8_t RXB8 : 1;   // Receive Data bit 8 
            uint8_t UCSZn2 : 1; // 3th character size selector bit
            uint8_t TXEN : 1;   // Transmitter enable 
            uint8_t RXEN : 1;   // Receiver Enabel 
            uint8_t UDRIE : 1;  // USART Data register empty interrupt enable
            uint8_t TXCIE : 1;  // Tx Complete interrupt enable
            uint8_t RXCIE : 1;  // Rx Complete interrupt enable
        }b;
        uint8_t raw;
    } UCSR0B;                   // USART Control and status register B

    union
    {
        struct 
        {
            uint8_t UCPOL : 1;  // Clock polarity 0->Rising edge 1->Falling edge
            uint8_t UCSZ : 2;   // USART character size bit 0 and 1.
            uint8_t USBS : 1;   // Stop bit select 0->1-bit, 1->2-bit
            uint8_t UPM : 2;    // Parity mode 
            uint8_t UMSEL : 2;  // USART mode select
        }b;
        uint8_t raw;
    } UCSR0C;

    uint8_t align;  // Align byte
    union
    {
        struct
        {
            uint16_t baudrate : 12;     // baudrate 
            uint16_t unused : 4;        // Unused
        }b; 
        uint16_t raw;
    }UBRR;                              // USART baud rate register

    uint8_t UDR;                        // USART Data register
}UART_t;

/**
 * @brief Baudrate defining 
 * 
 */
#define Baudrate_bitmask (0x0FFF)


/**
 * @brief Enum definng the usart character size.
 * 
 */
typedef enum USART_bitsize_etag : uint8_t
{
    bitsize_5 = 0,      // Bitsize: 5
    bitsize_6,          // Bitsize: 6
    bitsize_7,          // Bitsize: 7
    bitsize_8,          // Bitsize: 8
    bitsize_9 = 7       // Bitsize: 9
}USART_bitsize_e;

/**
 * @brief Enum defining the usart parity.
 * 
 */
typedef enum USART_parity_etag : uint8_t 
{
    Disabled = 0,       // No Parity is used
    Even_Parity = 2,    // Even parity 
    Odd_Parity,         // Odd parity
}USART_parity_e;

/**
 * @brief Enum defining the USART mode
 * 
 */
typedef enum USART_mode_etag : uint8_t 
{
    Asynchronous = 0,       // Asynchronouse mode
    Synchronous,            // Synchronous mode
    Master_SPI = 3,          // Special MSPIM mode !
    Asynchronous_double,    // Asycnhronouse mode, with double speed
}USART_mode_e;


typedef enum USART_Stopbits_etag : uint8_t 
{
    STOPBIT_1 = 0,  // 1 stop bit
    STOPBIT_2,      // 2 stop bit
}USART_Stopbits_e;

/**
 * @brief enum defining the Usart polarity options
 * 
 */
typedef enum USART_Polarity_etag : uint8_t 
{
    Rising_edge = 0,
    Falling_edge,
}USART_pol_e;

/**
 * @brief Enum defining the USART interrupt mask.
 * 
 */
typedef enum USART_IRQ_Mask_etag : uint8_t 
{
    DISABLE_IRQ          = 0x0,
    USART_DATA_EMPTY_IRQ = 0x01,    // enable Data empty irq
    UART_TX_COMPLETE_IRQ = 0x02,    // enable Tx complete irq
    UART_RX_COMPLETE_IRQ = 0x04,    // enable Rx complete irq

    UART_DATA_EMPTY_TX_COMPLETE_IRQ = USART_DATA_EMPTY_IRQ | UART_TX_COMPLETE_IRQ, // enable both Data empty and Tx complete irq
    UART_DATA_EMPTY_RX_COMPLETE_IRQ = USART_DATA_EMPTY_IRQ | UART_RX_COMPLETE_IRQ, // enable both Data empty and Rx complete irq
    UART_RX_TX_COMPLETE_IRQ         = UART_TX_COMPLETE_IRQ | UART_RX_COMPLETE_IRQ, // enable both Tx and Rx complete irq

    UART_ALL_IRQ = USART_DATA_EMPTY_IRQ | UART_TX_COMPLETE_IRQ | UART_RX_COMPLETE_IRQ, // enable all irq
}USART_IRQ_Mask_e;

/**
 * @brief Enum defining the enable mask for the USART
 * @note if the USART dont enable either TX and RX it wont work!
 * 
 */
typedef enum USART_Enable_mask_etag : uint8_t 
{
    USART_ENABLE_TX = 0x01U,         // enable Tx side of the uart
    USART_ENABLE_RX = 0x02U,         // enable Rx side of the uart
    USART_ENABLE_ALL = 0x03U,        // enable both Tx and Rx.
}USART_Enable_mask_e;

/**
 * @brief Functionto convert baudrate to the ubrr register value
 * 
 * @param baud baudrate 
 * @param mode usart mode 
 * @return uint16_t ubrr register value
 */
static inline uint16_t baud_to_ubrr(uint32_t baud, USART_mode_e mode)
{
    uint16_t ubrr = 0;
    switch (mode)
    {
    case Asynchronous:
        ubrr = ((F_CPU/(16 * baud)) - 1);
        break;
    case Asynchronous_double:
        ubrr = ((F_CPU/(8 * baud)) - 1);
        break;
    case Synchronous:
        ubrr = (((F_CPU)/(2 * baud)) - 1);
    default:
        break;
    }

    return (ubrr & Baudrate_bitmask);
}


/**
 * @brief Enum defining the USART identification number. 
 * 
 */
typedef enum USART_id_etag : uint8_t
{
    USART0 = 0          // UART id 0
}USART_id_e;



/**
 * @brief Weak IRQ handler for all the interrupts in the Atmega328p
 * 
 */
__WEAK_IRQ void INT0_IRQ() {}        
__WEAK_IRQ void INT1_IRQ() {}        
__WEAK_IRQ void PCINT0_IRQ() {}      
__WEAK_IRQ void PCINT1_IRQ() {}      
__WEAK_IRQ void PCINT2_IRQ() {}      
__WEAK_IRQ void WDT_IRQ() {}         
__WEAK_IRQ void SPI_STC_IRQ() {}     
__WEAK_IRQ void ADC_IRQ() {}
__WEAK_IRQ void EE_READY_IRQ() {}    
__WEAK_IRQ void ANALOG_COMP_IRQ() {}
__WEAK_IRQ void TWI_IRQ() {}
__WEAK_IRQ void SPM_READY_IRQ() {}   