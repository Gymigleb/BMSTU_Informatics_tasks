#include "menu_by_gymi1233.h"

int main() {
	menu_item a[3];
	a[0].tag = 'q';
	strcpy(a[0].message, "pres q to exit");
	a[1].tag = 'w';
	strcpy(a[1].message, "wex");
	a[2].tag = 'e';
	strcpy(a[2].message, "exort");

	// print_str_centered(stdout, "qwer", '|', 8);
	menu_print(stdout, a, 3);
}
