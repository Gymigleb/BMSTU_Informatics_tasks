#ifndef MENU_BY_GYMI1233
#define MENU_BY_GYMI1233

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define LEN_OF_MENU_ITEM_NAME 16
#define LEN_OF_MENU_ITEM_MESSAGE 64
#define ERROR_STREAM stderr

typedef struct {
	char tag;
	char name[LEN_OF_MENU_ITEM_NAME];
	char message[LEN_OF_MENU_ITEM_MESSAGE];
	void *pointer_to_func;
} menu_item;

void print_str_centered(FILE *out_stream,
		char *str, char sep, int len_of_pr_field) {
	int len_of_str = strlen(str);
	if (len_of_pr_field < len_of_str) {
		fprintf(ERROR_STREAM,
			"ERROR: in func print_str_centered len of printing field "
			"lower then len of printing string!");
		exit(-1);
	}

	for (int i = 0; i < len_of_pr_field;) {
		if (i == len_of_pr_field / 2 - len_of_str / 2) {
			fprintf(out_stream, "%s", str);
			i += len_of_str;
		}
		else {
			fprintf(out_stream, "%c", sep);
			i++;
		}
	}
}


int menu_print(FILE *out_stream, menu_item *menu, size_t n) {
	if (menu == NULL) {
		fprintf(ERROR_STREAM,
			"ERROR: NULL pointer to menu arr in func menu_print!\n");
		exit(-1);
	}
	
	int menu_str_len = 4 + LEN_OF_MENU_ITEM_MESSAGE;
	fprintf(out_stream, "#=#");
	print_str_centered(out_stream, "MENU", '=', menu_str_len - 4);
	fprintf(out_stream, "#\n");
	
	for (size_t i = 0; i < n; i++) {
		fprintf(out_stream, "|%c|", menu[i].tag);
		print_str_centered(out_stream, menu[i].message, ' ',
				   LEN_OF_MENU_ITEM_MESSAGE);
		fprintf(out_stream, "|\n+-+");
		print_str_centered(out_stream, "-", '-', menu_str_len - 4);
		fprintf(out_stream, "+\n");
	}
}

#endif // MENU_BY_GYMI1233
