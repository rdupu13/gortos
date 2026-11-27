/** ---------------------------------------------------------------------------
 * 
 * GORTOS
 * lcd driver library
 * 
 * created by rdupu13
 * 
 * @file lcd.h
 *
----------------------------------------------------------------------------- */

//-----------------------------------------------------------------------------
//  HEADER DEFINITION
//-----------------------------------------------------------------------------

#ifndef LCD_H
#define LCD_H


//-----------------------------------------------------------------------------
//  LIBRARIES
//-----------------------------------------------------------------------------

#include "hw/pfc.h"


//-----------------------------------------------------------------------------
//  MACROS
//-----------------------------------------------------------------------------

// device specific ----------------------------------------
// nhd-0420az-fl-ybw-33v3 -------------
#ifdef LCD_NHD_0420AZ_FL_YBW_33V3

#define NUM_COLS    20
#define NUM_LINES   4

#endif
// ------------------------------------
// --------------------------------------------------------

#define MAX_CONTRAST 7
#define MIN_CONTRAST 0

extern unsigned char lcd_contrast;
extern unsigned char lcd_cursor_on;
extern unsigned char lcd_cursor_blink_on;

extern unsigned char smile_char[8];
extern unsigned char gort_char[8];
extern unsigned char star_char[8];
extern unsigned char heart_char[8];


//-----------------------------------------------------------------------------
//  FUNCTION PROTOTYPES
//-----------------------------------------------------------------------------

int lcd_init(void); // initialize lcd

int lcd_write(unsigned char *arr);
int lcd_clear(void);
int lcd_test(void);

int lcd_cursor_show(unsigned char state);
int lcd_cursor_blink(unsigned char state);
int lcd_cursor_goto(
    unsigned char row,
    unsigned char col
);

int lcd_contrast_set(unsigned char val);

int lcd_char_set(
    unsigned char addr,
    unsigned char *char_data
);

#endif
//-----------------------------------------------------------------------------
//  END OF CODE
//-----------------------------------------------------------------------------
