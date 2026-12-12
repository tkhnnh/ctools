#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
static int dump(FILE *fp) {
	unsigned char buf[16];
	unsigned long long offset = 0;

	size_t n;

	while (( n = fread(buf, 1, 16 ,fp)) > 0 ) {

		printf("%08llx:", offset);

		for (size_t i =0; i < n; i++) {

			if (i % 2 == 0) printf(" ");
			printf("%02x", buf[i]);
			
		}
		if (n < 16) {
			for (int i = 16-n; i > 0; i--) {
				printf("  ");
				if (i % 2 == 0) printf(" ");

			}
		}
		printf("  ");
		for (size_t i = 0; i < n; i++) {
			if (isprint(buf[i]))  printf("%c", buf[i]); 
			else printf(".");
		}
		printf("\n");
		offset += n;
	}
	if (!ferror(fp)) return 0;
	return -1;
}

int main(int argc, char *argv[]) {
	int status = 0;	
	if (argc == 1)  {
		if (dump(stdin) == -1) {
			fprintf(stderr, "myhexdump: %s\n", strerror(errno));
			status =1;
		}
		return status;
	}

	for (int i = 1; i < argc; i++) {
		FILE *fp = fopen(argv[i], "r");
		if (fp == NULL) {
			fprintf(stderr, "myhexdump: %s: %s\n", argv[i], strerror(errno));
			status = 1;
			continue;
		}

		if (dump(fp) == -1) {
			fprintf(stderr, "myhexdump: %s: %s\n", argv[i], strerror(errno));
			status = 1;
		}
		fclose(fp);
	}
	return status;
}
