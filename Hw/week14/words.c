#include "menu_by_gymi1233.h"
#include <stdio.h>
#include <time.h>

#define SIZE_OF_FILES_NAMES 64
#define LEN_OF_RAND_WORDS 16
#define NUM_OF_RAND_WORDS 5

void make_file_rnd_w(void *data);
void show_file_rnd_w(void *data);
void stop_programm(void *data);
char make_rand_char();


char make_rand_char() {
	return (char) (32 + rand() % (126 - 32 + 1));
}

void show_file_rnd_w(void *data) {
	void **dp = (void **) data;
	char buf[LEN_OF_RAND_WORDS+2];
	char *p_name_file_rnd_w = (char *)dp[1];
	char name_file_rnd_w[SIZE_OF_FILES_NAMES];
	strcpy(name_file_rnd_w, p_name_file_rnd_w);
	
	FILE * file_rnd_w = fopen(p_name_file_rnd_w, "r");
	if (file_rnd_w == NULL) {
		fprintf(ERROR_STREAM,
			"ERROR: cant open file of random words with name \"%s\"!",
			name_file_rnd_w);
		exit(-1);
	}
	
	fprintf(stdout, "===");
	print_str_centered(stdout, name_file_rnd_w, '=', SIZE_OF_FILES_NAMES);
	fprintf(stdout, "===\n");

	while (fgets(buf, sizeof(buf), file_rnd_w) != NULL) {
		fprintf(stdout, "-> %s", buf);
	}
	fprintf(stdout, "\n");

	fclose(file_rnd_w); file_rnd_w = NULL;
}


void make_file_rnd_w(void *data) {
	void **dp = (void **) data;
	char *p_name_file_rnd_w = (char *)dp[1];
	char name_file_rnd_w[SIZE_OF_FILES_NAMES];
	strcpy(name_file_rnd_w, p_name_file_rnd_w);
	
	FILE * file_rnd_w = fopen(p_name_file_rnd_w, "w");
	if (file_rnd_w == NULL) {
		fprintf(ERROR_STREAM,
			"ERROR: cant open file of random words with name \"%s\"!",
			name_file_rnd_w);
		exit(-1);
	}
	
	// printf("%s\n", name_file_rnd_w);
	
	fprintf(stdout, "Start randoming\n");
	for (int i = 0; i < NUM_OF_RAND_WORDS; i++) {
		for (int j = 0; j < LEN_OF_RAND_WORDS; j++) {
			fprintf(file_rnd_w, "%c", make_rand_char());
		}
		fprintf(file_rnd_w, "\n");
	}
	fprintf(stdout, "Stop randoming\n\n");

	fclose(file_rnd_w); file_rnd_w = NULL;
}


void stop_programm(void *data) {
	exit(0);
}


void go_to_main_menu(void *data) {
	void **dp = (void **) data;
	*(int*)dp[0] = 0;
}

void go_to_rf_menu(void *data) {
	void **dp = (void **) data;
	*(int*)dp[0] = 1;
}

void go_to_outf_menu(void *data) {
	void **dp = (void **) data;
	*(int*)dp[0] = 2;
}


void rename_inp_f(void *data) {
	void **dp = (void **) data;
	char *p_name_file_rnd_w = (char *)dp[1];
	char name_file_rnd_w[SIZE_OF_FILES_NAMES];
	char new_file_name[SIZE_OF_FILES_NAMES];
	strcpy(name_file_rnd_w, p_name_file_rnd_w);
	
	FILE * file_rnd_w = fopen(p_name_file_rnd_w, "r");
	if (file_rnd_w == NULL) {
		fprintf(ERROR_STREAM,
			"ERROR: cant open file of random words with name \"%s\"!",
			name_file_rnd_w);
		exit(-1);
	}
	
	fprintf(stdout, "type new name of file: ");
	
	while (fscanf(stdin, "%s", &new_file_name) != 1) {
		fprintf(stdout, "type new name of file: ");
		while (fgetc(stdin) != '\n');
	}

	// printf("%s", new_file_name);
	
	char buf[LEN_OF_RAND_WORDS+2];
	FILE *new_file = fopen(new_file_name, "w");
	while (fgets(buf, sizeof(buf), file_rnd_w) != NULL) {
		fprintf(new_file, "%s", buf);
	}
	while (fgetc(stdin) != '\n');
	remove(name_file_rnd_w);
	strcpy(p_name_file_rnd_w, new_file_name);

	fclose(file_rnd_w); file_rnd_w = NULL;
	fclose(new_file); new_file = NULL;
}


int main() {
	srand(time(NULL));
	char name_file_rnd_w[SIZE_OF_FILES_NAMES]; // name of file with rand words
	strcpy(name_file_rnd_w, "rand_words.txt");
	char name_file_output[SIZE_OF_FILES_NAMES]; // name of output file
	strcpy(name_file_output, "output.txt");

	int current_page = 0; // 0 main page
			      // 1 make random file page
			      // 2 make output file page
	
	int num_of_data = 3;
	void *data[num_of_data]; 
	data[0]	= (void*) &current_page; 
	data[1] = (void*) &name_file_rnd_w; // input file (file with rnd w)

	int n_m = 3; // num of menu_items on main page
	menu_item main_page[n_m];
	
	main_page[0].tag = 'r';
	strcpy(main_page[0].message, "work with file of Random words (input)");
	main_page[0].pointer_to_func = go_to_rf_menu;
	
	main_page[1].tag = 'o';
	strcpy(main_page[1].message, "work with Output file");
	main_page[1].pointer_to_func = go_to_outf_menu;
	
	main_page[2].tag = 'q';
	strcpy(main_page[2].message, "Quit");
	main_page[2].pointer_to_func = stop_programm;

	// menu_print(stdout, main_page, n_m); //

	//make_file_rnd_w(data);
	
	int n_mrf = 4; // num of menu_items on make random file page
	menu_item mrf_page[n_mrf];
	
	mrf_page[0].tag = 'c';
	strcpy(mrf_page[0].message,
		"Change name of current file with random words");
	mrf_page[0].pointer_to_func = rename_inp_f;
	
	mrf_page[1].tag = 's';
	strcpy(mrf_page[1].message, "Show file of random words");
	mrf_page[1].pointer_to_func = show_file_rnd_w;
		
	mrf_page[2].tag = 'r';
	strcpy(mrf_page[2].message, "Reroll words in file with random words");
	mrf_page[2].pointer_to_func = make_file_rnd_w;

	mrf_page[3].tag = 'b';
	strcpy(mrf_page[3].message, "go Back to main menu");
	mrf_page[3].pointer_to_func = go_to_main_menu;

	// menu_print(stdout, mrf_page, n_mrf); /
	//
	// make_file_rnd_w(data); //
	// show_file_rnd_w(data); //
		
	int num_of_pages = 3;
	int num_mi_p[num_of_pages]; // arr of number menu_items for every page
	menu_item *menu[num_of_pages];
	menu[0] = &main_page[0];
	num_mi_p[0] = n_m;
	menu[1] = &mrf_page[0];
	num_mi_p[1] = n_mrf;

	char char_from_user;
	while (true) {
		menu_print(stdout, menu[current_page], num_mi_p[current_page]);
		char_from_user = menu_get_tag_from_user(stdin, stdout,
				menu[current_page], num_mi_p[current_page],
				"Your choise: ");
		menu_do_event(menu[current_page], num_mi_p[current_page],
				char_from_user, data);
	}

	return 0;
}
