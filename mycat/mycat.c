#include <stdio.h>
#include <string.h>
#include <errno.h>

static int view(FILE *fp){	
	char buf[4096];
	size_t n;

	while ((n = fread(buf, 1, sizeof buf, fp)) > 0) {
		fwrite(buf,1,n,stdout);	
	}

	if (!ferror(fp)) return 0;
	return -1;
}

int main(int argc, char *argv[]) {
	int status = 0;

	
	if (argc == 1) {
		if (view(stdin) == -1) {
			fprintf(stderr, "mycat: %s\n", strerror(errno));
			status = 1;
		}
		return status;	
	}
	
	for (int i = 1; i < argc; i++) {
		FILE *fp = fopen(argv[i], "r");
		if (fp == NULL) {
			fprintf(stderr, "mycat: %s: %s\n", argv[i], strerror(errno));
			status = 1;
			continue;
		}
		
		if (view(fp) == -1) {
			fprintf(stderr, "mycat: %s: %s\n", argv[i], strerror(errno));
			status = 1;
		}
		fclose(fp);
	}

	return status;
}
