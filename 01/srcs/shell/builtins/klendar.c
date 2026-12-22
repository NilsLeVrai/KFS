#include "builtins.h"
#include "../../utils/string.h"
#include "../../utils/stdint.h"

static inline uint8_t port_byte_in_int(uint16_t port) {
    uint8_t result;
    __asm__ volatile ("in %%dx, %%al" : "=a" (result) : "d" (port));
    return result;
}

static inline void port_byte_out_int(uint16_t port, uint8_t data) {
    __asm__ volatile ("out %%al, %%dx" : : "a" (data), "d" (port));
}

static uint8_t bcd_to_bin(uint8_t value) {
	uint8_t ret = ( (value & 0xF0) >> 1) + ( (value & 0xF0) >> 3) + (value & 0xf); //osdev
	return ret;
}

static const int8_t *get_weekday(uint8_t idx) {
	static const int8_t *weekdays[] = {"Dimanche", "Lundi", "Mardi", "Mercredi", "Jeudi", "Vendredi", "Samedi"};
	return (weekdays[idx % 7]); // idx : 0 = Dimanche ... 6 = Samedi
}
static const int8_t *get_month(uint8_t month) {
	static const int8_t *months[] = {"Janvier", "Fevrier", "Mars", "Avril", "Mai", "Juin", "Juillet", "Aout", "Septembre", "Octobre", "Novembre", "Decembre"};
	return (months[month - 1]);
}

static uint32_t get_year(uint8_t value) {
	uint8_t year = bcd_to_bin(value);
	return year + 2000;
}

static uint8_t days_in_month(uint8_t month, uint32_t year) {
	static const uint8_t days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	if (month == 2 && year % 4 == 0) // suffisant : le RTC ne couvre que 2000-2099
		return (29);
	return (days[month - 1]);
}

// heure d'ete : du dernier dimanche de mars au dernier dimanche d'octobre, a 01:00 UTC
static bool is_summer_time(const time_t *time) {
	uint8_t	last_sunday;
	bool	changed;

	if (time->month_nb != 3 && time->month_nb != 10)
		return (time->month_nb > 3 && time->month_nb < 10);
	last_sunday = 31 - (time->weekday_nb + 31 - time->day) % 7; // mars et octobre ont 31 jours
	changed = time->day > last_sunday || (time->day == last_sunday && time->hours >= 1);
	return (time->month_nb == 3 ? changed : !changed);
}

// le RTC est en UTC : ajoute le decalage et le reporte sur le jour, le mois et l'annee
static void utc_to_local(time_t *time) {
	time->utc_offset = is_summer_time(time) ? 2 : 1;
	time->hours += time->utc_offset;
	if (time->hours < 24)
		return ;
	time->hours -= 24;
	time->weekday_nb = (time->weekday_nb + 1) % 7;
	if (++time->day <= days_in_month(time->month_nb, time->year))
		return ;
	time->day = 1;
	if (++time->month_nb <= 12)
		return ;
	time->month_nb = 1;
	time->year++;
}

static void init_time(time_t *time) {
    port_byte_out_int(0x70, 0x00);
    time->seconds = port_byte_in_int(0x71);

    port_byte_out_int(0x70, 0x02);
    time->minutes = port_byte_in_int(0x71);

    port_byte_out_int(0x70, 0x04);
    time->hours = bcd_to_bin(port_byte_in_int(0x71));

    port_byte_out_int(0x70, 0x06);
    time->weekday_nb = bcd_to_bin(port_byte_in_int(0x71)) - 1; // RTC : 1 = Dimanche

    port_byte_out_int(0x70, 0x07);
    time->day = bcd_to_bin(port_byte_in_int(0x71));

    port_byte_out_int(0x70, 0x08);
    time->month_nb = bcd_to_bin(port_byte_in_int(0x71));

    port_byte_out_int(0x70, 0x09);
    time->year = get_year(port_byte_in_int(0x71));

    utc_to_local(time);
    time->weekday = get_weekday(time->weekday_nb);
    time->month = get_month(time->month_nb);
}

static void printk_month(tty_t *t, time_t *time) {

	int32_t	i;
	uint32_t	len_month;
	uint32_t	len_padding;

	i = 0;
	len_month = kstrlen((uint8_t *)time->month) + 5;
	len_padding = (20 - len_month) / 2;
	while (i++ < len_padding)
		printk(t, " ");
	printk(t, "%s %d\n", time->month, time->year);
	printk(t, " Di Lu Ma Me Je Ve Sa\n");

	int32_t wday = time->weekday_nb;                             // 5 (27 nov)
	int32_t day_int = time->day;                                 // 27
	int32_t first_day_int = (wday - (day_int - 1) % 7 + 7) % 7;  // 0
	int32_t last_day = days_in_month(time->month_nb, time->year);
	i = 0;
	while (i++ < first_day_int) {
		printk(t, "   ");
	}
	i = 1;
	int8_t ogBg = t->bg_color_default;
	int8_t ogFg = t->fg_color_default;
	while (i <= last_day) {
		printk(t, i < 10 ? "  " : " ");
		if (i == day_int) {
			t->bg_color_default = 1;
			t->fg_color_default = 0;
		}
		printk(t, "%d", i);
		t->bg_color_default = ogBg;
		t->fg_color_default = ogFg;
		if ((first_day_int + i) % 7 == 0)
			printk(t, "\n");
		i++;
	}
	printk(t, "\n");
}

/*
trouver jour + date ex: 6 + dimanche
trouver le premier jour du mois ex: mardi

*/

void klendar() {

	tty_t	*t;
	time_t	time;

	t = tty_current();
	init_time(&time);

    printk(t, "%s %02u %s %d %02u:%02x:%02x UTC+%d\n", time.weekday, time.day, time.month, time.year, time.hours, time.minutes, time.seconds, time.utc_offset);
	printk_month(t, &time);
}
