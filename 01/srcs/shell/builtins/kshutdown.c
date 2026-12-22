#include "builtins.h"

void	kshutdown() {
	port_word_out(0x604, 0x2000); // ACPI PM1a (QEMU) : SLP_EN
}
