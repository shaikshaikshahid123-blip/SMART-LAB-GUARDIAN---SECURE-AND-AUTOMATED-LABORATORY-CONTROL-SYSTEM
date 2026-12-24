/******************************************************************************
 * File Name    : macros.h
 * Project      : SMARTLAB GUARDIAN
 * Description  : Common macros for register-level bit and byte operations.
 * Target MCU   : LPC2148 (ARM7)
 ******************************************************************************/

#ifndef MACROS_H
#define MACROS_H

/*===========================================================================
 * Macro Name : WRITEBYTE
 * Description: Writes an 8-bit value into a specified byte position
 *              of a register without modifying the remaining bits.
 *
 * Parameters :
 *   WORD  - Destination register.
 *   STBIT - Starting bit position.
 *   BYTE  - 8-bit data to be written.
 *
 * Example    : WRITEBYTE(IOPIN0, 8, 0x55);
 *===========================================================================*/
#define WRITEBYTE(WORD, STBIT, BYTE) \
    ((WORD) = (((WORD) & ~(0xFFU << (STBIT))) | \
              (((BYTE) & 0xFFU) << (STBIT))))

/*===========================================================================
 * Macro Name : READBIT
 * Description: Reads the value of a specific bit from a register.
 *
 * Parameters :
 *   WORD - Source register.
 *   BIT  - Bit position to be read.
 *
 * Returns    : 0 if the bit is LOW, 1 if the bit is HIGH.
 *
 * Example    : value = READBIT(IOPIN0, 10);
 *===========================================================================*/
#define READBIT(WORD, BIT) \
    (((WORD) >> (BIT)) & 1U)

#endif /* MACROS_H */
