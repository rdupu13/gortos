/** ---------------------------------------------------------------------------
 * 
 * GORTOS
 * gort menu system
 * 
 * created by rdupu13
 * 
 * @file menu.c
 *
----------------------------------------------------------------------------- */

//-----------------------------------------------------------------------------
//  LIBRARIES
//-----------------------------------------------------------------------------

#include "kernel/menu.h"

// devices
#include "devices/dial.h"
#include "devices/lcd.h"
#include "devices/rot.h"
#include "devices/rtc.h"
#include "devices/temp.h"

// drivers
#include "drivers/patterns.h"

// kernel
#include "kernel/gio.h"
#include "kernel/gstr.h"
#include "kernel/gsys.h"


//-----------------------------------------------------------------------------
//  GLOBAL VARIABLES
//-----------------------------------------------------------------------------

unsigned char cur_menu;
unsigned char cur_opt;

char menu_main_txt[] = 
"\
\x02                  \0\
Window Size        \0\
LCD Contrast       \0\
RTC Settings       \0\
Cursor     on \x01off \0\
Blink      on \x01off \
";

char menu_rtc_txt[] = 
"\
\x02                  \0\
Year               \0\
Month              \0\
Date               \0\
Hour               \0\
Minute             \0\
Second             \
";

char period_str[] = "0.0 s";
char temp_str[] = "00.0\xDF";


//-----------------------------------------------------------------------------
//  FUNCTIONS
//-----------------------------------------------------------------------------

void menu_print_row(unsigned int row);
void menu_num_input(void);


/**
 * @brief 
 * 
 * @return 
 */
void menu_init(void)
{
    menu_sel(0);
    menu_update();
}

/**
 * @brief
 * 
 * @return 
 */
void menu_update(void)
{
    char *dec_window_size;

    lcd_contrast_set(lcd_contrast);
    lcd_cursor_show(lcd_cursor_on);
    lcd_cursor_blink(lcd_cursor_blink_on);
    
    if (cur_opt != rot_val) {
        cur_opt = rot_val;
    }

    // write in current values ----------------------------
    // temperature window size
    dec_window_size = uint_to_dec(window_size);
    if (gstr_len(dec_window_size) < 2) {
        menu_main_txt[TWIN_INDEX] = '0';
        menu_main_txt[TWIN_INDEX + 1] = dec_window_size[0];
    } else {
        menu_main_txt[TWIN_INDEX] = dec_window_size[0];
        menu_main_txt[TWIN_INDEX + 1] = dec_window_size[1];
    }
    // lcd contrast
    menu_main_txt[LCDC_INDEX] = *uint_to_dec(lcd_contrast);
    // lcd cursor
    if (lcd_cursor_on) {
        menu_main_txt[LCDCRON_INDEX] = '\x01';
        menu_main_txt[LCDCROFF_INDEX] = ' ';
    } else {
        menu_main_txt[LCDCRON_INDEX] = ' ';
        menu_main_txt[LCDCROFF_INDEX] = '\x01';
    }
    // lcd cursor blink
    if (lcd_cursor_blink_on) {
        menu_main_txt[LCDCRBKON_INDEX] = '\x01';
        menu_main_txt[LCDCRBKOFF_INDEX] = ' ';
    } else {
        menu_main_txt[LCDCRBKON_INDEX] = ' ';
        menu_main_txt[LCDCRBKOFF_INDEX] = '\x01';
    }
    //TODO: rtc date/time
    // ----------------------------------------------------

    // scroll through menu if length >4
    unsigned char os, n;
    if (cur_opt >= NUM_LINES) {
        os = cur_opt - NUM_LINES + 1;
        n = cur_opt + 1;
    } else {
        os = 0;
        n = NUM_LINES;
    }

    // print visible rows
    gout = 1;
    ghome();
    for (unsigned char r = os; r < n; r++) {
        menu_print_row(r);
    }
    gout = 0;
}

/**
 * @brief 
 * 
 * @return 
 */
