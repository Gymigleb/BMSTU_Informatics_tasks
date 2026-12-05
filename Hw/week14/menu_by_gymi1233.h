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
	char message[LEN_OF_MENU_ITEM_MESSAGE];
	void (*pointer_to_func)(void *data);
} menu_item;


typedef struct {	
	char name[LEN_OF_MENU_ITEM_NAME];
	menu_item *items;
	int num_of_items;
} menu_page;

int print_str_centered(FILE *out_stream, char *str, char sep, int len_of_pr_field);
int menu_print(FILE *out_stream, menu_item *menu, size_t n);
int find_menu_item_by_tag(menu_item *menu, size_t n, char tag);
int menu_do_event(menu_item *menu, size_t n, char tag_of_cur_event, void *data);
char menu_get_tag_from_user(FILE *inp_stream, FILE *out_stream,
		menu_item *menu, size_t n, char *message);

int print_str_centered(FILE *out_stream,
		char *str, char sep, int len_of_pr_field) {
	int len_of_str = strlen(str);
	if (len_of_pr_field < len_of_str) {
		fprintf(ERROR_STREAM,
			"ERROR: in func print_str_centered len of printing field "
			"lower then len of printing string!\n");
		return -1;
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
		return -1;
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
	fputc('\n', out_stream);
	return 0;
}


int find_menu_item_by_tag(menu_item *menu, size_t n, char tag) {
	for (size_t i = 0; i < n; i++) {
		if (menu[i].tag == tag) {
			return i;
		}
	}
	return -1;
}


int menu_do_event(menu_item *menu, size_t n, char tag_of_cur_event,
		void *data) {
	int i = find_menu_item_by_tag(menu, n, tag_of_cur_event);

	if (i == -1) {
		fprintf(ERROR_STREAM,
			"ERROR: in func menu_do_event in menu no "
			"menu_item with tag '%c'!\n",
			tag_of_cur_event);
		return -1;
	}
	else {
		menu[i].pointer_to_func(data);
		return 0;
	}
}


char menu_get_tag_from_user(FILE *inp_stream, FILE *out_stream,
		menu_item *menu, size_t n, char *message) {
	char user_char;

	fprintf(out_stream, "%s", message);
	while (true) {
		fscanf(inp_stream, "%c", &user_char);
		while (fgetc(inp_stream) != '\n');

		int i = find_menu_item_by_tag(menu, n, user_char);

		if (i == -1) {
			fprintf(out_stream,
				"Uncorrect input, try one more time.\n");
			fprintf(out_stream, "%s", message);
		}
		else {return user_char;}
	}
}

#endif // MENU_BY_GYMI1233
