/** ---------------------------------------------------------------------------
 * 
 * GORTOS
 * gort menu system
 * 
 * created by rdupu13
 * 
 * @file menu.h
 *
----------------------------------------------------------------------------- */

//-----------------------------------------------------------------------------
//  HEADER DEFINITION
//-----------------------------------------------------------------------------

#ifndef MENU_H
#define MENU_H


//-----------------------------------------------------------------------------
//  LIBRARIES
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  MACROS
//-----------------------------------------------------------------------------

#define NUM_MENUS           2
#define CYCLIC_MENU         0
#define MAIN_SCREEN_LEN     1

#define MAIN_MENU_LEN       6
#define TWIN_INDEX          37
#define TWIN_ROW            1
#define LCDC_INDEX          58
#define LCDC_ROW            2
#define LCDCRON_INDEX       90
#define LCDCROFF_INDEX      94
#define LCDCRBKON_INDEX     110
#define LCDCRBKOFF_INDEX    114

#define RTC_MENU_LEN        7
#define RTCYEAR_INDEX       37
#define RTCYEAR_ROW         1
#define RTCMONTH_INDEX      57
#define RTCMONTH_ROW        2
#define RTCDATE_INDEX       77
#define RTCDATE_ROW         3
#define RTCHOUR_INDEX       97
#define RTCHOUR_ROW         4
#define RTCMIN_INDEX        117
#define RTCMIN_ROW          5
#define RTCSEC_INDEX        137
#define RTCSEC_ROW          6
//-----------------------------------------------------------------------------
//  FUNCTION PROTOTYPES
//-----------------------------------------------------------------------------

//extern char *period_str;
//extern char *temp_str;


void menu_init(void);

void menu_update(void);
void menu_sel(unsigned char sel);
void menu_pressed(void);

#endif
//-----------------------------------------------------------------------------
//  END OF CODE
//-----------------------------------------------------------------------------
