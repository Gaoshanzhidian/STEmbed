#define OLED_SCROLL_LEFT 1
#define OLED_SCROLL_RIGHT 0
#define OLED_cmd_Scroll_Screen(direction,start_page,interval,end_page) (0x26 |(direction)),0x00,0x0##start_page,interval,0x0##end_page
OLED_cmd_Scroll_Screen(OLED_SCROLL_RIGHT,1,2,3)