void menu_sel(unsigned char sel)
{
    if (sel > NUM_MENUS) {
        sel = NUM_MENUS;
    }
    
    switch (sel) {
        case 0: rot_set(0, 1); break;
        case 1: rot_set(0, 6); break;
        case 2: rot_set(0, 7); break;
        default: break;
    }

    cur_opt = 0;
    cur_menu = sel;
}

/**
 * @brief 
 * 
 * @return 
 */
void menu_pressed(void)
{
    switch (cur_menu)
    {
        // main screen
        case 0:
        menu_sel(1);
        break;
        
        // main menu
        case 1:
        switch (cur_opt)
        {
            case 0: menu_sel(0); break;
            case 1: menu_num_input(); break;
            case 2: break; // TODO: get input from dial for lcd contrast
            case 3: menu_sel(2); break;
            case 4: lcd_cursor_on ^= 1; break;
            case 5: lcd_cursor_blink_on ^= 1; break;
            default: break;
        }
        break;

        // rtc settings
        case 2:
        switch (cur_opt)
        {
            case 0: menu_sel(1); break;
            case 1: break; // TODO: get input from dial for year
            case 2: break; // TODO: get input from dial for month
            case 3: break; // TODO: get input from dial for date
            case 4: break; // TODO: get input from dial for hour
            case 5: break; // TODO: get input from dial for minute
            case 6: break; // TODO: get input from dial for second
            default: break;
        }
        break;
        default: break;
    }
}

/**
 * @brief
 * 
 * @param 
 * 
 * @return none
 */
void menu_print_row(unsigned int row)
{
    char *raw_temp_str;
    char *dec_window_size;

    switch (cur_menu)
    {
        case 0:
        switch (row)
        {    
            // row 0: current pattern name ------------------------
            case 0:
            helloworld("\x01\x02\x03 ");
            helloworld(cur_pattern_name); // TODO: fix how this renders
            helloworld("      \n");
            break;
            // ----------------------------------------------------

            // row 1: led patterns + heartbeat period -------------
            case 1:
            helloworld("Period = ");
            char *raw_period_str = uint_to_dec(pot_get(1));
            if (gstr_len(raw_period_str) < 3) {
                period_str[0] = '0';
                period_str[2] = raw_period_str[0];
            } else {
                period_str[0] = raw_period_str[0];
                period_str[2] = raw_period_str[1];
            }
            helloworld(period_str);
            helloworld("\n");
            break;
            // ----------------------------------------------------

            // row 2: temperature reading in celsius --------------
            //      + averaging window size
            case 2:
            raw_temp_str = uint_to_dec(cur_temp);
            if (gstr_len(raw_temp_str) < 3) {
                temp_str[0] = '0';
                temp_str[1] = raw_temp_str[0];
                temp_str[3] = raw_temp_str[1];
            } else {
                temp_str[0] = raw_temp_str[0];
                temp_str[1] = raw_temp_str[1];
                temp_str[3] = raw_temp_str[2];
            }
            helloworld(temp_str);
            helloworld("C       ");
            helloworld("N = ");
            dec_window_size = uint_to_dec(window_size);
            if (gstr_len(dec_window_size) < 2) {
                helloworld("0"); // stupid required leading zero
            }
            helloworld(dec_window_size);
            helloworld("\n");
            break;
            // ----------------------------------------------------

            // row 3: print system time ---------------------------
            case 3:
            print_systime();
            break;
            // ----------------------------------------------------

            default: break;
        }
        break;
        
        case 1:
        if (cur_opt == row) {
            helloworld("\x03");
        } else {
            helloworld(" ");
        }
        helloworld((char *) (menu_main_txt + ((row << 4) + (row << 2))));
        break;

        case 2:
        if (cur_opt == row) {
            helloworld("\x03");
        } else {
            helloworld(" ");
        }
        helloworld((char *) (menu_rtc_txt + ((row << 4) + (row << 2))));
        break;

        default: break;
    }
}

/**
 * @brief 
 * 
 * @param 
 * 
 * @return none
 */
void menu_num_input(void)
{
    
}
//-----------------------------------------------------------------------------
//  END OF CODE
//-----------------------------------------------------------------------------
