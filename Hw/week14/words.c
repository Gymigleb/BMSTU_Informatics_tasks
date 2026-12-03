#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu_by_gymi1233.h"

void wwod(char *path, char *regim) {
	FILE *f;
	char buf[81];

	f = fopen(path, regim);
	if (f == NULL) {
		printf("ERROR by opening file\n");
		return;
	}

	printf("\n type string:\n");
	while(1) {
		printf("-> ");
		if (fgets(buf, sizeof(buf), stdin) == NULL) {break;}

		size_t len = strlen(buf);
		if(len >0 && buf[len - 1] == '\n') {buf[len - 1] = '\0';}

		if (strlen(buf) == 0) {break;}

		fprintf(f, "%s\n", buf);
	}
	fclose(f);
}

void wiwod(char *path, char *regim) {
	FILE *f;
	char buf[81];
	
	f = fopen(path, regim);
	if (f == NULL) {
		printf("ERROR by opening file\n");
		return;
	}

	while (fgets(buf, sizeof(buf), f) != NULL) {
		printf("%s", buf);
	}
	fclose(f);
}

void sortirovka(char *path) {
	FILE *f, *fr, *fd;
	int i, k, imin, kol, j;
	char min[81], buf[81], fam[81];

	f = fopen(path, "r");
	if (f == NULL) {
		printf("ERROR file not found!\n");
		return;
	}

	kol = 0;
	while (fgets(buf, sizeof(buf), f) != NULL) {kol++;}
	fclose(f);

	k = kol; // num of needed to sort items
	printf("Number of strings in file: %d\n", kol);

	// open result file for write
	fr = fopen("res", "w");
	
	//2. cicle of sort (by number of str)
	for (i = 1; i <= kol; i++) {
		f = fopen(path, "r");

		// read first str from input file, and count it min
		fgets(min, sizeof(min), f);
		imin = 1; // index of min str
		
		//3. find min str (from another strs)
		for (j = 2; j <= k; j++) {
			fgets(fam, sizeof(fam), f);
			// if current str < min str (compare rule alph)
			if (strcmp(fam, min) < 0) {
				strcpy(min, fam);
				imin = j;
			}
		}

		//4. typing min str in result file
		fputs(min, fr);

		//5. rewrite input file to temporery
		fd = fopen("dop", "w");
		rewind(f); // return cursor to start of the file

		// rewriting everething what was before min str
		for (j = 1; j < imin; j++) {
			fgets(buf, sizeof(buf), f);
			fputs(buf, fd);
		}

		// skip (read, but don't write) min str
		fgets(buf, sizeof(buf), f);

		// rewrite all after min str
		for (j = imin + 1; j <= k; j++) {
			fgets(buf, sizeof(buf), f);
			fputs(buf, fd);
		}
		fclose(f);
		fclose(fd);

		//6. update input file
		remove(path); // delit old input file
		rename("dop", path); // rename temporary file to name of input file
		k--;
	}
	fclose(fr);

	//7. final replace
	remove(path);
	rename("res", path);
	printf("Sorting ended!\n");
}


int main() {
	char ch, path[50] = ".txt";

	do {
		printf("\n === MENU ===\n");
		printf("0. change name of file (now: %s)\n", path);
		printf("1. input data to file\n");
		printf("2. print data form file\n");
		printf("3. sort data\n");
		printf("4. exit\n");
		printf("Your choise: ");
		
		scanf(" %c", &ch);
		while (getchar() != '\n');

		switch(ch) {
			case '0':
				printf("type name of file: ");
				scanf("%s", path);
				while (getchar() != '\n');
				break;
			case '1':
				wwod(path, "w");
				break;
			case '2':
				wiwod(path, "r");
				break;
			case '3':
				sortirovka(path);
				break;
			case '4':
				printf("Exit... \n");
				break;
			default:
				printf("bad choise");
		}		
	} while (ch != '4');

	return 0;
}
