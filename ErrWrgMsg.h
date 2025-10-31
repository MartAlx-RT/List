#pragma once


#define _RESET_COLORS_ "\033[0m"

#define _GRAY_      "\033[90m"
#define _RED_       "\033[91m"
#define _GREEN_     "\033[92m"
#define _YELLOW_    "\033[93m"
#define _BLUE_      "\033[94m"
#define _MAGENTA_   "\033[95m"
#define _CYAN_      "\033[96m"
#define _WHITE_     "\033[97m"

#define colorize(expr, col) \
col expr _RESET_COLORS_

#define print_err_msg(err_text) \
printf(colorize("Error\t", _RED_) colorize(err_text, _YELLOW_))

#define print_location(file, line) \
printf(colorize("%s:%u\n",_GRAY_),file, line+1)

#define print_wrg_msg(wrg_text) \
printf(colorize("Warning\t", _CYAN_) colorize(wrg_text, _GRAY_))

