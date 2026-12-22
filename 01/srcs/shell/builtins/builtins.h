#pragma once
#include "../../tty/tty.h"
#include "../../tty/tty_manager.h"
#include "../../utils/printk.h"
#include "../../drivers/ports.h"
#include "../../cpu/timer.h"

void	bonjour42();
void	zeta(const uint32_t nb);
void	kreboot();
void	kshutdown();
void    kpoppy();
void    kdump();
void    klendar();

typedef struct time_s {

	const char		*month;
	const char		*weekday;
	unsigned int	year;
	unsigned char	seconds;
	unsigned char	minutes;
	unsigned char	hours;
	unsigned char	day;
	unsigned char	month_nb;	// 1 = Janvier
	unsigned char	weekday_nb;	// 0 = Dimanche
	unsigned char	utc_offset;

}	time_t;
