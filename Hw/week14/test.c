#include "menu_by_gymi1233.h"

void pq(void *data) {
	int *n = (int *) data;
	printf("q %d\n");
}

int main() {
	menu_item a[3];
	int n = 3;

	a[0].tag = 'q';
	strcpy(a[0].message, "pres q to exit");
	a[0].pointer_to_func = pq;

	a[1].tag = 'w';
	strcpy(a[1].message, "wex");

	a[2].tag = 'e';
	strcpy(a[2].message, "exort");


	// print_str_centered(stdout, "qwer", '|', 8);
	menu_print(stdout, a, 3);
	
	char c;
	while (true) {
		c = menu_get_tag_from_user(stdin, stdout, a, 3, "qwe: ");
		printf("%c\n", c);	
		menu_do_event(a, 3, c, &n);
	}
}
