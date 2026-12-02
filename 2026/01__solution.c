#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// solution for https://adventofcode.com/2026/day/1 in c

#define BUF_SIZE 65536
int count_lines(FILE* file) {
	char buf[BUF_SIZE];
	int counter = 0;
	for(;;) {
		size_t res = fread(buf, 1, BUF_SIZE, file);
		if (ferror(file)) {
			return -1;
		}
		int i;
		for(i = 0; i < res; i++) {
			if (buf[i] == '\n') {
				counter++;
			}
		}
		if (feof(file)) {
			break;
		}
	}
	// put pointer back to beginning
	// now we are done counting shit
	rewind(file);
	return counter;
}

int compare(const void* a, const void* b) {
	int int_a = * ((int*) a);
	int int_b = * ((int*) b);
	if (int_a == int_b) {
		return 0;
	}
	else if (int_a < int_b) {
		return -1;
	}
	else {
		return 1;
	}
}

int calc_least(int first_rare_id, int second_rare_id, int third_rare_id, int num_contain, int contain_id[], char msg[]) {
	int old_id = contain_id[0];
	int new_id = 0;
	int count = 0;
	int old_count = 0;
	int top_count = num_contain;
	int top_id = 0;
	for (int i = 0; i <= num_contain; i++) {
		// skip if it matches previous top values
		if(contain_id[i] == first_rare_id || contain_id[i] == second_rare_id || contain_id[i] == third_rare_id) {
			continue;
		}
		new_id = contain_id[i];
		if (new_id == old_id) {
			count++;
			old_count = count;
			old_id = contain_id[i];
			continue;
		}
		else {
			old_count = count;
			count = 1;
		}
		if (old_count < top_count) {
			top_id = old_id;
			top_count = old_count;
		}
		old_id = contain_id[i];
	}
	printf("  %s: %d: ×%d\n", msg, top_id, top_count);
	return top_id;
}

int calc_most(int first_common_id, int second_common_id, int third_common_id, int num_contain, int contain_id[], char msg[]) {
	int old_id = contain_id[0];
	int new_id = 0;
	int count = 0;
	int old_count = 0;
	int top_count = 0;
	int top_id = 0;
	for (int i = 0; i < num_contain; i++) {
		// skip if it matches previous top values
		if(contain_id[i] == first_common_id || contain_id[i] == second_common_id || contain_id[i] == third_common_id) {
			continue;
		}
		new_id = contain_id[i];
		if (new_id == old_id) {
			count++;
			old_count = count;
		}
		else {
			old_count = count;
			count = 1;
		}
		if (old_count > top_count) {
			top_id = old_id;
			top_count = count;
		}
		old_id = contain_id[i];
	}
	printf("  %s: %d: ×%d\n", msg, top_id, top_count);
	return top_id;
}

int main(int argc, char* argv[]) {

	// ensure 1 arg given
	if (argc != 2) {
		printf("solver requires an input file\n");
		return 0;
	}

	// open file for reading
	FILE* fptr = fopen(argv[1], "r");
	// ensure file opened
	if (fptr == NULL) {
		perror("solver error");
		return errno;
	}

	// count num lines in file
	int num_contain = count_lines(fptr);

	// read lines into array
	int contain_id[num_contain];
	int i;
	for (int i = 0; i < num_contain; i++) {
		fscanf(fptr, "%d", &contain_id[i]);
	}

	// close file
	if (fclose(fptr) != 0) {
		perror("solver error");
		return errno;
	}

	// sort array
	qsort(contain_id, num_contain, sizeof(int), compare);

	// apparatuses, contraptions & gizmos
	int first_common_id = 0;
	int second_common_id = 0;
	int third_common_id = 0;
	printf("Most common container IDs:\n");
	// calc most common Container ID
	first_common_id = calc_most(first_common_id, second_common_id, third_common_id, num_contain, contain_id, "1st");
	// calc second most common Container ID
	second_common_id = calc_most(first_common_id, second_common_id, third_common_id, num_contain, contain_id, "2nd");
	// calc third most common Container ID
	third_common_id = calc_most(first_common_id, second_common_id, third_common_id, num_contain, contain_id, "3rd");
	printf("Final result: %d×%d×%d=%d\n", first_common_id, second_common_id, third_common_id, first_common_id * second_common_id * third_common_id);

	// screws, thingamabobs & thingamajigs
	int first_rare_id = 0;
	int second_rare_id = 0;
	int third_rare_id = 0;
	printf("Least common container IDs:\n");
	// calc most rare Container ID
	first_rare_id = calc_least(first_rare_id, second_rare_id, third_rare_id, num_contain, contain_id, "1st");
	// calc second most rare Container ID
	second_rare_id = calc_least(first_rare_id, second_rare_id, third_rare_id, num_contain, contain_id, "2nd");
	// calc third most rare Container ID
	third_rare_id = calc_least(first_rare_id, second_rare_id, third_rare_id, num_contain, contain_id, "3rd");
	printf("Final result: %d×%d×%d=%d\n", first_rare_id, second_rare_id, third_rare_id, first_rare_id * second_rare_id * third_rare_id);
	return 0;
}
